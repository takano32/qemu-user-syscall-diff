# 所見

最新の結果は `results/` に、再現は `repro/` にある。日付は 2026-11-02。

## 条件

- ホスト: Linux 7.0.0-1015-oracle aarch64（32bit EL0 も走る）
- qemu は2つ。distro は qemu-aarch64 10.2.1（Debian 1:10.2.1+ds-1ubuntu3.3）。extra は qemu-aarch64 11.1.50（`v11.1.0-3228-gfa36fde7ace`）で、`~/GitHub/qemu/build-null/qemu-aarch64` の既存バイナリ（upstream master の `3a202dab30`（2026-10-30）に getrandom/sysinfo/getitimer の修正2本を載せたもの）。この箱では再ビルドしていない。
- upstream master のソースは 2026-11-01 前後に raw.githubusercontent.com から取得して読んだ（実行はしていない）。カーネルのソースはローカルの `~/GitHub/linux`（`v7.3-341`、2026-10-19）。
- 全部 `nice -n 19`、直列。1件ごとに fork、使い捨ての cwd。

## 第一周: aarch64 の syscall 表を選ばずに全部（`sweep.c`）

aarch64 の syscall 表 327 個のうち、危険なもの 151 個を除いた 176 個を試した（除外と理由は `EXCLUDED.md`）。引数はカーネルの `SYSCALL_DEFINEn` から種類（ポインタ、文字列、fd、長さ、その他）を機械で取り、NULL、`(void *)1`、PROT_NONE ページ、ゼロ長、負や巨大な長さ、有効・閉じた・負の fd を総当たりした（26387 件）。件ごとに fd を開き直しているので、前の件の状態は残らない。

ネイティブを2回走らせ、結果が割れる行（pid、時刻など）は外した。qemu も2回ずつ走らせて、割れる行は外している（各 16〜22 行）。

ずれは件数でなく原因で束ね、既知の性質は別枠にした。

