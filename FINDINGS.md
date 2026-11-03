# 所見

最新の結果は `results/` に、再現は `repro/` にある。日付は 2026-11-02（第一〜三周）と 2026-11-03（第四周）。

## 条件

- ホスト: Linux 7.0.0-1015-oracle aarch64（32bit EL0 も走る）
- qemu は2つ。distro は qemu-aarch64 10.2.1（Debian 1:10.2.1+ds-1ubuntu3.3）。extra は qemu-aarch64 11.1.50（`v11.1.0-3228-gfa36fde7ace`）で、`~/GitHub/qemu/build-null/qemu-aarch64` の既存バイナリ（upstream master の `3a202dab30`（2026-10-30）に getrandom/sysinfo/getitimer の修正2本を載せたもの）。この箱では再ビルドしていない。
- upstream master のソースは 2026-11-01 前後に raw.githubusercontent.com から取得して読んだ（実行はしていない）。カーネルのソースはローカルの `~/GitHub/linux`（`v7.3-341`、2026-10-19）。
- 第三周で足した master ビルド: 同じ `fa36fde7ace` を、既存の `build-i386`、`build-powerpc`（ppc）、`build-s390x`、`build-x8664` はそのまま使い（実行しただけで触っていない）、`ppc64le`、`ppc64`、`riscv64`、`mips64el`、`mipsel`、`loongarch64`、`arm` は新しいディレクトリ `~/GitHub/qemu/build-sweepx`（`--target-list=... --disable-system --disable-docs`、`ninja -j1`、nice 19）にビルドした。第三周の「master」はどれもこの `fa36fde7ace`（2026-10-31）で、qemu のソースの行番号もこのツリーのもの（実行したバイナリと同じ版）。
- 全部 `nice -n 19`、直列。1件ごとに fork、使い捨ての cwd。第三周の docker コンテナは `--cpus 1 --cpu-shares 128`。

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

## 第三周（向きを変える: アーキを足す、一発で終わらない系統、コンテナの中の除外 syscall）

2026-11-02 の第二弾。第二周までは「引数の型から作った入力を aarch64/arm/x86_64 で総当たりする」方向で、新しい原因が出なくなったので止めた。今回は次の3つに向きを変えた。数でなく原因で束ねる点は同じで、新しい原因は **N8〜N26**。

1. **アーキを足す**: ppc64le、ppc64、s390x、riscv64、mips64el、mipsel、loongarch64（と、第一弾の arm）。C ライブラリのクロスコンパイラが無いアーキは、カーネルの `tools/include/nolibc` と clang の `--target` と lld で `sweep.c` を freestanding でビルドした（`build-nolibc.sh`、`src/nolibc-shim.h`）。aarch64 でこの freestanding 版と glibc 版の native を比べると、26314 行（`nfsservctl` の 73 行は freestanding 版の表に無い）のうち違ったのは 54 行で、pid 系、`getcwd` の戻りの長さ、`rseq` と `set_tid_address`（glibc が先に登録している）、`times`、`write` の 2 行、`get_robust_list` の 1 行だった。ハーネスの差としてそれ以外は無い。native が取れないアーキは **基準を aarch64 の native にして、同じ版の qemu-aarch64 が native と一致している行だけ**を見る（`xarch-compare.py`）。「aarch64 では正しいのにその guest だけずれる」行を探す方法なので、**そのアーキのカーネルが本当に aarch64 と違う振る舞いをする行（struct の並び、定数、signal の番号、sigsetsize）は X だけの差として出てしまい、読んで外す**必要がある。逆に、aarch64 の qemu も同じ向きにずれる行（既知）は見えない。
2. **一発で終わらない系統**: ioctl の総当たり（14 種の fd × 約 70 の request × 7 種の引数、`sweep.c -DIOCTL`）と、`src/multi.c`（28 の scenario、約 750 の観測。signals の配送、siginfo、ucontext、sigaltstack、signalfd、SA_RESTART、clone と clone3 の flags、futex、robust list、leader の exit、pselect6・ppoll・epoll・msghdr と cmsg・iovec 配列・openat2・fcntl・statx・setsockopt の構造体の中のポインタとサイズ、mmap 系、`/proc`、netlink、pty・socket・ファイルの ioctl）。C ライブラリ付きの静的バイナリで、aarch64 と arm は native と比べ、ほかは aarch64 の native を基準にした。
3. **除外していた syscall のうち 115 個を使い捨ての docker コンテナの中で回した**（`run-danger.sh`、`EXCLUDED-DANGER.md`）。`unshare -U -r` は apparmor の `kernel.apparmor_restrict_unprivileged_userns=1` で `uid_map` が書けず通らなかった（sudo は使っていない）。代わりに、この箱のユーザが docker グループに入っているので docker を使った。**docker グループは事実上 root と同じ権限なので、これは判断が要る使い方**（コンテナの設定は下のとおり絞り、書き込める場所は tmpfs だけ、バインドは全部読み取り専用）。コンテナは `--network none`、読み取り専用のルート（バイナリは読み取り専用の bind mount）、128 MB の tmpfs だけが書ける、メモリ 768 MB（swap 同量）、pid 512、docker の既定の capability（`--privileged` ではない）。ホスト全体に効くもの 37 個（reboot、kexec、モジュール、swap、時計、sync、bpf、perf_event_open、io_uring、keyctl など）はコンテナでも回していない。

### アーキを足した結果（一発の呼び出しの総当たりと ioctl）

要約は `results/XARCH-SUMMARY.md`（表は下に写した）、各アーキの全文は `results/XARCH-<arch>-<distro|master>.md` と `results/IOCTL-<arch>-*.md`。**この方法では新しい原因は出なかった**。X-only の行は全部読んで、次のとおりハーネスか ABI の差と判断した。

- **s390x、riscv64、loongarch64、ppc64le、ppc64 の `rt_sigaction` 6〜8 行**: oldact に書き込みがある。`nohup` で起動した sweep の子は SIGHUP が無視になっていて、oldact に `SIG_IGN` が書かれるため（同じバイナリを `nohup` ありとなしで回して確かめた: なし 0 行、あり 6 行）。aarch64 の基準は `nohup` なしで回した。ハーネスの差。
- **ppc64le と ppc64 の `getcwd`、`getrandom`、`flistxattr`（DEVNULL の文字列）**: aarch64 の native は読み取り専用の `.rodata` の文字列に書こうとして EFAULT。ppc64le のバイナリ（ppc64 も同じ配置）では文字列が書き込み可能な `.data.rel.ro` に入る（`llvm-objdump -s` で確認）ので成功する。ハーネスの配置の差。
- **mips64el、mipsel（292、561 行の X-only のうち、既知の別枠を除くと 7〜12 組）**: ABI の違いで説明がつく。`rt_sigprocmask` の `how`（MIPS は `SIG_BLOCK` = 1 で 0 は EINVAL）、sigsetsize が 16（`rt_sigaction`、`rt_sigsuspend`、`rt_sigtimedwait`、`ppoll`）、`SOL_SOCKET` = 0xffff と `SOCK_STREAM` = 2 などの定数（`getsockopt`、`setsockopt`、`socketpair`）、ioctl の request 番号、o32 の `pread64` / `pwrite64` / `fadvise64` の 64bit 引数のレジスタ対。「aarch64 の qemu とも違う」行も同じ定数の違い。本物の MIPS カーネルは持っていないので、これらは qemu のほうが正しい側だと読んだだけで、カーネルとの突き合わせは未確認。
- **ioctl の総当たり**（1 回 10780 行。aarch64 と arm は native と、ほかの7アーキは aarch64 の native と比べた）: aarch64 と arm（native あり）で見つかったのは、未対応の ENOTTY（下の設計上の制限）と **TCGETA の書き込み内容の違い（N26）**だけ。s390x、riscv64、loongarch64、mips64el、mipsel は X-only が 0 行（ioctl の request 番号がアーキごとに違っても、qemu の変換は aarch64 と同じ結果）。ppc、ppc64、ppc64le は `TCGETA` / `TCSETA` が ENOTTY（8 行）で、N26 に書いた。

### コンテナの中の除外 syscall の結果

`run-danger.sh`（`EXCLUDED-DANGER.md` の 115 個）を、aarch64（native、distro 10.2.1、master）と arm（native、distro、master）で、fd が `/dev/null`・socketpair・ディレクトリの回（第一周、aarch64 18918 行、arm 18787 行）と、通常ファイル・pipe・epoll・eventfd と実在する path を足した回（第二周、aarch64 17538 行、arm 17404 行）に回した。結果は `results/DANGER-r<1|2>-<arch>.md`。コンテナの外の箱には何も起きなかった（コンテナは `--rm` で毎回消える。`kill(-1, SIGHUP)` はコンテナの pid 名前空間の中だけ）。

- **大半は既知の別枠**: errno の検査順（order）と、qemu が ENOSYS を返すもの。ENOSYS は `landlock_*`、`listmount` / `statmount`、`lsm_set_self_attr`、`mbind` / `set_mempolicy` / `set_mempolicy_home_node`、`migrate_pages` / `move_pages`、`memfd_secret`、`mseal`、`pkey_*`、`process_madvise` / `process_mrelease`、`process_vm_readv` / `process_vm_writev`、`ptrace`、`remap_file_pages`、`seccomp`、`setxattrat` / `removexattrat`（master）。distro の 10.2.1 はこれに `fsopen` / `fsconfig` / `fsmount` / `fspick` / `move_mount` / `open_tree` / `mount_setattr` / `mlock2` が加わる（master で実装済み）。
- **新しい原因に結びついたもの**: `connect` / `sendto` / `sendmmsg` / `sendmsg` の SIGSEGV（N3 の alloca。コンテナの中で初めて実行できた。`connect` 42 行、`sendto` 8〜9 行、`sendmmsg` / `sendmsg` 数行）、`msgsnd(.., 0x7fffffff)` 16 行の SIGSEGV（**N18**）、`mprotect(0, -1, ..)` の SIGSEGV（**N20**）、arm の `mremap` の SIGABRT 42 行と hang 3 行（**N21**）、arm の `mlock` / `munlock` / `mlock2` が穴のある範囲に成功（**N22**）。
- **新しい原因にしなかったもの**: `madvise(.., len 0, advice -1)` は native EINVAL、qemu 0（advice の検査が長さ 0 の近道の後ろ。master にも残る。影響は小さい）。`mlockall(MCL_CURRENT)` は qemu だけ ENOMEM（qemu 自身の常駐メモリが `RLIMIT_MEMLOCK` に当たる。設計上の差）。`mq_open("reg", ..)` は qemu が EINVAL（guest の libc が必ず `/` を付けて `name + 1` を渡す前提で `arg1 - 1` を読む。生の syscall だけ）。`brk(0x7fffffff)`（32bit）は値が違う（qemu のヒープの位置）。

表（`results/XARCH-SUMMARY.md` の写し）:

