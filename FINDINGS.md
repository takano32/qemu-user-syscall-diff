# 2026-11-02 の最初の総当たり

条件は `results/ENV.txt` のとおり。ホスト Linux 7.0.0-1015-oracle aarch64、guest は静的リンクの aarch64、qemu は2つ。

- distro: qemu-aarch64 10.2.1（Debian 1:10.2.1+ds-1ubuntu3.3）
- extra: qemu-aarch64 11.1.50（v11.1.0-3228-gfa36fde7ace）= 手元の `~/GitHub/qemu/build-null/qemu-aarch64`。upstream master の `3a202dab30`（2026-10-30）に、getrandom/sysinfo/getitimer の修正2本を載せたもの。この箱では再ビルドしていない（既存のバイナリをそのまま走らせた）。

対象は 10 個、2225 件。getrandom, sysinfo, readv は既知のずれの陽性対照、残りの readlinkat, getcwd, clock_getres, getgroups, getsockname, ppoll, sched_getaffinity は既知以外から、qemu の `linux-user/syscall.c`（`3a202dab30`）の該当 case を読んで境界の扱いが怪しそうなものを選んだ。選び方に偏りがあるので「どの syscall にもずれがある」とは言えない。

## 陽性対照

3件とも検出できた（`results/REPORT.md` の先頭）。

| 事例 | native | distro 10.2.1 | extra 11.1.50 |
|---|---|---|---|
| `getrandom(NULL, 0, 0)` | 0 | EFAULT | 0（修正済み） |
| `sysinfo(NULL)` | EFAULT | 0 | EFAULT（修正済み） |
| `readv(wo_fd, NULL, 0)` | EBADF | 0 | 0（未修正） |

## 新しいずれ（成功と失敗が割れるもの）

### clock_getres: 書き込めない res ポインタでも 0 を返す

カーネルは `res` が NULL なら 0、NULL 以外で書き込めなければ EFAULT（`kernel/time/posix-timers.c` の `SYSCALL_DEFINE2(clock_getres)` を読んだ）。qemu-user は `TARGET_NR_clock_getres` で `host_to_target_timespec()` の戻りを捨てるので、どちらも 0 になる。

```
clock_getres(CLOCK_REALTIME, (void *)1)       native -1 EFAULT   qemu 0
clock_getres(CLOCK_REALTIME, PROT_NONE page)  native -1 EFAULT   qemu 0
clock_getres(CLOCK_REALTIME, NULL)            native 0           qemu 0   (一致)
```

再現は `repro/clock-getres-efault.c`（distro 10.2.1 と extra 11.1.50 の両方で FAIL、native は PASS）。直すなら `NULL` を成功のまま残す必要がある（`arg2 &&` を付けて戻りを見る）。隣の `clock_gettime` は戻りを見ている。

upstream master（2026-11-01 時点の `linux-user/syscall.c` を取得して読んだ）にも同じコードが残っている。qemu-devel と patchew の検索では既報は見つからなかったが、検索で出なかっただけで無いとは言えない。影響は小さい（不正な res を渡す正当な理由が薄い）。

### readv: iovec の base が NULL でも、カーネルが触らない fd では 0 を返せる

`readv(/dev/null, {base=NULL, len=8}, 1)` は native 0、qemu EFAULT（3件）。qemu は iovec の各要素を先に lock する。カーネルが `/dev/null` の read でバッファに触れないから 0 になる、というのは結果からの推測で、カーネルのソースでは確かめていない。既知の readv のずれ（ゼロ個）と同じ `lock_iovec()` の周辺で、別の入口。

## 新しくないもの

- **getgroups の `gidsetsize > NGROUPS_MAX`**: 1 MiB のバッファでも `getgroups(65537, buf)` は native 成功、qemu EINVAL。ただし 2022-12 の [Michael Tokarev のパッチ](<https://lists.nongnu.org/archive/html/qemu-devel/2022-12/msg02581.html>) が alloca のスタック溢れを避けるために意図して入れた上限で、本人がパッチの説明で、上限は恣意的で NGROUPS_MAX+1 がエラーではないことは承知していると書いている。既知の割り切り。
- **長さが実バッファより大きい、またはガードページの手前**（`big` と `edge`、計54件の成功/失敗の割れ）: qemu は要求長ぶんを先に lock して検査し、カーネルは実際に書く分だけ触る。getcwd, getrandom, readlinkat, getsockname で出た。1つの性質から来るもので、syscall ごとのバグではない。直すには syscall ごとに「実際に書く長さ」を先に知る必要があり、割に合わない。

## どちらも失敗で errno が違うもの（765件）

二重に不正な入力で、どの検査が先に走るかの違い。例:

- `getsockname(-1, NULL, NULL)` は native EBADF、qemu EFAULT（qemu は addrlen を先に読む）
- `ppoll(.., 負の timeout, 書けない sigmask)` は native EINVAL、qemu EFAULT
- `readlinkat(AT_FDCWD, NULL, buf, 0)` は native EINVAL（bufsiz<=0 を先に見る）、qemu EFAULT
- `getrandom(NULL, 1, 不正な flags)` は native EINVAL、qemu EFAULT（長さ0の修正では直らない別の順序）
- `getcwd(NULL, 1)` は native ERANGE、qemu EFAULT

実際に困る場面は少ない。パッチにするなら、先に qemu 側で「どの検査を前に出すか」の方針が要る（設計の分かれ道）。

## 一致したもの

`sched_getaffinity` は 120 件すべて一致。

## 確かめていないこと

- x86_64 など別アーキの guest をネイティブと比べること（この箱は aarch64 だけ）。`repro/` の x86_64 の qemu 実行は、qemu 側の結果を見ただけで、native x86_64 とは比べていない。
- upstream master（2026-11-01）をビルドして走らせること。master はソースを読んだだけで、走らせたのは `3a202dab30` + 修正2本のビルドまで。
- 選んだ 10 個以外の syscall。
- 挙動が環境で変わるもの（root で走らせたとき、補助グループが 0 個のユーザ、別のカーネル）。
