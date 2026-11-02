# 所見

最新の結果は `results/` に、再現は `repro/` にある。日付は 2026-11-02。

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

**N8 getsockopt(SO_RCVTIMEO / SO_SNDTIMEO) が長さ 0 を返し、値を書かない（master だけの退行）。** `getsockopt(s, SOL_SOCKET, SO_SNDTIMEO, &tv, &len)` が成功するのに `len = 0` で `tv` は元のまま（カーネルは値と長さ 16 を返す）。`syscall.c` 2667〜2670 行目の `/* special case: destination address is NULL, return 0 */ if (optval_addr) { len = 0; }` の条件が逆（`!optval_addr` が正しい）。入ったのは `08dc3e240fc`（Helge Deller、2026-04-28、"Allow getsockopt() with NULL optval address"）で、**v11.1.0 に入っている**。10.2.1（distro）にこの退行は無い（10.2.1 では `SO_RCVTIMEO_NEW` / `SO_SNDTIMEO_NEW` が別に未対応で、`07c7decaa54` / `edb4588309a`（2026-04-24）で master に入った）。全アーキで再現。再現: `repro/getsockopt-timeo.c`（distro は旧オプションが PASS、master は FAIL）。既報は検索で見つからなかった（元の commit が閉じた work item は [2390](<https://gitlab.com/qemu-project/qemu/-/work_items/2390>)）。

**N9 recvmmsg の timeout を読まない。** `case TARGET_NR_recvmmsg: return do_sendrecvmmsg(arg1, arg2, arg3, arg4, 0);`（`syscall.c` 11446〜11448 行目）は第5引数を捨てる。カーネルは timeout を読んで検査し（不正な `tv_nsec` は EINVAL、読めないポインタは EFAULT）、1つ受信するごとに期限切れかを見て止まる。qemu は検査せず、期限が切れていても全件受信する。`recvmmsg_time64` の case も無い（32bit guest）。再現: `repro/recvmmsg-timeout.c`（aarch64 の native は PASS。arm の native は互換実行で `tv_nsec` の検査だけ通らない）。**既報あり**: [Filip Bozuta の 2020-08 のパッチ「linux-user: Introducing support for 'recvmmsg_time64()'」の 1/2](<https://lists.gnu.org/archive/html/qemu-devel/2020-08/msg06457.html>)（timeout の検査を足す。レビューの返信はページに無かった）。今のツリーの `git log` にこの変更は無く、入っていない。

**N10 知らないフラグのビットを黙って捨てる。** `pipe2`（`syscall.c` 10436〜10438）、`epoll_create1`（13972）、`inotify_init1`（13677〜13679）、`timerfd_create`（14333〜14335）は `target_to_host_bitmask(flags, fcntl_flags_tbl)` で、`socket` / `socketpair` は `target_to_host_sock_type()`（3195〜3225、`do_socketpair` は戻り値も見ない: 3637）で、対応表に無いビットを落とす。カーネルは EINVAL。`eventfd2`、`dup3`、`accept4`（`flags & ~(...)` で弾く）は正しい。再現: `repro/flags-dropped.c`（全アーキで 6 件 FAIL）。既報は検索で見つからなかった（epoll_create1 の変換を足した [2020 の commit](<https://qemu.googlesource.com/qemu/+/386d38656889a40d29b514ee6f34997ca18f741e%5E%21>)は alpha の値の違いの修正）。

**N11 カーネルが futex の語を書く操作が、host と byte order の違う guest で壊れる（s390x、ppc、ppc64）。** `do_futex()`（`syscall.c` 8227〜）は `FUTEX_WAIT*` と `CMP_REQUEUE` の val3 だけ `tswap32()` し、`FUTEX_WAKE_OP`（8268〜）は op を host のカーネルにそのまま渡す。カーネルは host の byte order で `*uaddr2` に書くので、BE の guest から見ると 0x01000000 になる（`FUTEX_OP_SET 1` が `w2=0x1000000`）。`FUTEX_LOCK_PI` / `TRYLOCK_PI` / `UNLOCK_PI`（8250〜）は所有者の tid、`FUTEX_WAITERS`、`FUTEX_OWNER_DIED` を host の byte order で語に書くので、guest が語を読んで tid と比べると合わない（PI mutex の `pthread_mutexattr_setprotocol(PRIO_INHERIT)` が壊れる）。LE の guest は無事（aarch64、arm、x86_64、i386、riscv64、ppc64le は PASS）。再現: `repro/futex-endian.c`（s390x と ppc）、`repro/futex-endian-nolibc.c`（ppc64。clang の freestanding）。既報は検索で見つからなかった（[2007 年の議論](<https://lists.gnu.org/archive/html/qemu-devel/2007-06/msg00264.html>)は「BSWAP_NEEDED のときは WAKE_OP を未対応にしておけば glibc が WAKE にフォールバックする」という内容で、今の実装は未対応にしていない。検索結果の要約を読んだだけ）。

**N12 signalfd の `ssi_int` が 64bit BE guest で 0 になる（s390x。ppc64 は同じ構造から推測）。** `sigqueue(self, SIGUSR2, {sival_int = 99})` を signalfd で読むと `ssi_int` が 0（`ssi_ptr` は合う）。BE の guest は 8 バイトの `sigval` の**先頭の4バイト**に int を置く。qemu は `sigval` を 64bit の整数として host に渡す（`tswapal`）ので、LE の host の `si_int`（先頭4バイト）は 0 になり、`fd-trans.c` 1814 行目の `tinfo->ssi_int = tswap32(info->ssi_int)` がそれを写す。`SA_SIGINFO` のハンドラには union ごと渡るので正しい。再現: `repro/signalfd-int.c`（s390x で FAIL。ppc は 32bit で int とポインタが重なるので PASS）。既報は検索で見つからなかった。

**N13 ppc の SIGSEGV の `si_code` がいつも MAPERR。** PROT_NONE の読み、読み取り専用ページへの書き込みでカーネルは `SEGV_ACCERR`（2）。`linux-user/ppc/cpu_loop.c` 96〜99 行目の `POWERPC_EXCP_DSI` / `ISI` は `TARGET_SEGV_MAPERR` 固定で、直前に `/* FIXME: handle maperr in ppc_cpu_record_sigsegv. */` とある（既知の積み残しがコードに書いてある）。実行で確かめたのは ppc（32bit）だけで、ppc64 と ppc64le は同じファイルの同じ行を通る（確かめていない）。再現: `repro/segv-code.c`（ppc で 2 件 FAIL。s390x、arm、x86_64 などは PASS）。FIXME の経緯は [target/ppc: Implement ppc_cpu_record_sigsegv](<https://git.cs.tu-dortmund.de/SYS-OSS/FRET-qemu/commit/1db8af5c87ef5c89ecdb9e2d2620cd38cfbca940>)（検索結果で見ただけで、本文は読んでいない）。

**N14 arm の SIGILL の `si_code` が ILL_ILLOPN。** 未定義命令でカーネルは `ILL_ILLOPC`（1）。`linux-user/arm/cpu_loop.c` 309 行目（`EXCP_UDEF`）が `TARGET_ILL_ILLOPN`。aarch64 は ILLOPC で合う。x86 のカーネルは ud2 で本当に ILLOPN を返すので x86 は原因ではない。再現: `repro/ill-code.c`（arm だけ FAIL）。既報は検索で見つからなかった。

**N15 POSIX timer の siginfo の `si_timerid` が `timer_create` の返した id と合わない。** `timer_create()` は `TIMER_MAGIC | slot`（0x0caf0000 | n。`syscall.c` 14188 行目）を返し、タイマーの信号の `si_timerid` は host のカーネルの id（0 など）のまま（`signal.c` 441〜445 行目が `_timer1/_timer2` をそのまま写す）。`si_value` は通る。再現: `repro/timer-siginfo-id.c`（全アーキで 1 件 FAIL）。既報は検索で見つからなかった。

**N16 カーネルが EINVAL にするサイズを別の errno にする。** `getdents64(fd, buf, 0)` はカーネル EINVAL、qemu ENOMEM（`g_try_malloc(0)` が NULL。`syscall.c` 9330〜9332。古い `getdents` も 9243）。`setsockopt(SO_ATTACH_FILTER, {len 0, filter 有効})` は EINVAL に対して ENOMEM（`g_try_new(struct sock_filter, 0)`。2450 行目）。`readlinkat(.., bufsiz = -1)` はカーネルの `bufsiz` が int なので EINVAL、qemu は EFAULT（`lock_user(.., arg4)` に 2^64-1 を渡す。11133 行目）。再現: `repro/zero-size-and-int-len.c`。既報は検索で見つからなかった。

**N17 SO_ATTACH_FILTER が `sock_fprog.len` を信じて guest の配列の外を読み、qemu が落ちる。** `syscall.c` 2429〜2468 行目: `lock_user_struct(VERIFY_READ, tfilter, ...)`（2443）は `struct sock_filter` **1個**だけを locked にするのに、`for (i = 0; i < fprog.len; i++) filter[i] = tfilter[i]` が `len`（最大 65535）個読む。配列が未割り当てのページで終わっていると host の SIGSEGV（"QEMU internal SIGSEGV"）。カーネルは EFAULT（`len > 4096` は EINVAL）。distro 10.2.1 と master の両方で、x86_64 / riscv64 の `multi.c` 実行中にも distro が落ちた。再現: `repro/sockopt-filter-len.c`。**N3（alloca）と同じ型**（guest が決めるサイズに上限が無い）で別の場所。[2013 年に Laurent Vivier が dhclient のために入れた](<https://qemu.googlesource.com/qemu/+/f57d419241e7c7cce5d11172081a5860e86aa8bc%5E%21>)コードで、検索ではこの境界の指摘は見つからなかった。

**N18 msgsnd が `msgsz` を信じて guest のバッファの外を memcpy する。** `do_msgsnd()`（`syscall.c` 4358〜）は `lock_user_struct(VERIFY_READ, target_mb, msgp, 0)` で `struct target_msgbuf`（`mtype` と `mtext[1]`）だけ locked にしたのに、`g_try_malloc(msgsz + sizeof(long))` したあと `memcpy(host_mb->mtext, target_mb->mtext, msgsz)`。`msgsz = 100 MB` でカーネルは EINVAL（`msgmax` 8192 超え）、qemu は guest のバッファの後ろを読み、未割り当てのところで host SIGSEGV。danger sweep の `msgsnd(0, OK, 0x7fffffff, ..)` 16 行も SIG11（native は EINVAL）。guest の隣のメモリを読むので、落ちない配置ではメッセージに隣のデータが入る。再現: `repro/msgsnd-size.c`（落ちるかどうかは guest のメモリの並び次第で、同じ aarch64 の guest でも実行ごとに distro と master の結果が入れ替わった。32bit の arm、i386、ppc と x86_64、s390x、riscv64 は両方の版で FAIL）。既報は検索で見つからなかった。

**N19 SIOCGIFCONF で `ifc_buf` が不正だと qemu が NULL を書いて落ちる。** `do_ioctl_ifconf()`（`syscall.c` 4821〜）は host の ioctl が成功したあと `argptr = lock_user(VERIFY_WRITE, target_ifc_buf, target_ifc_len, 0)` を NULL 検査せず `thunk_convert(argptr + i * size, ...)`。`ifc_buf = 1` でカーネルは EFAULT、qemu は host SIGSEGV（addr=(nil)）。全アーキで再現。再現: `repro/ioctl-ifconf-badbuf.c`。近い既報: NULL の `ifc_buf` で落ちる件は [2018-10 の Kan Li のパッチ](<https://lists.gnu.org/archive/html/qemu-devel/2018-10/msg05401.html>)で直っている（`ifc_buf` が NULL のときだけ `lock_user` を飛ばす）。**NULL でなく不正なポインタ**は検索で見つからなかった。

**N20 mprotect の長さが桁あふれすると guest 全体が PROT_NONE になる。** `mprotect(0, (size_t)-1, PROT_NONE)`: カーネルは `PAGE_ALIGN(len)` が 0 になって ENOMEM。qemu の `target_mprotect()`（`linux-user/mmap.c`）は `len = TARGET_PAGE_ALIGN(len)` のあと `last = start + len - 1`（長さが 0 に折り返すので start − 1）で範囲を作る。折り返した範囲が host の mprotect に渡るところまでは追っていない（読んだのは前半だけ）が、結果として x86_64 の guest は自分のメモリが PROT_NONE になって SIGSEGV で死に、aarch64 の guest（danger sweep の `mprotect(0, -1, ..)` 2 行）でも SIG11。arm は ENOMEM を返した（32bit では `len` が折り返さない）。再現: `repro/mprotect-overflow.c`（aarch64、x86_64、s390x、riscv64 の guest で FAIL。32bit の arm、i386、ppc は ENOMEM で PASS）。既報は検索で見つからなかった。

**N21 32bit guest の mremap(new_size = 0) で qemu が assert で abort し、大きな new_size で止まらなくなる。** `mremap(0, 8, 0, MREMAP_MAYMOVE, 0)`: カーネル EINVAL。qemu-arm と qemu-i386 は `accel/tcg/user-exec.c: page_find_range_empty: Assertion 'len != 0' failed.` で abort（master でも）。`target_mremap()`（`mmap.c` 1110〜）が `mmap_find_vma(0, new_size, ..)`（1141、1197 行目）に 0 を渡し、`mmap.c` 430 行目の `page_find_range_empty()` に届く。`mremap(0, 8, 0xffffffff, 0, 0)` は qemu-arm と qemu-i386 が止まらなくなる（danger sweep の `mremap` hang 3 行。カーネルは EINVAL）。64bit guest（x86_64 で確認）は assert も hang もせず、EINVAL でない別の errno を返す。再現: `repro/mremap-assert.c`。近い既報: `old_size == 0` の mremap は [gitlab issue 3105](<https://gitlab.com/qemu-project/qemu/-/issues/3105>)で、master では `5e5b278d2b1`（"fix mremap with old_size=0 for shared mappings"）が直している。**`new_size == 0` の assert は検索で見つからなかった**（2021 年の ["Avoid asserts for out of range mremap calls"](<https://git.cs.tu-dortmund.de/SYS-OSS/FRET-qemu/commit/ccc5ccc17f8cfbfd87d9aede5d12a2d47c56e712>)は範囲外のアドレスの assert）。既報は検索で見つからなかった。

**N22 32bit guest（`reserved_va`）で、穴のある範囲への操作が ENOMEM にならない。** arm、i386、ppc で `mprotect` / `msync` / `mlock` が、途中に未割り当ての穴がある範囲に成功する（カーネルは ENOMEM）。`munmap(0x1000, ..)` は EPERM（カーネル 0）、`mremap(0x1000, ..)` は EPERM（カーネル EFAULT）。64bit guest は穴が host の本物の穴なので合う。`target_mprotect()` が guest のページの状態を見ず、`msync` / `mlock` は host に素通し（`syscall.c` の `case TARGET_NR_msync`）、`target_munmap()` が最後に host の `munmap()` を guest のアドレスで呼ぶ（host の `mmap_min_addr` に引っかかる）。穴への mprotect は予約領域の保護を変えてしまう副作用もある。`madvise` は master で `7f246410303`（2026）が ENOMEM を返すようにした。再現: `repro/reserved-va-holes.c`（arm の native は PASS、arm / i386 / ppc は 5 件とも FAIL）。既報は検索で見つからなかった。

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

## 原因ではないもの

- `timer_create` の timerid: qemu は自前の値（タグ付き）を返す。設計上の差。
- `setrlimit`/`prlimit64` で RLIMIT_CPU を 0 にすると qemu 側だけ SIGKILL: 制限が qemu 自身の host プロセスに掛かり、qemu のほうが遅いため。
- getdents64 や write(socket) の割れは、最初の版のハーネスが fd を共有していたせいで出た偽陽性だった。件ごとに開き直すようにして消えた（最初の割れを原因にしかけたので、先にハーネスを疑う）。

## 確かめていないこと

- **native が無いアーキ**（ppc64le、ppc64、s390x、riscv64、mips64el、mipsel、loongarch64、x86_64、i386）は、基準が「aarch64 の native で、同じ版の qemu-aarch64 が一致した行」なので、(a) そのアーキの本物のカーネルが aarch64 と違う振る舞いをする行は X だけの差として出る（読んで外した。外した理由は `results/XARCH-SUMMARY.md` と各 `XARCH-*.md`）、(b) aarch64 の qemu も同じ向きにずれる行は見えない（既知の別枠と、第一周から第二周の原因）、(c) 本物の s390x や ppc64le のカーネルに対して合っているかは確かめていない。s390x の `si_addr` と SIGTRAP の扱いは、本物のカーネルと比べていない。
- `multi.c` は C ライブラリのある7アーキ（aarch64、arm、x86_64、i386、s390x、riscv64、ppc）だけ。ppc64le、ppc64、mips、loongarch64 には glibc のクロスコンパイラが無く、一発の呼び出し（`sweep.c`）と ioctl の総当たりだけ回した。ppc64 の futex は freestanding の小さいプログラムで確かめた。`multi.c` の BE の結果は s390x と ppc（32bit）だけで、BE の 64bit の ppc64 / mips64 の signalfd と SIGSEGV は確かめていない。
- ioctl の総当たりの fd は14種（`/dev/null`、通常ファイル、ディレクトリ、pipe、unix socket、eventfd、epoll、pty の master と slave、TCP の socket（接続なし）、`/dev/urandom`、`/dev/zero`、閉じた fd、-1）。block デバイス、loop、tun、DRM、USB、KVM など実機のデバイスは相手にしていない。引数は NULL、scratch、1、PROT_NONE、整数 1・2・-1 の7通り。`TIOCSTI`、`TIOCSCTTY` など端末を触る request は pty の slave（このプログラム専用）にしか向けていない。
- コンテナの中で回した 115 個の fd は `/dev/null`、unix socketpair、ディレクトリ（第一周）。第二周の fd の種類（通常ファイル、pipe、epoll、eventfd）は danger sweep では回していない（`ROUND=2 ./run-danger.sh` で回せる）。コンテナは docker の既定の capability なので、`mount` や `reboot` は native も EPERM になり、qemu と比べて意味があるのは引数の検査が capability の検査より前にある範囲だけ。
- 除外のうちコンテナでも回さない 37 個（`EXCLUDED-DANGER.md`）と、`clone` / `clone3` / `execve` / `exit`（clone と clone3 は `multi.c` で別に回した）。
- order の束は1つのまま。errno のペアの一覧は見たが、その中に別の原因が混じっている可能性はある。
- qemu は distro 10.2.1 と、`~/GitHub/qemu` の `fa36fde7ace`（upstream master `3a202dab30` に修正2本。2026-10-31）のビルドだけ。master の先頭（2026-11-01 以降）は走らせていない。
- arm の native は互換実行で、32bit カーネルそのものではない（`mprotect_past_mapping` のような 32bit の `reserved_va` 由来の差は互換実行の native と比べているが、本物の 32bit カーネルも同じはず、という仮定）。
- 検索は WebSearch の要約と、いくつかの patchew・lore のページの取得だけ。要約を読んだだけのものは本文中でそう書いた。

## 最初の 10 個の syscall（`probe.c`、第一周の前）

10 個を引数ごとの境界値で総当たり（2225 件）。getrandom、sysinfo、ゼロ個 readv の陽性対照を検出でき、clock_getres（N1 の最初の発見）、getgroups の上限、readv の NULL base、全長の先検査、errno の検査順が出た。結果は `results/REPORT.md`。