| 種類 | guest | qemu | 比べた行 | 揺れて外した行 | native と一致 | aarch64 の qemu と同じ誤り | X-only | 両方違って違う | OTHER の組 |
|---|---|---|---|---|---|---|---|---|---|
| sweep (nl1) | loongarch64 | distro | 26248 | 34 | 14949 | 11291 | 8 | 0 | 1 |
| sweep (nl1) | loongarch64 | master | 26256 | 26 | 15535 | 10713 | 8 | 0 | 1 |
| sweep (nl1) | mips64el | distro | 26281 | 33 | 14728 | 11142 | 292 | 119 | 7 |
| sweep (nl1) | mips64el | master | 26288 | 26 | 15320 | 10597 | 285 | 86 | 7 |
| sweep (nl1) | mipsel | distro | 25609 | 35 | 14067 | 10883 | 537 | 122 | 12 |
| sweep (nl1) | mipsel | master | 25613 | 32 | 14661 | 10305 | 561 | 86 | 12 |
| sweep (nl1) | ppc64 | distro | 26198 | 34 | 15061 | 11089 | 40 | 8 | 6 |
| sweep (nl1) | ppc64 | master | 26200 | 32 | 15646 | 10508 | 38 | 8 | 6 |
| sweep (nl1) | ppc64le | distro | 26192 | 39 | 15061 | 11085 | 38 | 8 | 6 |
| sweep (nl1) | ppc64le | master | 26199 | 34 | 15646 | 10507 | 38 | 8 | 6 |
| sweep (nl1) | riscv64 | distro | 26282 | 32 | 14978 | 11296 | 8 | 0 | 1 |
| sweep (nl1) | riscv64 | master | 26285 | 29 | 15562 | 10714 | 9 | 0 | 1 |
| sweep (nl1) | s390x | distro | 26167 | 35 | 14929 | 11230 | 8 | 0 | 1 |
| sweep (nl1) | s390x | master | 26175 | 27 | 15515 | 10652 | 8 | 0 | 1 |
| ioctl (nlio) | loongarch64 | distro | 10779 | 1 | 6765 | 4014 | 0 | 0 | 0 |
| ioctl (nlio) | loongarch64 | master | 10780 | 0 | 6850 | 3930 | 0 | 0 | 0 |
| ioctl (nlio) | mips64el | distro | 10582 | 2 | 6624 | 3958 | 0 | 0 | 0 |
| ioctl (nlio) | mips64el | master | 10584 | 0 | 6710 | 3874 | 0 | 0 | 0 |
| ioctl (nlio) | mipsel | distro | 10582 | 2 | 6624 | 3958 | 0 | 0 | 0 |
| ioctl (nlio) | mipsel | master | 10584 | 0 | 6710 | 3874 | 0 | 0 | 0 |
| ioctl (nlio) | ppc64 | distro | 10191 | 1 | 6497 | 3526 | 96 | 72 | 2 |
| ioctl (nlio) | ppc64 | master | 10192 | 0 | 6582 | 3442 | 96 | 72 | 2 |
| ioctl (nlio) | ppc64le | distro | 10190 | 2 | 6496 | 3526 | 96 | 72 | 2 |
| ioctl (nlio) | ppc64le | master | 10189 | 3 | 6579 | 3442 | 96 | 72 | 2 |
| ioctl (nlio) | riscv64 | distro | 10778 | 2 | 6764 | 4014 | 0 | 0 | 0 |
| ioctl (nlio) | riscv64 | master | 10777 | 3 | 6849 | 3928 | 0 | 0 | 0 |
| ioctl (nlio) | s390x | distro | 10777 | 3 | 6763 | 4014 | 0 | 0 | 0 |
| ioctl (nlio) | s390x | master | 10779 | 1 | 6849 | 3930 | 0 | 0 | 0 |

arm の freestanding の sweep は native と直接比べた（`results/NATIVE-nl1-arm.md`）。

### 新しい原因

各原因の「再現」は `repro/` の C、結果は `results/REPRO.md`（aarch64 と arm は native と並べ、ほかの guest は qemu だけ）。qemu のソースは `~/GitHub/qemu` の `fa36fde7ace`（upstream master `3a202dab30` に修正2本）の `linux-user/` の行番号。検索で出なかったことは「無い」の証拠ではない。