| 別枠（既知の性質） | 内容 |
|---|---|
| eager | native 成功、qemu EFAULT。qemu はバッファを先に検査し、カーネルは転送するものがあるときだけ触る（全長の先検査、長さ 0 で NULL、`/dev/null` への read/write など）。getrandom(NULL,0) もここ |
| order | 両方失敗で errno だけ違う。どの検査が先かの違い |
| zero-count shortcut | 空のベクタや件数 0 で、qemu がカーネルを呼ばずに 0 を返す（`lock_iovec()`、既知の readv と同じ原因）。preadv/pwritev/vmsplice/recvmsg も同じ |
| getgroups-cap | `getgroups(n > NGROUPS_MAX)` が EINVAL。[2022 年のパッチ](<https://lists.nongnu.org/archive/html/qemu-devel/2022-12/msg02581.html>)で意図して入れた上限 |
| unimpl | qemu が ENOSYS を返す（下に一覧） |

unimpl（extra 11.1.50 と distro で共通）: cachestat, file_getattr, futex_requeue, futex_wait, futex_waitv, futex_wake, get_mempolicy, get_robust_list, getxattrat, io_cancel, io_destroy, io_getevents, io_pgetevents, io_setup, io_submit, listns, listxattrat, lsm_get_self_attr, lsm_list_modules, mq_notify, restart_syscall, rseq, set_robust_list。master の `syscall.c` を読むと、これらの大半は `case` が無く、set_robust_list/get_robust_list は意図して ENOSYS を返し（コメントに理由）、mq_notify はコメントアウトされている。distro の 10.2.1 では preadv2/pwritev2 と epoll_pwait2 も ENOSYS で、master には実装がある（古い版だけの差）。

件数は `results/SWEEP-aarch64.md`（extra: 比較できた 26364 行のうち 10723 行が違い、order 4858、unimpl 4999、zero-count 424、eager 326、残りが下の新しい原因と by design/artifact）。

## 新しい原因

新しい原因ごとに、カーネルのソース、master のソース、既報の検索、再現（`repro/`、`results/REPRO.md`）を並べる。検索で出なかったことは「無い」の証拠ではない。

### N1 clock_getres が書き込めない res ポインタを無視する

`clock_getres(clk, (void *)1)` は native EFAULT、qemu 0（NULL は両方 0）。カーネルは `kernel/time/posix-timers.c` で `if (!error && tp && put_timespec64(..)) error = -EFAULT`。qemu は `TARGET_NR_clock_getres` で `host_to_target_timespec()` の戻りを捨てる（隣の `clock_gettime` は見る）。master も同じ。既報は検索で見つからなかった。32bit ABI の `clock_getres_time64` も同じ（arm で確認）。再現: `repro/clock-getres-efault.c`。

### N2 newfstatat/fstatat64 が NULL の path を EFAULT にする

`newfstatat(fd, NULL, &st, AT_EMPTY_PATH)` は native 0（Linux 6.11 以降。`fs/stat.c` の `vfs_fstatat()` が `filename_maybe_null` を使う）、qemu EFAULT。既報あり: [2025-12 のパッチ「allow null `pathname` for statx()/fstatat()」](<https://patchew.org/QEMU/20251229121416.2209295-1-jean.christian.cirstea@gmail.com>)（`82ae60c8b5c`、stable にも backport）は題に fstatat とあるが、差分は `TARGET_NR_statx` の case だけで、`newfstatat`/`fstatat64` の case は `lock_user_string()` のまま（ローカルの `git show` と master のソースで確かめた）。つまり、既報の修正の「fstatat の半分」が抜けている。32bit の arm では `fstatat64` が同じ case に入っていて、同じく EFAULT（arm の native は成功）。再現: `repro/newfstatat-null-path.c`（statx は PASS、newfstatat/fstatat64 だけ FAIL）。

### N3 ゲストが決める長さで alloca() して qemu が落ちる

`bind(fd, addr, 0x7fffffff)` で qemu 自身が SIGSEGV（"QEMU internal SIGSEGV"）、カーネルは fd を引いたあと `move_addr_to_kernel()` が EINVAL。`do_bind()` が `alloca(addrlen + 1)` する（`(int)addrlen < 0` だけ弾く）。同じパターンが `do_connect()`、`do_sendto()`、`do_sendrecvmsg_locked()` の `alloca(msg_namelen + 1)` と `alloca(2 * msg_controllen)` にある（ソースを読んだ。connect と sendto は外向きの送信の除外対象なので実行していない）。`recvmsg(.., msg_controllen = 0x40000000, MSG_DONTWAIT)` も実際に落ちる。recvmmsg では、zero-count shortcut が最初のヘッダを 0 で返して次のヘッダ（ゴミ）に進み、そこで落ちる（sweep の recvmmsg 36 件）。

既報: [2021 年に Philippe Mathieu-Daudé が bind/connect/sendto などの alloca() を g_try_malloc() に替える series を出している](<https://patchew.org/QEMU/20210507144315.1994337-1-philmd@redhat.com/20210507144315.1994337-8-philmd@redhat.com>)（題だけ読んだ）。master の `syscall.c` には alloca が残っている（取得した版で `do_bind` 3310 行目など）。[2017 年の議論](<https://lists.nongnu.org/archive/html/qemu-devel/2017-03/msg00767.html>)で Maydell さんは「セキュリティ穴ではなく、見つけたら直す」と書いている（検索結果の要約を読んだだけで、原文は読んでいない）。再現: `repro/alloca-sizes.c`。

### N4 サイズ引数を検証せずに握りつぶす

- `signalfd4(-1, &mask, sizemask = 0 or 1, 0)`: native EINVAL、qemu は fd を返す。`do_signalfd4()` は第3引数を見ない（カーネルは `sizemask != sizeof(sigset_t)` で EINVAL）。
- `sched_getattr(0, attr, usize > 4096, 0)`: native EINVAL、qemu 0。qemu は `usize` を `sizeof(struct sched_attr)` に丸める（カーネルは `usize > PAGE_SIZE` で EINVAL）。
- `setsockopt(.., SO_REUSEADDR, &one, optlen = -1)`: native EINVAL、qemu 0。カーネルの optlen は int で負は EINVAL。qemu は符号なしの `socklen_t` で受け、host には `sizeof(int)` を渡す。
- `fstatfs64(fd, sz, buf)` と `statfs64`（32bit ABI）: sz が `sizeof(struct statfs64)` でないと native EINVAL（`fs/statfs.c`）、qemu は sz を見ずに成功する（`convert_statfs64` に直行）。レガシーの `signalfd` も sizemask を見ない。

既報は検索で見つからなかった（signalfd4 は 2020 年に flags の検査を落とすパッチがあったが別件）。再現: `repro/size-arg-not-validated.c`。

### N5 何もしない呼び出しの近道が fd の検査を飛ばす

`mq_getsetattr(fd, NULL, NULL)`: native EBADF（`do_mq_getsetattr()` が必ず fd を引く）、qemu 0（`ret = 0` で、ポインタがあるときだけ host を呼ぶ）。`recvmmsg(fd, vec, vlen = 0, ..)`: native ENOTSOCK/EBADF、qemu 0（`do_sendrecvmmsg()` が 0 回ループして戻る）。readv の zero-count と同じ種類の近道で、コードの場所が別。既報は検索で見つからなかった（mq_getsetattr は 2018 年に errno の扱いを直すパッチがあったが別件）。再現: `repro/noop-skips-fd-check.c`。

### N6 sigaltstack が「変更なし」の zero を ENOMEM にする

altstack が無いスレッドで `sigaltstack(&{0, 0, 0}, NULL)`: native 0（`kernel/signal.c` の `do_sigaltstack()` は、新旧が同じなら `ss_size < MINSIGSTKSZ` の検査の前に 0 で返る）、qemu ENOMEM（`target_restore_altstack()` が先にサイズを検査）。影響は小さい。再現: `repro/sigaltstack-zero.c`。

### N7 nice が syscall でなく host の libc の nice() を呼ぶ（32bit ABI）

nice syscall を持つ ABI（32bit arm など。aarch64 と x86_64 には無い）で、`nice(1)` は native 0（`kernel/sched/syscalls.c` の `SYSCALL_DEFINE1(nice)` は成功で 0 を返す）、qemu は新しい nice 値（このハーネスでは 19）を返す。`nice(0x7fffffff)` は native 0（増分を [-40,40] に丸める）、qemu EPERM。`TARGET_NR_nice` が `nice(arg1)`（libc）を呼ぶため。master も同じ。既報は検索で見つからなかった（man-pages が、raw syscall は 0 を返し libc のラッパーが getpriority で値を読むと書いている）。再現: `repro/nice-return-value.c`（arm の native は PASS、qemu-arm は FAIL。aarch64 と x86_64 では SKIP）。

## 別アーキの guest（第二周）

同じ probe を `qemu-arm`（32bit、10.2.1）と `qemu-x86_64`（10.2.1）で走らせた。

- **arm**: この箱のカーネルは 32bit のユーザー空間も走らせる（互換実行）ので、native の arm と直接比べられる。25291 件。aarch64 で見つけた原因がそのまま全部出た（N1、N3〜N6。N2 は arm では `fstatat64` が受け持つので、32bit 専用の名前を足した追加表で確認）。aarch64 の表に無く arm か x86_64 にある 57 個の名前（`fstatat64`、`*_time64`、`fstatfs64`、`nice`、`signalfd`、`open`、`stat` など）を別表にして、arm では 7799 件走らせ、N1/N2/N4 の仲間（`clock_getres_time64`、`fstatat64`、`statfs64`/`fstatfs64`、`signalfd`）と N7 が出た。
- **x86_64**: native が無いので、比べる相手を工夫した。aarch64 の native と、aarch64 の qemu（両ビルド）が一致した 15641 行を「カーネルの答え」の基準にして、qemu-x86_64 がそれと違う行だけを見た。つまり「aarch64 の qemu は正しいのに x86_64 の qemu はずれる」行を探した。584 行が違ったが、新しい原因は無かった（既知の別枠、pid の違い、qemu 10.2.1 だけの未実装 preadv2/pwritev2/epoll_pwait2、`getsockopt`/`setsockopt` の errno の順）。aarch64 の qemu が既にずれていた約 10700 行は、この方法では x86_64 だけの差を切り分けられない。x86_64 にしかない名前（`open`、`stat`、`poll` など）は、arm の native と、BIG の入る件を除いて比べ、新しい原因は無かった。
- 原因の再現プログラムは、arm（native と qemu-arm）と x86_64（qemu のみ）でも走らせた（`results/REPRO.md`）。N1〜N6 は arm と x86_64 でも FAIL し、native の arm では PASS する（x86_64 は基準がカーネルのソースと aarch64 の native）。N7 は nice syscall のある arm だけで、aarch64 と x86_64 では SKIP。

arm の注意: native の arm は aarch64 カーネルの互換実行で、本物の 32bit カーネルとは size_t の桁あふれなどが違う。`msync(0, 0xffffffff, ..)` は互換実行が ENOMEM、qemu は 0 を返すが、32bit カーネルなら桁あふれで 0 になるので qemu のほうが本物に近い。この種の差は原因にしていない。

## 第二周（fd の種類と path を増やす）

aarch64（native と distro と extra、24630 件）と arm（native と distro、29977 件）で、fd に通常ファイル、pipe（非ブロック）、epoll、eventfd を、path に実在するファイル、シンボリックリンク、`/proc/self/exe` を足して同じ手順で走らせた。**新しい原因は出なかった。** 出た差は既知の別枠か次のとおり。

- `open`/`openat` で `/proc/self/exe` を書き込みで開くと native は ETXTBSY、qemu は成功。qemu 上の guest のバイナリはカーネルから見て「実行中」ではない。設計上の差。
- 32bit の arm で `sendfile(fd, fd, NULL, 0xffffffff)` は互換実行の native が成功（count が正の 4G-1 になる）、qemu-arm が EINVAL（count が -1 になる）。本物の 32bit カーネルは `(ssize_t)count < 0` で EINVAL にするので qemu のほうが本物に近い。
- native が `epoll_wait`/`epoll_pwait2` で NULL のバッファを受けてイベント待ちに入り、qemu は先に EFAULT にする（eager）。
- distro 10.2.1 だけ `epoll_pwait2` が ENOSYS。

第一周から第二周まで、新しい原因は N7 が最後で、第二周では出なかったので、この方針での探索はここで止める。

## 原因ではないもの

- `timer_create` の timerid: qemu は自前の値（タグ付き）を返す。設計上の差。
- `setrlimit`/`prlimit64` で RLIMIT_CPU を 0 にすると qemu 側だけ SIGKILL: 制限が qemu 自身の host プロセスに掛かり、qemu のほうが遅いため。
- getdents64 や write(socket) の割れは、最初の版のハーネスが fd を共有していたせいで出た偽陽性だった。件ごとに開き直すようにして消えた（最初の割れを原因にしかけたので、先にハーネスを疑う）。

## 確かめていないこと

- fd は `/dev/null`、socketpair、使い捨てのディレクトリ、通常ファイル、pipe、epoll、eventfd に絞っている。TCP/UDP ソケット、tty、`/proc` のファイル、timerfd、inotify、io_uring などを相手にした挙動は見ていない。引数の値も NULL、1、PROT_NONE、0、-1、巨大な長さなどの固定の集合で、flags の個々のビットや、構造体の中身（iovec 以外）は動かしていない。
- mmap 系（mmap、mprotect、munmap、mremap、brk、madvise、mlock）、kill 系、ファイルを変える系など 151 個は試していない。
- order の 4858 行は1つの束にしてある。errno のペアの一覧は見たが、その中に別の原因が混じっている可能性はある。
- qemu は distro 10.2.1 と、master `3a202dab30` に修正2本のビルドだけ。master の先頭（2026-11-01）のビルドは走らせていない。
- i386、riscv64 など他の guest。arm の native は互換実行で、32bit カーネルそのものではない。x86_64 には native の基準が無い。

## 最初の 10 個の syscall（`probe.c`、第一周の前）

10 個を引数ごとの境界値で総当たり（2225 件）。getrandom、sysinfo、ゼロ個 readv の陽性対照を検出でき、clock_getres（N1 の最初の発見）、getgroups の上限、readv の NULL base、全長の先検査、errno の検査順が出た。結果は `results/REPORT.md`。