**N8 getsockopt(SO_RCVTIMEO / SO_SNDTIMEO) が長さ 0 を返し、値を書かない（master だけの退行）。** `getsockopt(s, SOL_SOCKET, SO_SNDTIMEO, &tv, &len)` が成功するのに `len = 0` で `tv` は元のまま（カーネルは値と長さ 16 を返す）。`syscall.c` 2667〜2670 行目の `/* special case: destination address is NULL, return 0 */ if (optval_addr) { len = 0; }` の条件が逆（`!optval_addr` が正しい）。入ったのは `08dc3e240fc`（Helge Deller、2026-04-28、"Allow getsockopt() with NULL optval address"）で、**v11.1.0、v11.1.1、v11.1.2 に入っている**（`git tag --contains`）。10.2.1（distro）にこの退行は無い（10.2.1 では `SO_RCVTIMEO_NEW` / `SO_SNDTIMEO_NEW` が別に未対応で、`07c7decaa54` / `edb4588309a`（2026-04-24）で master に入った）。全アーキで再現。再現: `repro/getsockopt-timeo.c`（distro は旧オプションが PASS、master は FAIL）。既報は検索で見つからなかった（元の commit が閉じた work item は [2390](<https://gitlab.com/qemu-project/qemu/-/work_items/2390>)）。

**N9 recvmmsg の timeout を読まない。** `case TARGET_NR_recvmmsg: return do_sendrecvmmsg(arg1, arg2, arg3, arg4, 0);`（`syscall.c` 11446〜11448 行目）は第5引数を捨てる。カーネルは timeout を読んで検査し（不正な `tv_nsec` は EINVAL、読めないポインタは EFAULT）、1つ受信するごとに期限切れかを見て止まる。qemu は検査せず、期限が切れていても全件受信する。`recvmmsg_time64` の case も無い（32bit guest）。再現: `repro/recvmmsg-timeout.c`（aarch64 の native は PASS。arm の native は互換実行で `tv_nsec` の検査だけ通らない）。**既報あり**: [Filip Bozuta の 2020-08 のパッチ「linux-user: Introducing support for 'recvmmsg_time64()'」の 1/2](<https://lists.gnu.org/archive/html/qemu-devel/2020-08/msg06457.html>)（timeout の検査を足す。レビューの返信はページに無かった）。今のツリーの `git log` にこの変更は無く、入っていない。

**N10 知らないフラグのビットを黙って捨てる。** `pipe2`（`syscall.c` 10436〜10438）、`epoll_create1`（13972）、`inotify_init1`（13677〜13679）、`timerfd_create`（14333〜14335）は `target_to_host_bitmask(flags, fcntl_flags_tbl)` で、`socket` / `socketpair` は `target_to_host_sock_type()`（3195〜3225、`do_socketpair` は戻り値も見ない: 3637）で、対応表に無いビットを落とす。カーネルは EINVAL。`eventfd2`、`dup3`、`accept4`（`flags & ~(...)` で弾く）は正しい。再現: `repro/flags-dropped.c`（全アーキで 6 件 FAIL）。既報は検索で見つからなかった（epoll_create1 の変換を足した [2020 の commit](<https://qemu.googlesource.com/qemu/+/386d38656889a40d29b514ee6f34997ca18f741e%5E%21>)は alpha の値の違いの修正）。

**N11 カーネルが futex の語を書く操作が、host と byte order の違う guest で壊れる（s390x、ppc、ppc64）。** `do_futex()`（`syscall.c` 8227〜）は `FUTEX_WAIT*` と `CMP_REQUEUE` の val3 だけ `tswap32()` し、`FUTEX_WAKE_OP`（8268〜）は op を host のカーネルにそのまま渡す。カーネルは host の byte order で `*uaddr2` に書くので、BE の guest から見ると 0x01000000 になる（`FUTEX_OP_SET 1` が `w2=0x1000000`）。`FUTEX_LOCK_PI` / `TRYLOCK_PI` / `UNLOCK_PI`（8250〜）は所有者の tid、`FUTEX_WAITERS`、`FUTEX_OWNER_DIED` を host の byte order で語に書くので、guest が語を読んで tid と比べると合わない（PI mutex の `pthread_mutexattr_setprotocol(PRIO_INHERIT)` が壊れる）。LE の guest は無事（aarch64、arm、x86_64、i386、riscv64、ppc64le は PASS）。再現: `repro/futex-endian.c`（s390x と ppc）、`repro/futex-endian-nolibc.c`（ppc64。clang の freestanding）。既報は検索で見つからなかった（[2007 年の議論](<https://lists.gnu.org/archive/html/qemu-devel/2007-06/msg00264.html>)は「BSWAP_NEEDED のときは WAKE_OP を未対応にしておけば glibc が WAKE にフォールバックする」という内容で、今の実装は未対応にしていない。検索結果の要約を読んだだけ）。 **第四周の続きで ppc64、mips、mips64 でも実行で確かめた**（`repro/futex-endian.c` が3件 FAIL、`multi.c` の `thr_futex.wake_op` は `w2=16777216`、`lock_pi` は `word_is_tid=0`）。LE の ppc64le、mipsel、mips64el、loongarch64 は PASS。

**N12 signalfd の `ssi_int` が 64bit BE guest で 0 になる（s390x、ppc64、mips64）。** `sigqueue(self, SIGUSR2, {sival_int = 99})` を signalfd で読むと `ssi_int` が 0（`ssi_ptr` は合う）。BE の guest は 8 バイトの `sigval` の**先頭の4バイト**に int を置く。qemu は `sigval` を 64bit の整数として host に渡す（`tswapal`）ので、LE の host の `si_int`（先頭4バイト）は 0 になり、`fd-trans.c` 1814 行目の `tinfo->ssi_int = tswap32(info->ssi_int)` がそれを写す。`SA_SIGINFO` のハンドラには union ごと渡るので正しい。再現: `repro/signalfd-int.c`（s390x で FAIL。ppc は 32bit で int とポインタが重なるので PASS）。既報は検索で見つからなかった。 **ppc64 と mips64 でも実行で確かめた**（`repro/signalfd-int.c` が1件 FAIL、`multi.c` の `signalfd_read` は `int=0`）。32bit の mips と ppc は PASS。

**N13 ppc の SIGSEGV の `si_code` がいつも MAPERR。** PROT_NONE の読み、読み取り専用ページへの書き込みでカーネルは `SEGV_ACCERR`（2）。`linux-user/ppc/cpu_loop.c` 96〜99 行目の `POWERPC_EXCP_DSI` / `ISI` は `TARGET_SEGV_MAPERR` 固定で、直前に `/* FIXME: handle maperr in ppc_cpu_record_sigsegv. */` とある（既知の積み残しがコードに書いてある）。実行で確かめたのは ppc（32bit）で、ppc64 と ppc64le は同じファイルの同じ行を通る（第四周の続きで実行して確かめた、下に追記）。再現: `repro/segv-code.c`（ppc で 2 件 FAIL。s390x、arm、x86_64 などは PASS）。FIXME の経緯は [target/ppc: Implement ppc_cpu_record_sigsegv](<https://git.cs.tu-dortmund.de/SYS-OSS/FRET-qemu/commit/1db8af5c87ef5c89ecdb9e2d2620cd38cfbca940>)（検索結果で見ただけで、本文は読んでいない）。 **ppc64 と ppc64le でも実行で確かめた**（`repro/segv-code.c` が2件 FAIL、`multi.c` の `sig_faults.read_none` と `write_ro` は `code=1`）。

**N14 arm の SIGILL の `si_code` が ILL_ILLOPN。** 未定義命令でカーネルは `ILL_ILLOPC`（1）。`linux-user/arm/cpu_loop.c` 309 行目（`EXCP_UDEF`）が `TARGET_ILL_ILLOPN`。aarch64 は ILLOPC で合う。x86 のカーネルは ud2 で本当に ILLOPN を返すので x86 は原因ではない。再現: `repro/ill-code.c`（arm だけ FAIL）。既報は検索で見つからなかった。

**N15 POSIX timer の siginfo の `si_timerid` が `timer_create` の返した id と合わない。** `timer_create()` は `TIMER_MAGIC | slot`（0x0caf0000 | n。`syscall.c` 14188 行目）を返し、タイマーの信号の `si_timerid` は host のカーネルの id（0 など）のまま（`signal.c` 441〜445 行目が `_timer1/_timer2` をそのまま写す）。`si_value` は通る。再現: `repro/timer-siginfo-id.c`（全アーキで 1 件 FAIL）。既報は検索で見つからなかった。

**N16 カーネルが EINVAL にするサイズを別の errno にする。** `getdents64(fd, buf, 0)` はカーネル EINVAL、qemu ENOMEM（`g_try_malloc(0)` が NULL。`syscall.c` 9330〜9332。古い `getdents` も 9243）。`setsockopt(SO_ATTACH_FILTER, {len 0, filter 有効})` は EINVAL に対して ENOMEM（`g_try_new(struct sock_filter, 0)`。2450 行目）。`readlinkat(.., bufsiz = -1)` はカーネルの `bufsiz` が int なので EINVAL、qemu は EFAULT（`lock_user(.., arg4)` に 2^64-1 を渡す。11133 行目）。再現: `repro/zero-size-and-int-len.c`。既報は検索で見つからなかった。

**N17 SO_ATTACH_FILTER が `sock_fprog.len` を信じて guest の配列の外を読み、qemu が落ちる。** `syscall.c` 2429〜2468 行目: `lock_user_struct(VERIFY_READ, tfilter, ...)`（2443）は `struct sock_filter` **1個**だけを locked にするのに、`for (i = 0; i < fprog.len; i++) filter[i] = tfilter[i]` が `len`（最大 65535）個読む。配列が未割り当てのページで終わっていると host の SIGSEGV（"QEMU internal SIGSEGV"）。カーネルは EFAULT（`len > 4096` は EINVAL）。distro 10.2.1 と master の両方で、x86_64 / riscv64 の `multi.c` 実行中にも distro が落ちた。再現: `repro/sockopt-filter-len.c`。**N3（alloca）と同じ型**（guest が決めるサイズに上限が無い）で別の場所。[2013 年に Laurent Vivier が dhclient のために入れた](<https://qemu.googlesource.com/qemu/+/f57d419241e7c7cce5d11172081a5860e86aa8bc%5E%21>)コードで、検索ではこの境界の指摘は見つからなかった。

**N18 msgsnd が `msgsz` を信じて guest のバッファの外を memcpy する。** `do_msgsnd()`（`syscall.c` 4358〜）は `lock_user_struct(VERIFY_READ, target_mb, msgp, 0)` で `struct target_msgbuf`（`mtype` と `mtext[1]`）だけ locked にしたのに、`g_try_malloc(msgsz + sizeof(long))` したあと `memcpy(host_mb->mtext, target_mb->mtext, msgsz)`。`msgsz = 100 MB` でカーネルは EINVAL（`msgmax` 8192 超え）、qemu は guest のバッファの後ろを読み、未割り当てのところで host SIGSEGV。danger sweep の `msgsnd(0, OK, 0x7fffffff, ..)` 16 行も SIG11（native は EINVAL）。guest の隣のメモリを読むので、落ちない配置ではメッセージに隣のデータが入る。再現: `repro/msgsnd-size.c`（落ちるかどうかは guest のメモリの並び次第で、同じ aarch64 の guest でも実行ごとに distro と master の結果が入れ替わった。32bit の arm、i386、ppc と x86_64、s390x、riscv64 は両方の版で FAIL）。既報は検索で見つからなかった。

**N19 SIOCGIFCONF で `ifc_buf` が不正だと qemu が NULL を書いて落ちる。** `do_ioctl_ifconf()`（`syscall.c` 4821〜）は host の ioctl が成功したあと `argptr = lock_user(VERIFY_WRITE, target_ifc_buf, target_ifc_len, 0)` を NULL 検査せず `thunk_convert(argptr + i * size, ...)`。`ifc_buf = 1` でカーネルは EFAULT、qemu は host SIGSEGV（addr=(nil)）。全アーキで再現。再現: `repro/ioctl-ifconf-badbuf.c`。近い既報: NULL の `ifc_buf` で落ちる件は [2018-10 の Kan Li のパッチ](<https://lists.gnu.org/archive/html/qemu-devel/2018-10/msg05401.html>)で直っている（`ifc_buf` が NULL のときだけ `lock_user` を飛ばす）。**NULL でなく不正なポインタ**は検索で見つからなかった。

**N20 mprotect の長さが桁あふれすると guest 全体が PROT_NONE になる。** `mprotect(0, (size_t)-1, PROT_NONE)`: カーネルは `PAGE_ALIGN(len)` が 0 になって ENOMEM。qemu の `target_mprotect()`（`linux-user/mmap.c`）は `len = TARGET_PAGE_ALIGN(len)` のあと `last = start + len - 1`（長さが 0 に折り返すので start − 1）で範囲を作る。折り返した範囲が host の mprotect に渡るところまでは追っていない（読んだのは前半だけ）が、結果として x86_64 の guest は自分のメモリが PROT_NONE になって SIGSEGV で死に、aarch64 の guest（danger sweep の `mprotect(0, -1, ..)` 2 行）でも SIG11。arm は ENOMEM を返した（32bit では `len` が折り返さない）。再現: `repro/mprotect-overflow.c`（aarch64、x86_64、s390x、riscv64 の guest で FAIL。32bit の arm、i386、ppc は ENOMEM で PASS）。既報は検索で見つからなかった。

**N21 32bit guest の mremap(new_size = 0) で qemu が assert で abort し、大きな new_size で止まらなくなる。** `mremap(0, 8, 0, MREMAP_MAYMOVE, 0)`: カーネル EINVAL。qemu-arm と qemu-i386 は `accel/tcg/user-exec.c: page_find_range_empty: Assertion 'len != 0' failed.` で abort（master でも）。`target_mremap()`（`mmap.c` 1110〜）が `mmap_find_vma(0, new_size, ..)`（1141、1197 行目）に 0 を渡し、`mmap.c` 430 行目の `page_find_range_empty()` に届く。`mremap(0, 8, 0xffffffff, 0, 0)` は qemu-arm と qemu-i386 が止まらなくなる（danger sweep の `mremap` hang 3 行。カーネルは EINVAL）。64bit guest（x86_64 で確認）は assert も hang もせず、EINVAL でない別の errno を返す。再現: `repro/mremap-assert.c`。近い既報: `old_size == 0` の mremap は [gitlab issue 3105](<https://gitlab.com/qemu-project/qemu/-/issues/3105>)で、master では `5e5b278d2b1`（"fix mremap with old_size=0 for shared mappings"）が直している。**`new_size == 0` の assert は検索で見つからなかった**（2021 年の ["Avoid asserts for out of range mremap calls"](<https://git.cs.tu-dortmund.de/SYS-OSS/FRET-qemu/commit/ccc5ccc17f8cfbfd87d9aede5d12a2d47c56e712>)は範囲外のアドレスの assert）。既報は検索で見つからなかった。

**N22 32bit guest（`reserved_va`）で、穴のある範囲への操作が ENOMEM にならない。** arm、i386、ppc で `mprotect` / `msync` / `mlock` が、途中に未割り当ての穴がある範囲に成功する（カーネルは ENOMEM）。`munmap(0x1000, ..)` は EPERM（カーネル 0）、`mremap(0x1000, ..)` は EPERM（カーネル EFAULT）。64bit guest は穴が host の本物の穴なので合う。`target_mprotect()` が guest のページの状態を見ず、`msync` / `mlock` は host に素通し（`syscall.c` の `case TARGET_NR_msync`）、`target_munmap()` が最後に host の `munmap()` を guest のアドレスで呼ぶ（host の `mmap_min_addr` に引っかかる）。穴への mprotect は予約領域の保護を変えてしまう副作用もある。`madvise` は master で `7f246410303`（2026）が ENOMEM を返すようにした。再現: `repro/reserved-va-holes.c`（arm の native は PASS、arm / i386 / ppc は 5 件とも FAIL。mips も 5 件 FAIL）。除外した syscall の BITS（コンテナ）でも、`mremap(未割り当ての old_address, 8, 8, 0)` を qemu-arm が成功させてその番地を返す行が 12 行出た（native は EFAULT）。既報は検索で見つからなかった。

**N23 `/proc/self/stat` が 44 フィールドしかない。** カーネルは 52（最後は exit_code）。`open_self_stat()`（`syscall.c` 8644〜、ループ `for (i = 0; i < 44; i++)` は 8651 行目）が pid・コマンド名・状態（常に `R`）・ppid・pgid・num_threads・starttime・stack だけ埋め、残りは 0。45 番目以降（`arg_start`、`exit_code` など）を読むプログラムが困る。`multi.c` の `proc_files.stat_fields` で全アーキ。**既報あり**: [「linux-user: Surface more /proc/self/stat fields to the emulated process」（steviea@google.com、2025-09-18）](<https://patchew.org/QEMU/20250918184935.2704752-1-steviea@google.com>)は 44 を 52 にして host の `stat` から13個を写す。patchew のページは「テスト用ツリーに当たった」ことしか示さず、レビューや merge は分からない。今のツリーには入っていない。

**N24 mmap の知らない PROT ビットで EINVAL にする。** `mmap(.., PROT_READ | 0x70000000, ..)`: aarch64 のカーネルは無視して成功、qemu は `validate_prot_to_pageflags()`（`mmap.c` 121〜、`target_mmap()` の 977〜981 行目）で EINVAL。`mprotect` はカーネルも EINVAL なので合う。影響は小さい。検査の根拠は「PROT のビットを全部確かめる」方針と読めるが、カーネルの `mmap` は無視する。既報は検索で見つからなかった。

**N25 iovec の2番目以降が不正だと、pipe や socket でも「部分転送」にする（設計上の近似）。** `lock_iovec()`（`syscall.c` 3128〜3150）は先頭だけが不正なら EFAULT、2番目以降なら以降を長さ 0 に潰して部分転送にする（コメントにある）。通常ファイルならカーネルも部分転送だが、pipe への `writev` はカーネルが EFAULT で何も書かず、pipe からの `readv` は EFAULT で何も読み出さず、unix stream の `sendmsg` は EFAULT。qemu は良い分を書いて 4 を返し、pipe に残らない。再現: `repro/iovec-partial-pipe.c`（全アーキで 4 件 FAIL）。

**N26 TCGETA / TCSETA / TCSETAW / TCSETAF が `struct termio`（18バイト）を int 1個として扱う。** `linux-user/ioctls.h` 16〜19 行目が `MK_PTR(TYPE_INT)`。`TCGETA` は先頭の4バイト（`c_iflag`、`c_oflag`）しか書かず、`c_cflag`、`c_lflag`、`c_line`、`c_cc[8]` は呼び出し側の値のまま。`TCSETA*` は4バイトしか読まず、残りがゴミの `struct termio` をカーネルに渡すので、pty の `c_lflag` が 0 になる（ECHO も ICANON も消える）。`struct target_termio` は `syscall_defs.h` 1218 行目にあるが配線されていない。全アーキで再現。ioctl の総当たりでも `TCGETA,PTM,OK` の書き込み内容のハッシュが native と違った（`TCGETS`、`TCGETS2` は一致）。ppc64le の ioctl 総当たりでは、この request 番号が ppc 用の別の値で、`TCGETA` と `TCSETA`（8 行）は ENOTTY（そもそも認識されない。ppc のカーネルは認識する。原因の箇所までは追っていない）。再現: `repro/ioctl-termio.c`。既報は検索で見つからなかった（検索で出たのは `ioctls.h` の古い版の写しだけ）。

N7（nice）は i386、s390x、ppc でも同じ（`nice-return-value.c` が各 3 件 FAIL）。

### 設計上の制限として確かめたもの（原因には数えない）

- **clone の flags**: `do_fork()` は「fork 相当」と「pthread_create 相当」の2通りしか受けず、`CLONE_PARENT`、`CLONE_UNTRACED`、`CLONE_PTRACE`、`CLONE_VM` だけ、SIGCHLD 以外の exit signal、`CLONE_NEW*` は EINVAL（`syscall.c` 7013〜7015、7117〜7119。212〜218 行目のコメントが「対応できない」と書いている）。特権なしの `CLONE_NEWUTS` などはカーネルが EPERM、root や user namespace の中では成功する。`repro/clone-flags.c`。
- **ENOSYS のもの**: `clone3`（`syscall.c` に case が無い）、`process_vm_readv` / `process_vm_writev`、`futex_waitv`、`set_robust_list` / `get_robust_list`（13585〜13600 行目、コメントで意図的）。結果として **robust mutex は owner のスレッドが死んでも `EOWNERDEAD` が返らず、待つ側が永遠に待つ**（`pthread_mutex_timedlock` が `ETIMEDOUT`。riscv64 だけは `EOWNERDEAD` が返ったが理由は調べていない）。`repro/unimplemented-by-design.c`。
- **netlink**: `socket(AF_NETLINK, .., NETLINK_GENERIC / NETFILTER / SOCK_DIAG)` は EPROTONOSUPPORT（`do_socket()` 3253 行目: `NETLINK_ROUTE`、`KOBJECT_UEVENT`、`AUDIT` だけ）。`NETLINK_ROUTE` で知らない型のメッセージは `send()` が失敗する（カーネルは NLMSG_ERROR を返す）。`repro/netlink-unsupported.c`。`ss`、`iw`、wireguard や nftables のツールが動かない。
- **ioctl**: `ioctls.h` に無い request は ENOTTY。総当たり（aarch64 と arm、distro と master で同じ 24 個）で、カーネルが認識するのに qemu が ENOTTY を返したのは次のとおり: `FIDEDUPERANGE`、`FIOQSIZE`、`FS_IOC_FSGETXATTR`、`FS_IOC_FSSETXATTR`、`FS_IOC_GETFSLABEL`、`FS_IOC_GETFSUUID`、`RNDGETPOOL`、`SIOCETHTOOL`（`ifr_data` がポインタ）、`SIOCGIFCOUNT`、`SIOCGMIIPHY`、`SIOCGMIIREG`、`SIOCOUTQNSD`、`TCGETX`、`TCSETX`、`TIOCCBRK`、`TIOCGDEV`、`TIOCGPKT`、`TIOCGPTLCK`、`TIOCGRS485`、`TIOCSBRK`、`TIOCSERGSTRUCT`、`TIOCSERGWILD`、`TIOCSIG`、`TIOCSRS485`。`multi.c` では `TIOCVHANGUP` も（カーネルは特権なしで EPERM、qemu は ENOTTY）。実用上は `ethtool`、`xfs_io` や `chattr -p`（project quota）、`duperemove`、シリアルのブレークが当たる。全体は `results/NATIVE-nlio-*.md` と `results/IOCTL-*.md`。
- `/proc/self/status` の `Threads:` と `/proc/self/task` は qemu の内部スレッド（RCU）が1つ増える（host の `/proc/self/` を素通ししている）。
- 配送される signal の `si_code`: s390x の SIGSEGV の `si_addr` は guest のアドレスと一致しない（ページ境界に丸める。実機の s390x がそうなので qemu のほうが本物に近いはずだが、s390x の native が無く確かめていない）。
- 32bit の arm、ppc、i386 の glibc は `time_t` が 64bit か 32bit かで同じ syscall 名の struct の大きさが変わる（Ubuntu の armhf と powerpc は 64bit）。生の旧 syscall に新しい struct を渡した行は X だけの差に見えるので読んで外した。

## 第四周（2026-11-03: 範囲を広げる）

「確かめていない」と前回書いた範囲のうち、i386 以外を当てた。方法は4つ。(1) 引数を1つずつ動かす sweep（`sweep.c` に `-DBITS`、`-DPATTERN`、`-DPATHS` を足した round 3）、(2) 実在のピアと実イベントを相手にする複数呼び出しの scenario（`src/multi2.c`、23 scenario、7アーキ）、(3) 既知の原因と同じ型の箇所を qemu のソースから拾って実行で確かめる、(4) errno だけ違う束と、aarch64 で既にずれている行の読み直し。新しい原因は **N27〜N39**（その後の確かめ残しの実行で **N40〜N44** を足して、合わせて 44 個。下の「第四周の確かめ残しを実行した結果」）。

### 条件（第四周で足したもの）

- **upstream master の先頭**: `~/GitHub/qemu-tip`（`git worktree`、`74f7bf4c59e6`、2026-11-02 の Arm の pull の merge。手を加えていない）。`--target-list=aarch64,arm,i386,x86_64,s390x,ppc,ppc64,riscv64-linux-user --disable-system --disable-tools`、`ccache`、`ninja -j1`、nice 19、`systemd-run --user --scope -p MemoryMax=3G` の中でビルドした。以下の「master」は第四周ではこのビルド（私が前に直した getrandom/sysinfo/getitimer の2本は入っていない）。第三周の `fa36fde7ace` との間は 267 commit で、`linux-user/` を触ったのは `c5b2f2334ec`（sparc の HWCAP）だけ。
- 実行は全部 `nice -n 19`、直列、2回ずつ（揺れた行は外す）。docker を使った分は、作ったイメージ（`qusd-empty`）を作業後に消した（前後の一覧は報告に貼った）。

### 方法ごとの結果

- **round 3 の sweep（aarch64 と arm、native と比べた）**: BITS は I 型の引数ごとに `1<<0`〜`1<<31`、`1<<32`、`1<<40`、`1<<63`、`0xffffffff`、`~0`、`0x7fffffff`、`0x5555..`、`0xaaaa..`（残りの引数は有効な値の基線。fd は通常ファイル、socket、ディレクトリ、`AT_FDCWD` の4通り）。PATTERN は P と S の引数をすべて、先頭 2 KB を 0xff、0x7f、0x80、0x01、'A'、'/'、0、0x10 で埋めたバッファに向け、長さは 8、72、256。PATHS は S の引数に、空文字、`reg/`、`..`、`//`、自己参照のシンボリックリンク、255・256・4095・4096・5000 文字の名前、`/proc/self/*`、`/dev/*` など約 50 通り。1回の行数は aarch64 が BITS 15936、PATTERN 9168、PATHS 11816、arm が 17582、10992、12936。結果は `results/SWEEP3-*.md`。**新しい原因は N31（recvfrom の alloca）だけ**で、ほかは既知（N10 の未知のフラグを捨てる件、N3、N18、別枠）に入った。arm では `_llseek` と `lseek` の directory が違うが、host の ext4 が directory の末尾を 64bit の hash（`0x7fffffffffffffff`）にするのに対し、native の互換実行は 32bit の hash（`0x7fffffff`）にするため（artifact）。`sync_file_range2` の94行は最初の native 2回が EINVAL で qemu が 0 だったが、同じ引数を後から native で走らせ直すと 0 になった（原因を切り分けていない。原因には数えない）。
- **同じ round 3 を除外していた syscall に、docker のコンテナの中で**: PATTERN だけ回した（aarch64 は 1回 5632 行、arm は 5424 行）。結果は `results/DANGER3-PATTERN-*.md`。新しい原因は出なかった（`msgsnd` が N18、`sendmsg` と `sendmmsg` が N3、arm の `munmap(0, ..)` の EPERM が N22）。BITS（aarch64 は 1回 13909 行）は、この箱が別の仕事で load average 16 になり、nice 19 のコンテナが進まなかったので止めた（部分的な出力は消した）。**この読みは違っていた**（第四周の続きで直した。下の「第四周の確かめ残しを実行した結果」）。PATHS は除外していた syscall では回していない。
- **order の束（errno だけ違う 4858 行）**: aarch64 の extra との比較を、errno の組と syscall で全部読んだ。qemu が EFAULT を返す行が 3241（qemu がバッファを先に lock する eager の仲間）、native が EFAULT で qemu が別の errno の行が 495（qemu が別の検査を先にする。`timer_settime` の timerid、`waitid`、`ppoll` など）、残りの 1122 行は全部、qemu が先に見る検査（`getsockopt` の level と optname、`accept4` の flags、`preadv` の vlen、`readv` の count など）で説明がついた。**この束の中に別の原因は見つからなかった**。ただし、両方失敗する行は、失敗のあとで両者が違う判断をしていても見えない。
- **aarch64 の qemu が既にずれている行に x86_64 だけの差があるか**: aarch64 の native と distro の qemu が違い、qemu-x86_64 でも比べられた 11305 行は、**11305 行すべてで qemu-x86_64 が qemu-aarch64 と同じ答え**だった。aarch64 でずれている行に x86_64 だけの原因は無い（前に見た 584 行がその差の全部）。
- **master の先頭で既存の再現を再実行**（`results/REPRO.md`、35 本）: N1〜N26 は、直ったものが無かった（`msgsnd-size` が guest の配置で毎回結果が入れ替わるのは前と同じ）。N8（`getsockopt(SO_RCVTIMEO)` が長さ 0）も `74f7bf4c59e6` で残っている。
- **multi2.c**（23 scenario、約 1.7 万観測のうち 1.5 万が option 番号の総当たり。aarch64 と arm は native と、ほかは aarch64 の native を基準に比べた。`results/MULTI2.md`、option の全体は `results/SOCKOPT.md`）: 新しい原因 N27〜N30、N32〜N39 はここから出た。

### 第四周の確かめ残しを実行した結果（2026-11-03 の続き）

「確かめていないこと」に挙げていた (a) i386 の一発呼び出し、(b) ppc64、ppc64le、mips、loongarch64 の C ライブラリ付きシナリオ、(c) 除外した syscall の BITS と PATHS（コンテナ）、(d) BE の CAN と ALG の sockaddr と IP_PKTINFO などの cmsg、(g) MIPS の signal 番号、(i) `MAP_NORESERVE`／`MAP_LOCKED` の `VmFlags`、そして `sin6_scope_id` の 2023 年の修正の向きを実行した。ここで**新しい原因 N40〜N44** が出て、N11、N12、N13、N33〜N35 は ppc64 や MIPS でも実行で確かめた（各原因の段落に書いた）。

- **条件**: upstream master の先頭は `git fetch` で `74f7bf4c59e6` のまま。MIPS の head ビルドは `~/GitHub/qemu-tip/build-mips`（`mips-linux-user,mips64-linux-user`、同じ commit、`ninja -j1`、nice 19、`ccache`）。mipsel、mips64el、ppc64le、loongarch64 は head のビルドが無く、`~/GitHub/qemu/build-sweepx` の `fa36fde7ace` を「master」に使った（第三周のビルドで、head との間で `linux-user/` を触った commit は sparc の HWCAP だけ）。**C ライブラリ**: この箱の Ubuntu（arm64）に cross gcc が無い ppc64（BE）、MIPS の4つの ABI、ppc64le、loongarch64 は、Debian sid の cross sysroot の `.deb` を docker のコンテナで取り（`tools/fetch-sysroot.sh`。`debian:13-slim` の arm64 を `--rm` で走らせ、`.deb` を書き出すだけ）、host の clang と lld で static にビルドした（`tools/cc-sysroot.sh`。ppc64 BE の glibc は ELFv1 で lld が受けないので、リンクだけ GNU ld）。ホストには何も install していない。使い終えた docker のイメージ（`debian:13-slim`、`qusd-empty`）は消し、作業の前後で `docker ps -a` と `docker images` が一致することを確かめた。全部 nice 19、直列。load average は見た範囲で最大 2.6。
- **i386 の一発呼び出し（freestanding の sweep、`ONLY=tip` の `run-xarch.sh`）**: distro と head の qemu-i386 を2回ずつ。比較できた 25500／25501 行、X-only は 313／336 行（`results/XARCH-i386-distro.md`、`XARCH-i386-tip.md`）。内訳は order、zero-count shortcut、i386 の ABI が原因のもの（`fadvise64`、`pread64`、`pwrite64` は 64bit の引数が2つのレジスタに分かれるのに、sweep は aarch64 の表のまま1つの引数として渡す。`gettimeofday` は i386 の `struct timeval` が 8 バイトなので書き込みの検出が違う）と、distro だけの `rt_sigaction` 6 行（`nohup` で起動したため。第三周と同じ）。**新しい原因は出なかった**。
- **ppc64（BE 64bit）、ppc64le、MIPS の4つの ABI（mips、mipsel、mips64、mips64el）、loongarch64 の `multi2.c` と `multi.c` と repro**（`run-multi-extra.sh`、`results/MULTI-EXTRA.md`、`results/EXTRA-REPRO.md`、`results/extra/`）: 基準は aarch64 の native。ppc64 では N11、N12、N13、N29、N33〜N35 が出て、ppc64le では N13、N29 が出た。ppc64 の `multi.c` で `timer_settime` などが EINVAL になるのは、ハーネスが raw の `timer_create` で 4 バイトの id を 8 バイトの `timer_t` の先頭に書かせ、BE では上位に入る（native の ppc64 でも同じ）ため。`ioctl_pty.TCGETS_badptr`／`TCSETS_badptr` が ppc、ppc64、ppc64le で EFAULT でなく ENOTTY になる件は、本物の ppc の kernel の答えが分からず（基準が aarch64 の native）、**原因に数えていない**。MIPS では N11、N12（mips64）、N29、N33〜N35、N39（msqid_ds。arm と同じ退行）に加えて **N40（si_code）と N44（pidfd_send_signal の si_signo）** が出た。MIPS の差のうち ABI で説明がつくもの（`rt_sigprocmask` などの sigsetsize が 16、`SOCK_STREAM` が 2、`SIGCHLD` が 18、`SOL_SOCKET` が 0xffff、errno の 146 など）は読んで外した。`multi.c` の `sig_faults.illegal`／`breakpoint` が MIPS と loongarch64 で `n=0` なのは、ハーネスにその命令が書かれていないため。loongarch64 は ppc64le と同じく、ABI 由来を除いて差が無かった。`openat2_size32_zero_tail` が aarch64 以外で E2BIG になるのは、テストが 24 バイトの構造体を 32 バイトと申告して後ろのスタックを読ませているため（ゴミの配置の違い。原因ではない）。
- **BE の CAN と ALG の sockaddr、cmsg**（`run-can.sh`、`repro/be-can-alg-cmsg.c`、`results/CAN.md`）: ソースを読んだだけだった N34 の CAN と ALG、N35 の IP_PKTINFO などが、実行でそのとおりになった（N34、N35 の段落）。CAN は `src/vcan-setup.c` が rtnetlink で `vcan0` を作るので `--cap-add NET_ADMIN` のコンテナの中で回した（`--privileged` ではなく、ネットワークは `none`、ルートは読み取り専用。**コンテナが `vcan` を autoload したので、host の kernel に `vcan` のモジュールが載った**。`can` と `can_raw` は最初の確認の `socket(AF_CAN)` でも載っている）。
- **MIPS の signal 番号**（`repro/signal-numbers.c`、`repro/mips-si-code.c`、`repro/kill-blocked-sync-signal.c`、`repro/sigqueue-chld-io.c`）: 1〜64 の各番号で `kill`、`tgkill`、`pidfd_send_signal`、`sigqueue`、`sigprocmask`、`sigpending`、`sigtimedwait`、`signalfd`、ハンドラの signo と `si_signo`、子が signal で死んだときの `WTERMSIG` と `waitid` の `si_status`、`prctl(PR_SET_PDEATHSIG)`、`fcntl(F_SETSIG)`、`timer_create`、`/proc/self/status` の `SigCgt` を native の aarch64 と qemu の各 guest で比べた。**番号の対応そのもの（kill、wait status、signalfd、siginfo、sigset）は MIPS でも 1〜60 で全部合った**。差は次のとおり: (1) 61〜64 は全 guest で使えない（設計。下の「設計上の制限」）、(2) `clone(flags = sig)` の exit signal は SIGCHLD 以外が全 guest で EINVAL（設計、既に書いた）、(3) `SigCgt` は host の番号で出るので、MIPS で 47／60 が違う（aarch64 などでも RT の番号が 2 ずれて 30／60 が違う。`/proc/self/status` を素通ししているため）、(4) MIPS だけの差が **N40 と N44**、(5) どの guest にも出る差が **N41、N42、N43**（signal の番号と無関係に見つかったもの）。MIPS の trap 命令は SIGILL と SIGTRAP の `si_code` を MIPS の kernel のソース（`arch/mips/kernel/traps.c` は `force_sig(SIGILL)` など）と qemu の `linux-user/mips/cpu_loop.c` で読み比べて、同じ形（`force_sig`）なのを見たが、実行はしていない。
- **`MAP_NORESERVE`／`MAP_LOCKED` が `VmFlags` に出ない件**: 原因は **qemu が `/proc/self/smaps` を自分で作っている**ことだった（`open_self_smaps()`、`syscall.c` 8515〜8560。commit `77ae5761f3c` "linux-user: Emulate /proc/self/smaps"）。`VmFlags` は guest のページの属性から `rd wr ex sh mr mw me ms` だけを出す（`me` は PAGE_EXEC のときだけで、kernel の VM_MAYEXEC ではない）ので、`nr`、`lo`、`ac`、`gd`、`dc`、`dd` は出ず、`Rss` や `Pss` も 0、`Anonymous` は mapping の大きさ。host の mmap には `MAP_NORESERVE` と `MAP_LOCKED` が渡っていて（`strace` で確認）、qemu のプロセスを host から読むと（`/proc/<qemu の pid>/smaps`）同じ mapping が `me nr` と出る。つまり host の VMA は正しく、guest に見せる smaps が作り物。MDWE ではなかった（最初の推測は外れ）。**設計上の制限**で、原因には数えない。
- **除外した syscall の PATHS をコンテナの中で**（`run-danger3.sh`、aarch64 と arm、各 15120 行、`results/DANGER3-PATHS-*.md`）: 新しい原因は出なかった（order と ENOSYS だけ。`setxattrat`、`removexattrat`、arm は `file_setattr`、`open_tree_attr`）。**BITS も回した**（aarch64 は native 13909 行に対して qemu 13100 行、arm は native 13224 行に対して qemu 12415 行）。**新しい原因は出なかった**。aarch64 の distro 13064 行と head 13063 行のうち、既知の別枠（order、ENOSYS）以外は、`msgsnd` の SIG11 25 行が N18、`sendmmsg` の SIG11 34 行が N3、`fallocate` の 1 行（128 MB の tmpfs の残り容量の差と読んだ。原因には数えない）、`mlockall` の 2 行（設計上の差）、distro だけの `madvise` と `mlock2`（master で直っている）。arm の 12384 行は、同じ `msgsnd` と `sendmmsg` に加えて、`mprotect`、`munlock`、`munmap`、`mremap`（N22 の穴のある範囲。`mremap(未割り当ての old_address, 8, 8, 0)` は native が EFAULT で qemu-arm が成功してその番地を返す行が 12 行あり、N22 と同じ型）、`brk`（32bit の値の違いで既知）、`sendmsg` と `sendmmsg` の flags の bit31（互換実行の native との差）。**前回 BITS を止めた理由の読み違えを直す**: 前回は「別の仕事で load average が 16 になり、nice 19 のコンテナが進まなかった」と読んだが、本当の原因は別だった。コンテナの中では qemu が PID 1 になり、BITS の `kill(0, sig)` の行（process group 全体への signal）で `docker run` が終わらなくなる（`kill` だけを回しても同じで、2回とも同じ行で止まった）。native は kernel が PID 1 に default action の signal を届けないので問題にならないが、qemu が PID 1 だと、signal で死んだ guest が qemu 自身に送り直す signal が届かず、qemu が終われない、というのが私の読み（qemu 側のコードは追っていない）。`--init` を付けると `docker run` が出力なしで終了コード 130 のまま直ちに終わった（init も process group に入っていて signal で死ぬためと読んだ）ので、直らない。**`kill`、`tkill`、`tgkill`、`rt_sigqueueinfo`、`rt_tgsigqueueinfo`、`pidfd_send_signal` の 809 行を qemu の側から除いて**（`SKIP_SYSCALLS`、native はそのまま回した）回すと1分で終わった（`run-danger3.sh`、`results/DANGER3-BITS-*.md`）。
- **`sin6_scope_id` の 2023 年の修正の向き**: 修正が直したのは target→host の向きだけで、host→target の `tswap16` が残っている。経路の一覧は N33。

### 新しい原因

各原因の「再現」は `repro/`、結果は `results/REPRO.md`（aarch64 と arm は native と並べ、ほかは qemu だけ）。行番号は `~/GitHub/qemu-tip` の `linux-user/`。検索で出なかったことは「無い」の証拠ではない。

**N27 fd を作ってからコピー出しに失敗すると、fd が閉じられない。** `do_pipe()`（`syscall.c` 1641〜1673）は host の `pipe2()` を呼んでから `put_user_s32()` する。guest のポインタが不正だと EFAULT を返すが、2本の host fd は開いたまま（kernel は2本とも閉じて EFAULT）。`do_socketpair()`（3631）も同じ。未知のフラグを渡した `pipe2` は、成功して fd を2本作るので（N10）、その意味でも漏れる。逆向きの差として、`socketpair(AF_UNSPEC, ...)` のように kernel が失敗する呼び出しでも、kernel は先に予約した fd 番号を `sv[]` に書く（`__sys_socketpair()` が `put_user` を `sock_create()` より前に置く）が、qemu は失敗のとき何も書かない。guest から見える差は「失敗の次の `open()` の番号が2つずれる」こと。再現: `repro/fd-leak-on-failure.c`（aarch64 の native は全部 PASS。distro 10.2.1 と master で FAIL）。既報は検索で見つからなかった（`do_pipe` に触る 2022 年の commit は `pipefd[1]` の型の件）。

**N28 小さい control バッファで SCM_RIGHTS を受けると、MSG_CTRUNC が guest に届かず、fd も残る。** `do_sendrecvmsg_locked()` は host に guest の2倍の control バッファを渡す（3369〜3371）ので、guest のバッファに入らない fd も qemu プロセスに届く。`host_to_target_cmsg()`（1871〜）は入りきらないときに guest の `msg_flags` へ `MSG_CTRUNC` を立てる（1903、1933）が、呼び出し側が直後に `msgp->msg_flags = tswap32(msg.msg_flags)` で上書きする（3430）。host の flags にその bit が無ければ消える。結果、guest は fd も `MSG_CTRUNC` も受け取らず、qemu には届いた fd が閉じられないまま残る（kernel は入りきらない fd を閉じて `MSG_CTRUNC` を立てる）。再現: `repro/fd-leak-on-failure.c` の最後の2件。既報は検索で見つからなかった（2017 年の `host_to_target_cmsg` の長さの修正が CTRUNC を立てる処理を入れた commit で、上書きは扱っていない）。

**N29 IPPROTO_TCP と IPPROTO_UDP の option を全部 int 1個として扱う。** `do_setsockopt()` の `case SOL_TCP: case SOL_UDP:`（2132〜2141）は4バイトだけ読んで host に `sizeof(int)` で渡し（optlen < 4 は EINVAL）、`do_getsockopt()` の `int_case:`（2849〜2883）は host に 4 バイトの領域を渡す。ソースのコメントは "TCP and UDP options all take an 'int' value"。実際に、`TCP_INFO`（kernel 7.0 で 280 バイトの構造体）は 4 バイト、`TCP_CONGESTION` は "cubi" で長さ 4、`setsockopt(TCP_CONGESTION, "cubic", 5)` は "cubi" を読んで ENOENT、`TCP_FASTOPEN_KEY`（16 バイト）は EINVAL、`TCP_ULP` は ENOENT でなく EINVAL。再現: `repro/tcp-udp-options-as-int.c`（distro、master ともに5件 FAIL）。既報は検索で見つからなかった（このコメントは 2020 年の UDP option を足した [commit](<https://github.com/qemu/qemu/commit/fe51b0a5979e94fd1853996ea0613089f4528340>) が入れたもの）。`ss -i` や gRPC のような `TCP_INFO` を読む道具、`TCP_CONGESTION` を切り替えるサーバが当たる。

**N30 int の option を 2 か 3 バイトの長さで getsockopt すると、1 バイトしか書かない。** `int_case:` の末尾 `if (len == 4) put_user_u32(val) else put_user_u8(val)`（2874〜2878）。長さは 2 か 3 と報告するのに書くのは先頭の1バイト。kernel は `min(len, 4)` バイトを書く。SOL_SOCKET、IP、IPv6 の int の option 全部に当たる（`results/SOCKOPT.md`）。再現: `repro/getsockopt-short-int.c`。影響は小さい。既報は検索で見つからなかった。

**N31 recvfrom の addrlen、sched_getaffinity と sched_setaffinity の len でも alloca() する（N3 の別の場所）。** `do_recvfrom()` の `addr = alloca(addrlen)`（3722、`(int)addrlen < 0` だけ弾く）。`sched_getaffinity`（12008）と `sched_setaffinity`（12047）は `mask_size` を `alloca()` する（`arg2` がワードの倍数なら通る）。`recvfrom(.., &len)` の `len = 0x7fffffff`、`sched_getaffinity(0, 0x10000000, buf)`、`sched_setaffinity(0, 0x10000000, buf)` で qemu が SIGSEGV（kernel はそれぞれ EAGAIN、成功、EINVAL）。round 3 の PATTERN で見つけた（`0x7f7f7f7f` で埋めたバッファの addrlen）。`getsockname`、`getpeername`、`accept4`（3553、3585、3617）も `alloca(addrlen)` だが、その前に `lock_user` するので落ちずに EFAULT になる（kernel は成功か ENOTCONN、eager の仲間）。再現: `repro/alloca-more.c`（aarch64 と s390x で FAIL を確認）。既報は検索で見つからなかった（`sched_getaffinity` の過去の修正はいずれも guest のバッファを越えて書く件と mask の long の大きさの件）。

**N32 msgrcv が失敗すると、qemu の未初期化のヒープを guest の mtype に書く。** `do_msgrcv()`（4413〜4463）は `host_mb = g_try_malloc(msgsz + sizeof(long))`（ゼロ初期化なし）を作り、host 呼び出しの戻り値に関係なく `target_mb->mtype = tswapal(host_mb->mtype)`（4456）を実行する。ENOMSG、EAGAIN、E2BIG のとき guest の message バッファの先頭の語に qemu のヒープの中身（`0xaaaabf035` のような qemu のポインタの断片）が入る。kernel は失敗のとき触らない。guest が qemu のアドレス空間配置を見られるので、ASLR の情報の漏れでもある。再現: `repro/msgrcv-uninit-mtype.c`（native は 4 回中 0 回、qemu は 3 回、distro と master の両方、i386 でも）。既報は検索で見つからなかった（出たのは `msgrcv` の ENOMSG の errno 対応と、負の msgsz の修正だけ）。

**N33 host_to_target_sockaddr() が `sin6_scope_id`（32bit）を tswap16 で変換する（BE の guest）。** 1770 行目の `target_in6->sin6_scope_id = tswap16(...)`。`target_to_host_sockaddr()`（1730）は tswap32 で正しい。BE の guest（s390x、ppc、ppc64、mips、mips64）で link-local アドレスに bind して `getsockname` すると、scope id が 2 のところ 131072（0x20000）になる（tswap16 が 32bit の欄の下位 16bit だけ入れ替えて、上位に 0x0002 が残るため）。LE の guest は無事。再現: `repro/be-sockaddr-cmsg.c` の1件目（この箱に link-local の IPv6 アドレスが無いと SKIP）。
**2023 年の修正がどちらの向きを直したか**（`~/GitHub/qemu-tip` で `git show 44cf6731d6b9` と `git blame` で確かめた）: [2023-03 の「linux-user: fix sockaddr_in6 endianness」](<https://qemu.googlesource.com/qemu/+/44cf6731d6b9a48bcd57392e8cd6f0f712aaa677%5E%21/linux-user>)（Mathis Marion、Laurent Vivier が merge、`syscall.c` に 5 行足すだけ）の差分は **`target_to_host_sockaddr()` の中**（hunk の見出しと前後の `lladdr->sll_ifindex = tswap32(...)` がそれ）で、足したのは `in6addr->sin6_scope_id = tswap32(in6addr->sin6_scope_id)`。つまり直ったのは **target→host の向き**（bind、connect、sendto、sendmsg の msg_name）だけ。**host→target の `tswap16` は直っていない**。この行は 2017-02 の `ee1ac3a1822`（Helge Deller、"linux-user: Add sockopts for IPv6 ping and IPv6 traceroute"）が入れたもの（`git blame` で確かめた）で、今の head（`74f7bf4c59e6`）にもそのまま残っている。残っている経路は `host_to_target_sockaddr()` の呼び出し元すべて: `do_getsockname`（3622）、`do_getpeername`（3590）、`do_accept4`（3558。accept も）、`do_recvfrom`（3741）、`do_sendrecvmsg_locked`（3432。recvmsg と recvmmsg の msg_name）、`host_to_target_cmsg()` の IP_RECVERR と IPV6_RECVERR の offender（2024、2079）。**実行で確かめたのは getsockname だけ**（s390x、ppc、ppc64、mips、mips64 で FAIL、LE の guest は PASS）で、ほかの経路は同じ関数を通るのでソースを読んだだけ。修正は `tswap16` を `tswap32` に替える1か所。**既報の修正の半分が抜けている型**（N2 と同じ）。

**N34 UNIX、NETLINK、PACKET、INET6 以外の family の sockaddr を byte order 変換せずに渡す（BE の guest）。** `target_to_host_sockaddr()`（1675〜1735）は上の4つだけ変換し、残りは `memcpy` する。kernel は `sockaddr_vm` の `svm_port` と `svm_cid`、`sockaddr_can` の `can_ifindex`、`sockaddr_alg` の `salg_feat` と `salg_mask` などを host の byte order で読む。**実行で確かめた**（第四周の続き）: vsock は s390x、ppc、ppc64、mips、mips64 で `bind(AF_VSOCK, port 80)` が native の EACCES でなく成功し、port `0x4000` は EINVAL（BE の値を host が 0x00400000 と読む）、`getsockname` で port が戻らない。**CAN** は `vcan0` のある network namespace（docker のコンテナを `--cap-add NET_ADMIN` で1つ立て、`src/vcan-setup.c` が rtnetlink で作った。`run-can.sh`、`results/CAN.md`）で、s390x と ppc の distro と master が `bind(CAN_RAW, can_ifindex = 2)` に ENODEV（native は 0。host が 0x02000000 番のデバイスを探す）、`getsockname` は `can_ifindex = 0`。**ALG** は `feat = 0, mask = 0x1000`（CRYPTO_ALG_KERN_DRIVER_ONLY だけ立てる）の bind が EINVAL（native は 0）、`feat = mask = 0x1000` の bind が EINVAL（native は ENOENT）。BE が 0x1000 を 0x00100000 と読み、`alg_bind()` が許さないビットだから（s390x、ppc、ppc64、mips、mips64 の distro と master。docker の既定の seccomp は `socket(AF_ALG)` を EPERM にするので、ALG はコンテナの外で回した）。LE の guest（aarch64、ppc64le、mipsel、mips64el、loongarch64）は全部 PASS。再現: `repro/be-sockaddr-cmsg.c` の2・3件目と `repro/be-can-alg-cmsg.c`。既報は検索で見つからなかった。

**N35 sendmsg の ancillary data は SCM_RIGHTS、SCM_CREDENTIALS、SOL_ALG だけ変換し、ほかは byte order をそのまま渡す。** `target_to_host_cmsg()`（1777〜1869）の `else` は "Unsupported target ancillary data" を log して `memcpy`（1855〜1859）。受け取る側の `host_to_target_cmsg()` は `IP_TTL`、`IP_TOS`、`IP_PKTINFO`、`IPV6_*` などを変換するので非対称。**実行で確かめた**（第四周の続き、UDP の loopback で送って受信側で値を読む。`repro/be-can-alg-cmsg.c`）: BE の guest（s390x、ppc、ppc64、mips、mips64、distro と master）で、`IP_TOS` と `IP_TTL` は EINVAL、`IP_PKTINFO`（`ipi_ifindex` = lo）と `IPV6_PKTINFO` は ENODEV（host が 0x01000000 番のデバイスを探す）、`IPV6_TCLASS` は EINVAL、`IPV6_HOPLIMIT` は**エラーにならず**受信側に hop limit 0 が届く（無言で値が変わる）、`UDP_SEGMENT = 2` で 6 バイトを送ると3つに分かれず1つのまま。LE の guest は全部 PASS。既報: [2017 年の Helge Deller の patch](<https://patchew.org/QEMU/20170218083114.GA3424@ls3530.fritz.box/>)が `IP_TOS` と `IPV6_TCLASS` を `target_to_host_cmsg()` に足す内容だったが、今のツリーの `target_to_host_cmsg()` には無い（merge されなかったか後で消えたかは調べていない）。関連: gitlab の issue 127（"linux-user missing cmsg IP_PKTINFO support ("Unsupported ancillary data: 0/8")"、2026-01-02 に close）は同じ log 行の話だが、コメントは読めなかった（API が認証を要求した）。

**N36 `SEM_STAT_ANY`、`MSG_STAT_ANY`、`SHM_STAT_ANY`（Linux 4.17）が EINVAL。** `do_semctl()`（4111）、`do_msgctl()`（4332）、`do_shmctl()`（4565）が `*_STAT` までで、`_ANY` の case が無い（差は読み取り権限の検査を飛ばすことだけ）。再現: `repro/sysv-stat-any.c`（native は PASS、qemu は3件とも EINVAL）。既報は検索で見つからなかった。

**N37 s390x の ipc_perm.mode を tswap16 で変換する（SysV IPC の構造体）。** `target_to_host_ipc_perm()` と `host_to_target_ipc_perm()`（`syscall.c` 3868〜）は `mode` を、alpha、mips、ppc 以外では `tswap16()` で変換する。ところが s390x の `target_ipc_perm.mode` は 64bit では 32bit の `abi_uint`（`linux-user/s390x/target_structs.h`。kernel の `__kernel_mode_t` が s390x では unsigned int）。BE の guest では 32bit の欄を 16bit で swap すると 0 になる。結果、`semctl`、`msgctl`、`shmctl` の `IPC_STAT` が mode を 0 で返し、**`IPC_SET` で mode 0640 を渡すと mode 0 が保存されて、その後は所有者でも EACCES**（`shmctl(IPC_STAT)` や `semctl(SETALL)` が失敗する）。再現: `repro/sysv-ipc-struct-be.c`（s390x で FAIL 4件。aarch64 の native、i386、ppc の mode は PASS）。既報は検索で見つからなかった（出たのは 2013 年と 2019 年の IPC の struct の整理の patch だけ）。

**N38 ppc（32bit BE）の semid_ds が generic の layout で、時刻が上位の語に入る。** `target_semid64_ds`（`syscall.c` 3849〜3865）は asm-generic の形（`sem_otime, __unused1, sem_ctime, __unused2, sem_nsems`）で、ppc 用の定義が無い。powerpc の kernel は 32bit では `sem_otime_high, sem_otime, sem_ctime_high, sem_ctime, sem_nsems`。qemu は時刻を kernel の `sem_otime_high` の位置に書くので、guest の libc が読む `sem_otime` と `sem_ctime` は書かれないまま（`semctl(IPC_STAT)`）。msg と shm の時刻は ppc 用の定義があり合っていた（ppc64 は未確認）。再現: `repro/sysv-ipc-struct-be.c`（ppc で2件 FAIL）。既報は検索で見つからなかった。

**N39 SysV IPC の構造体: arm と MIPS（o32）で msqid_ds の欄が1語ずれる（v11.1.0 の退行）、arm の semid_ds と shmid_ds は時刻の上位の語が書かれない。** `target_msqid_ds`（`syscall.c` 4235〜）は `msg_stime`、`msg_rtime`、`msg_ctime` を `target_time64_t`（`abi_ullong`）で宣言する。ARM EABI と MIPS o32 では 64bit 型が 8 バイト境界なので、36 バイトの `ipc64_perm` の後ろに 4 バイトの穴ができて offset 40 から始まり、kernel（と glibc）の layout「32bit の語が2つずつ、offset 36 から」と1語ずれる。結果、`msgctl(IPC_STAT)` の時刻は上位の語に入り（下位の語は書かれない）、`msg_qnum` に `msg_cbytes` が、`msg_qbytes` に `msg_qnum` が、`msg_lspid` に `msg_qbytes` が入る（1通 3 バイト送って `qnum=3 cbytes=0 lspid=16384`。native は `1 3 自分の pid`）。**これは退行**: 原因は `9e3df3019d2`（Helge Deller、2026-07-28、"linux-user: Fix msqid_ds struct wrt 32-bit big endian architectures"、v11.1.0〜v11.1.2 に入っている）が `abi_ulong` の対を `target_time64_t` に替えたこと。distro の 10.2.1 は arm と mipsel で msgctl の欄が全部合う（`results/REPRO.md` の arm distro は `msg_stime` と `qnum` が PASS、mipsel の distro も PASS）。master の先頭で arm、mips、mipsel が FAIL（`results/REPRO.md`、`results/EXTRA-REPRO.md`）。同じ構造体の `msg_lspid`／`msg_lrpid` は `518a4aa01b8`（2026-07-24、no92）が `abi_int` に直している。`semid_ds` と `shmid_ds` は時刻の欄（`sem_otime`、`sem_ctime`、`shm_atime` など）の上位の語（`__unused1` など）に書かず、kernel は書くので、呼び出し側が構造体をゼロにしていないと（armhf の glibc の `time_t` は 64bit）上位がゴミの時刻になる（こちらは distro でも同じで退行ではない）。i386（64bit 型が 4 バイト境界）と x86_64 は合う。`multi2.c` の `ipc_msg.stat` では `lrpid` に pid が入って毎回値が変わり、揺れた行として比較から外れていた（**揺れた行を外す方式が、ずれた欄が pid を含むと本物の違いを隠す**）。再現: `repro/sysv-ipc-struct-be.c`（arm の native は PASS、qemu-arm は5件 FAIL。mips と mipsel は msgctl の2件が master で FAIL）。既報: [2020-05 の thread](<https://lists.gnu.org/archive/html/qemu-devel/2020-05/msg07752.html>)が `target_msqid_ds` を y2038 の layout に直したこと、[2024-03 の Max Filippov の patch](<https://patchew.org/QEMU/20240329223653.155786-1-jcmvbkbc@gmail.com/>)が 32bit PPC、SPARC と BE の MIPS、Xtensa の時刻の順を直したことは分かったが（題と要約を読んだだけ）、8 バイト境界の穴の件は検索で見つからなかった。

**N40 MIPS の guest が受け取る `si_code` の SI_TIMER、SI_MESGQ、SI_ASYNCIO が host の値のまま。** MIPS の kernel は `arch/mips/include/uapi/asm/siginfo.h` で SI_ASYNCIO = -2、SI_TIMER = -3、SI_MESGQ = -4 と定義し直す（asm-generic は SI_TIMER = -2、SI_MESGQ = -3、SI_ASYNCIO = -4）。qemu は `host_to_target_siginfo_noswap()`（`signal.c` 340〜420）で `si_code` をそのまま guest に渡し、`syscall_defs.h` 633〜637 の `TARGET_SI_*` は汎用の値だけ。MIPS の guest は、kernel が SI_TIMER を送ったときに SI_ASYNCIO（-2）を受け取る。**目に見える結果は glibc の `SIGEV_THREAD` タイマーが一度もコールバックを呼ばないこと**（glibc の helper thread は `si_code == SI_TIMER` のときだけ関数を起動する。[`sysdeps/unix/sysv/linux/timer_routines.c` の71行目](<https://raw.githubusercontent.com/bminor/glibc/master/sysdeps/unix/sysv/linux/timer_routines.c>)を取得して確かめた）。再現: `repro/mips-si-code.c`（mips、mipsel、mips64、mips64el で3件 FAIL。aarch64、ppc64 など ほかの guest は PASS）。distro の 10.2.1、head の mips と mips64、fa36fde7ace の mipsel と mips64el で同じ。既報は検索で見つからなかった（検索で出たのは 2014 年の `timer_create` の sigevent の変換の修正だけ。[commit](<https://qemu.googlesource.com/qemu/+/c065976f2bca9b87bc699c5fdeb4d3ff1299b8c4%5E%21>)）。

**N41 `kill(getpid(), SIGSEGV/SIGBUS)` を guest が block していると、そのシグナルが失われる。** `process_pending_signals()`（`signal.c` 1414〜1415）は guest の block マスクを host に反映するときに SIGSEGV と SIGBUS を外す（host でこの2つを block すると qemu 自身の fault が致命になるため、コメントがそう書く）。その結果、block 中の SIGSEGV／SIGBUS を `kill()` で自分に送ると host では即座に配送されて qemu の内部の表に入り、guest の `sigpending()`、`sigtimedwait()`、`signalfd` からは見えない（kernel はこの3つに pending として見せる）。再現: `repro/kill-blocked-sync-signal.c` の SIGSEGV と SIGBUS（aarch64、arm、x86_64、i386、s390x、riscv64、ppc ほか全部で FAIL、master の先頭で確認）。構造上の制限に近く、直し方は自明でない。既報は検索で見つからなかった。

**N42 guest が SIGILL か SIGFPE を block して、プロセス宛てのそのシグナルを受けると、qemu が host の SIGSEGV で落ちる。** `kill(getpid(), SIGILL)` を guest が block した状態で送ると、kernel は block していないスレッドに配送する。`qemu_thread_create()`（`util/qemu-thread-posix.c` 441〜445）は新しいスレッドで SIGSEGV、SIGFPE、SIGILL だけ block しないので、`call_rcu` スレッドが受け取る。そこで `host_signal_handler()`（`signal.c` 1037〜）が `thread_cpu`（このスレッドでは NULL）を使い、1041 行目の `get_task_state(cpu)` で NULL を読んで落ちる（gdb: `Thread 2 "call_rcu" received signal SIGSEGV ... host_signal_handler (host_sig=4) at ../linux-user/signal.c:1041`）。単独のプロセスでは SIGILL が 10 回中 10 回、SIGFPE が 9 回、fork した子では 20 回中 SIGILL 16〜17、SIGFPE 16〜18 回落ちた（どのスレッドが選ばれるかの競合で、毎回ではない）。distro の 10.2.1 と head の両方。guest が自分の qemu を落とすだけ。確かめたのは自分への `kill(getpid(), ...)` で、ほかのプロセスから `kill` された場合も同じ経路のはずだが確かめていない。再現: `repro/kill-blocked-sync-signal.c` の SIGILL と SIGFPE。既報は検索で見つからなかった。

**N43 `sigqueue()` や timer が送る SIGCHLD と SIGIO の `si_value` が壊れる。** `host_to_target_siginfo_noswap()`（`signal.c` 386〜）は `si_code` が SI_USER、SI_TKILL、SI_KERNEL 以外だと、union のどのメンバーが有効かを**シグナル番号だけで**推測する（コメントに "Make best guess based on signal"）。SIGCHLD は child の layout、SIGIO は poll の layout として読むので、`si_code` が SI_QUEUE や SI_TIMER の `_rt` layout のときも誤る。`sigqueue(self, SIGCHLD, {99})` は `si_value` が 65（wait status のシグナル番号変換を通る）、`sigqueue(self, SIGIO, {99})` は値が `si_uid` に入って `si_value` が未設定になる。timer の signal が SIGCHLD か SIGIO のときも同じ。再現: `repro/sigqueue-chld-io.c`（全アーキで2件 FAIL）。distro と head で同じ。既報は検索で見つからなかった。

**N44 `target_to_host_siginfo()` が `si_signo` の番号を host の番号に直さない。** `signal.c` 496 行目の `__get_user(info->si_signo, &tinfo->si_signo)` は guest の番号をそのまま入れる。`rt_sigqueueinfo` は kernel が `si_signo` を引数の `sig` で上書きするので気づかないが、`pidfd_send_signal(pidfd, sig, &info, 0)` は kernel が `info.si_signo == sig` を要求する（`sig` の引数は変換される）。シグナル番号が host と違う guest（MIPS）で `pidfd_send_signal` に siginfo を付けると EINVAL（qemu の `-strace` で host への引数が `SIGUSR1` と `si_signo=SIGSTKFLT` になっていることを確かめた）。aarch64 など番号が同じ guest は無事。alpha、sparc、hppa も同じはず（確かめていない）。再現: `repro/mips-si-code.c` の3件目（mips、mipsel、mips64、mips64el で FAIL）。既報は検索で見つからなかった。

### 第三周の項目の master 先頭での状態と、distro だけの差

- 第三周までの原因 N1〜N26 は、`74f7bf4c59e6` でも全部残っている（再現プログラムの結果は `results/REPRO.md`）。
- **distro 10.2.1 だけ**: `TIOCGSID` が `getpid()` と合わない値を返す（`tcgetsid()` が 0）。master の先頭では直っている。

### 設計上の制限として確かめたもの（第四周で足す）

- **`setrlimit`/`prlimit64` の RLIMIT_AS、RLIMIT_DATA、RLIMIT_STACK は成功を返して何もしない**（`syscall.c` 10979〜10993 のコメントが理由を書いている）。`ulimit -v 256M` の後で 512 MB の `mmap` が成功し、`getrlimit(RLIMIT_AS)` は古い値のまま。再現: `repro/rlimit-memory-not-applied.c`。
- **prctl は一部の option だけ**（`do_prctl()` 6719〜6870）。`PR_SET_PTRACER`、`PR_SET_VMA`（`PR_SET_VMA_ANON_NAME`）、`PR_GET_AUXV`、`PR_SCHED_CORE`、`PR_SET_MM`、THP の2つ、`PR_GET_SECCOMP`、`PR_GET_TSC` は EINVAL（`PR_SET_MM`、SECCOMP、THP、TSC、ENDIAN、FPEMU は「guest が qemu に必要な状態を変えないように」とソースのコメントが意図を書いている）。`PR_SET_PTRACER` は crash handler が呼ぶ。
- **io_uring**: `io_uring_setup` は ENOSYS（native は成功。`kernel.io_uring_disabled=0`）。
- **setsockopt/getsockopt の未実装の option**（`results/SOCKOPT.md` に全部）。`SOL_SOCKET`: `SO_MARK`、`SO_TIMESTAMPNS` と `SO_TIMESTAMPING`（`_OLD`、`_NEW` とも）、`SO_RXQ_OVFL`、`SO_PEEK_OFF`、`SO_BUSY_POLL`、`SO_MAX_PACING_RATE`、`SO_INCOMING_CPU`、`SO_ZEROCOPY`、`SO_TXTIME`、`SO_BINDTOIFINDEX`、`SO_DETACH_FILTER`、`SO_LOCK_FILTER`、`SO_PASSPIDFD`、`SO_RCVMARK`、`SO_BUF_LOCK`、`SO_RESERVE_MEM`、`SO_TXREHASH` などは set が ENOPROTOOPT（get は通るので、値が set されず 0 などで返る）。`SO_MEMINFO` は 36 バイトでなく 4 バイト、`SO_NETNS_COOKIE` は EINVAL。`IPPROTO_IP`: `IP_OPTIONS`、`IP_PASSSEC`、`IP_ORIGDSTADDR`、`IP_MINTTL`、`IP_CHECKSUM`、`IP_BIND_ADDRESS_NO_PORT`、`IP_RECVERR_RFC4884`、`IP_MULTICAST_ALL`、`IP_UNICAST_IF`、`IP_LOCAL_PORT_RANGE`、`IP_MSFILTER`。`IPPROTO_IPV6`: `IPV6_MULTICAST_IF`、`IPV6_JOIN_ANYCAST`、`IPV6_FLOWINFO`、`IPV6_DONTFRAG`、`IPV6_AUTOFLOWLABEL`、`IPV6_MINHOPCOUNT`、`IPV6_UNICAST_IF` など。`IP_RECVTTL`、`IP_MULTICAST_IF`、`IP_MTU` は set できるのに get が ENOPROTOOPT。`SOL_SCTP` と `SOL_UDPLITE` の option も ENOPROTOOPT。
- **ioctl**: `TFD_IOC_SET_TICKS` は ENOTTY（native は成功。`CONFIG_CHECKPOINT_RESTORE`）。
- `open(path, 3)`（access mode 3）は native が受け入れ `F_GETFL` が 3 を返すが、qemu は 0（`O_RDONLY`）に直す。`mmap(PROT_GROWSDOWN)` は native が成功、qemu は EINVAL（N24 の仲間）。qemu が作る `/proc/self/maps`、`cmdline`、`auxv`、`cpuinfo` などの fd の `fstat` の mode が 0777（native は 0444 や 0400）。`personality(PER_LINUX32)` は `uname -m` の戻りを変えない（native の aarch64 は `armv8l`）。
- **`/proc/self/smaps` は qemu が作る**（`open_self_smaps()`。commit `77ae5761f3c`）。`VmFlags` は guest のページの属性から `rd wr ex sh mr mw me ms` だけ（`me` は実行属性のときだけ）で、`MAP_NORESERVE` の `nr`、`MAP_LOCKED` の `lo`、`ac`、`gd`、`dc`、`dd` は出ない。`Rss`、`Pss`、`Locked` は 0。host の VMA には付いている（qemu のプロセスを host から読むと `me nr` と出る）。以前は原因を切り分けられなかったが、これで説明がつく（「第四周の確かめ残しを実行した結果」）。
- **guest の RT signal の 61〜64 は使えない**（`signal_table_init()` のコメントが「host の RT signal の `SIGRTMIN + 2` から順に割り当て、内部用に2つ取る。足りない番号の `sigaction` は黙って無視される」と書いている。`QEMU_RTSIG_MAP` で割り当てを変えられる）。aarch64 を含む全 guest で、`sigprocmask`、`kill`、ハンドラ、`signalfd` が 61〜64 で効かない。MIPS の guest は 65〜127 も同じ（host に番号が無い）。
- **`/proc/self/status` の `SigCgt`、`SigBlk`、`SigIgn` は host の番号で出る**（素通しのため）。MIPS では 47／60 の番号で、aarch64 など ほかの guest でも RT signal が2つずれて 30／60 の番号で guest の見立てと合わない。
- **既報**: `/proc/self/task` の `st_nlink` と `Threads:` に qemu の内部スレッドが入る件は [gitlab の issue 3654](<https://gitlab.com/qemu-project/qemu/-/work_items/3654>)（open）。

### 第四周で native と一致したもの

SysV IPC の構造体ごとの比較（`semctl`、`msgctl`、`shmctl` の `IPC_STAT`/`IPC_SET`/`IPC_INFO`/`SEM_INFO`/`SHM_INFO`、`msgrcv` の `MSG_EXCEPT`・`MSG_NOERROR`・`MSG_COPY`、`semtimedop`、`shmat` の `SHM_RDONLY`・`SHM_RND`・fork をまたぐ共有）は、N32、N36〜N39 を除いて 7 アーキで一致した。pty の行規律（echo、ONLCR、erase、VMIN と VTIME、^C と ^\ による SIGINT と SIGQUIT、`TIOCSWINSZ` の SIGWINCH、master を閉じたときの SIGHUP）、timerfd（flags、ABSTIME、read の値）、inotify（イベントの並び、名前の padding、`IN_MASK_CREATE`）、eventfd、pidfd（`pidfd_send_signal` の siginfo、`waitid(P_PIDFD)`、`pidfd_getfd`）、unix socket（abstract、`SO_PEERCRED`、`SCM_CREDENTIALS`、seqpacket の truncation）、UDP の ancillary data の受信（`SO_TIMESTAMP`、`IP_PKTINFO`、`IP_TTL`、`IP_TOS`、`IP_RECVERR` の error queue、IPv6 の `IPV6_PKTINFO` と `IPV6_HOPLIMIT` と `IPV6_TCLASS`）、`AF_ALG`、ping socket、SCTP の bind と listen、`flock` の構造体、`fcntl` の `F_GETLK`/`F_OFD_SETLK`、`open` の O_* のフラグの数値の対応、`/proc` のファイルの形（status のキー、auxv の項目、maps の `[stack]`）、`close_range` で全部閉じたあとの guest の動作。x86_64 の guest は、aarch64 の qemu と同じ答えの行を除くと、multi2 の全 scenario で `uname` の machine と `/proc/self/exe` の名前だけが違った。

## 原因ではないもの

- `timer_create` の timerid: qemu は自前の値（タグ付き）を返す。設計上の差。
- `setrlimit`/`prlimit64` で RLIMIT_CPU を 0 にすると qemu 側だけ SIGKILL: 制限が qemu 自身の host プロセスに掛かり、qemu のほうが遅いため。
- getdents64 や write(socket) の割れは、最初の版のハーネスが fd を共有していたせいで出た偽陽性だった。件ごとに開き直すようにして消えた（最初の割れを原因にしかけたので、先にハーネスを疑う）。

## 確かめていないこと

- **native が無いアーキ**（ppc64le、ppc64、s390x、riscv64、mips64el、mipsel、loongarch64、x86_64、i386）は、基準が「aarch64 の native で、同じ版の qemu-aarch64 が一致した行」なので、(a) そのアーキの本物のカーネルが aarch64 と違う振る舞いをする行は X だけの差として出る（読んで外した。外した理由は `results/XARCH-SUMMARY.md` と各 `XARCH-*.md`）、(b) aarch64 の qemu も同じ向きにずれる行は見えない（既知の別枠と、第一周から第二周の原因）、(c) 本物の s390x や ppc64le のカーネルに対して合っているかは確かめていない。s390x の `si_addr` と SIGTRAP の扱いは、本物のカーネルと比べていない。
- `multi.c` と `multi2.c` と repro は ppc64、ppc64le、mips、mipsel、mips64、mips64el、loongarch64 でも回した（第四周の続き）が、基準は aarch64 の native なので、ABI が違う差（sigsetsize、定数、struct の配置）は読んで外した。本物の ppc や MIPS の kernel の答えは見ていない（例: ppc 系の `TCGETS` に不正なポインタを渡したときの ENOTTY）。alpha、sparc、hppa（signal の番号と `si_code` が違う ABI）は build していないので、N40 と N44 に相当する問題が出るかは確かめていない。
- ioctl の総当たりの fd は14種（`/dev/null`、通常ファイル、ディレクトリ、pipe、unix socket、eventfd、epoll、pty の master と slave、TCP の socket（接続なし）、`/dev/urandom`、`/dev/zero`、閉じた fd、-1）。block デバイス、loop、tun、DRM、USB、KVM など実機のデバイスは相手にしていない。引数は NULL、scratch、1、PROT_NONE、整数 1・2・-1 の7通り。`TIOCSTI`、`TIOCSCTTY` など端末を触る request は pty の slave（このプログラム専用）にしか向けていない。
- コンテナの中で回した 115 個の fd は `/dev/null`、unix socketpair、ディレクトリ（第一周）。第二周の fd の種類（通常ファイル、pipe、epoll、eventfd）は danger sweep では回していない（`ROUND=2 ./run-danger.sh` で回せる）。コンテナは docker の既定の capability なので、`mount` や `reboot` は native も EPERM になり、qemu と比べて意味があるのは引数の検査が capability の検査より前にある範囲だけ。
- 除外のうちコンテナでも回さない 37 個（`EXCLUDED-DANGER.md`）と、`clone` / `clone3` / `execve` / `exit`（clone と clone3 は `multi.c` で別に回した）。
- order の束（4858 行）は第四周で全部読んだ（「第四周」の「方法ごとの結果」）。両方失敗する行は、失敗のあとの判断の違いが見えない。
- qemu は distro 10.2.1 と、`~/GitHub/qemu` の `fa36fde7ace`（upstream master `3a202dab30` に修正2本。2026-10-31。第三周まで）と、`~/GitHub/qemu-tip` の `74f7bf4c59e6`（upstream master の先頭、2026-11-02。第四周）のビルド。それより新しい commit は見ていない。
- 第四周の未確認のうち、**実行した**もの: i386 の一発呼び出し、ppc64／ppc64le／MIPS／loongarch64 のシナリオ、N34 の CAN と ALG、N35 の cmsg、MIPS の signal 番号、`MAP_NORESERVE` と `MAP_LOCKED` の `VmFlags`、除外した syscall の PATHS と BITS。**まだ**: (e) option の総当たりは値を int の 1 だけにしたので、構造体を取る option の中身は見ていない（`SO_RCVTIMEO` と `SO_ATTACH_FILTER` は個別に見た。**`SO_LINGER`、`IP_ADD_MEMBERSHIP`、`IP_DROP_MEMBERSHIP`、`IP_MULTICAST_IF`（`ip_mreqn`）、`IPV6_ADD_MEMBERSHIP`、`IPV6_PKTINFO` は第四周の続きで s390x と ppc で実行し、BE の変換が合っていることを確かめた**（`repro/be-sockopt-structs.c`、`results/BE-SOCKOPT-STRUCTS.md`、全部 PASS）。それ以外の構造体を取る option は見ていない）。(f) ネットワークは loopback と自分の link-local と vcan だけ。外の相手、tun、raw と packet socket（EPERM）は見ていない。(h) binfmt_misc を使わない guest の `execve` は host が実行するので対象にしていない。N41、N42 は自分への `kill(getpid(), ...)` だけ（ほかのプロセスからの `kill`、複数スレッドの guest は未確認）。
- 既報の検索は、第四周までは WebSearch の要約と、いくつかの patchew・googlesource のページの取得。N27〜N38 のうち本文まで読んだのは N33 の commit だけで、ほかは「検索で出なかった」まで。第四周の続きで、gitlab の issue の全文検索（API、コメントは認証が要って読めない）と patchew の検索（件名中心）を原因ごとに足した（`PRIORITY.md`）。メーリングリストの本文の全文検索は、lore がボット対策で、gnu.org の archive が保守中で、できていない。
- arm の native は互換実行で、32bit カーネルそのものではない（`mprotect_past_mapping` のような 32bit の `reserved_va` 由来の差は互換実行の native と比べているが、本物の 32bit カーネルも同じはず、という仮定）。
- 検索は WebSearch の要約と、いくつかの patchew・lore のページの取得だけ。要約を読んだだけのものは本文中でそう書いた。

## 最初の 10 個の syscall（`probe.c`、第一周の前）

10 個を引数ごとの境界値で総当たり（2225 件）。getrandom、sysinfo、ゼロ個 readv の陽性対照を検出でき、clock_getres（N1 の最初の発見）、getgroups の上限、readv の NULL base、全長の先検査、errno の検査順が出た。結果は `results/REPORT.md`。
