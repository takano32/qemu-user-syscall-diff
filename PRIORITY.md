# upstream QEMU に報告する優先度（案）

2026-11-03 の案。**何も送っていない**（issue もメールもパッチも出していない）。送るかどうか、どこまで送るかは takano32 が決める。

対象は `FINDINGS.md` の原因 N1〜N44（44 個）。alpha、hppa、sparc を回して足した N45、N46 は表に入れず、末尾の「alpha、hppa、sparc の追加」に書いた。各原因の根拠（再現プログラム、ソースの行、既報の検索）は `FINDINGS.md` と `results/` にある。この文書は並べ方と、送り先・まとめ方の案だけを書く。

## 決めてほしいこと

1. **どこまで送るか。** 下の「報告の単位」のうち、1〜5 だけで十分に価値があると思う（退行2件、MIPS、情報の漏れ、落ちるもの）。6 以降は、手間に対して効果が小さいか、議論が要る。
2. **AI が書いたものを送ってよいか。** QEMU の方針は upstream master の `docs/devel/llm-usage.rst`（入れたコミットは `d16faf691ce4`、2026-12-04）。小さな修正（目安は10行未満）とテストは、`Signed-off-by` の前に `AI-used-for:` を置いて開示すれば送れる（「small LLM-assisted bugfixes (as a rule of thumb, below 10 lines of code)」「are allowed with disclosure.」）。機能のコードの大部分を LLM が書くものは不可。commit message、カバーレター、レビューへの返事、issue の本文とコメントは人が書く（「The following items MUST be written by humans:」）。LLM で見つけた不具合の issue は、人が見て人が立てれば、道具の出力をそのまま貼ってよい。送る人が変更と設計の理由を説明できることが前提。この調査の再現プログラムと修正の見積もりは AI（私）が書いたもので、パッチに使うなら `AI-used-for: code` や `tests` で開示し、文面は takano32 が書く。nilkani06 側の線は `~/nilkani06/skills/qemu/ai-policy.md`。
3. **security process に回すか。** 回さなくてよいと読んだ（根拠は下の「security process について」）。迷うなら、情報が漏れる件（報告の単位 4）だけ、GitLab の issue を confidential で立てる手がある（コストは無い）。

## 並べ方

各原因を 4 つの軸で見た。

- **重さ**: A＝qemu 自身が落ちる（host の SIGSEGV、assert、止まらなくなる）、B＝qemu 内部の情報が guest に漏れる、C＝guest の外のメモリへの読み書き、D＝guest の実害（正しいプログラムが壊れる、データが壊れる、権限が壊れる）、E＝見た目だけ（errno や値が違うだけで、普通のプログラムは困らない）。
- **再現の確実さ**: master の先頭 `74f7bf4c59e6`（2026-11-03 に `git fetch` して、`origin/master` が同じ commit のままなのを確かめた）で、自分で走らせて再現したか。
- **既報**: gitlab の issue（API の全文検索）、patchew の検索、qemu-devel の archive（WebSearch 経由）を引いた。**「自分の検索では出なかった」までしか言えない**。patchew の検索が本文まで見ているかは確かめていない。gitlab の issue のコメントは認証が要るので読めていない。
- **修正の小ささ**: 私がソースを読んで見積もった。**パッチは書いておらず、試してもいない**（上の方針のため）。極小＝1〜数行、小＝30 行まで、中＝100 行まで、大＝設計の議論が要る。

並べる順は、退行かどうか、重さ、修正の小ささの順に見た。

## 報告の単位と送り先の案（上位から）

「単位」は、1 つの issue（またはパッチ）にまとめる原因の組。送り先は 2 つ。**GitLab の issue**（バグ報告。QEMU は[ここ](<https://www.qemu.org/contribute/security-process/>)にある通り、バグの報告は GitLab の issue で受ける）と、**qemu-devel へのパッチ**（`Fixes:` に commit を書き、退行なら `Cc: qemu-stable@nongnu.org`）。

### 1. getsockopt の受信・送信タイムアウトが長さ 0 を返す（N8）— 退行

- 重さ D、全アーキの guest。`getsockopt(SOL_SOCKET, SO_RCVTIMEO または SO_SNDTIMEO)` が成功するのに `optlen = 0` で値を書かない。
- 再現: head と fa36fde7ace で全アーキ FAIL。distro の 10.2.1 は旧 option が PASS（＝退行）。入ったのは `08dc3e240fc`（Helge Deller、2026-04-28、"Allow getsockopt() with NULL optval address"）で、**v11.1.0、v11.1.1、v11.1.2 に入っている**（`git tag --contains` で確かめた）。
- 既報: 出なかった（関連の gitlab #2390 は元の commit が閉じた件、#885 は `_NEW` の件で別）。
- 修正: **極小**。`syscall.c` 2668 行目 `if (optval_addr)` の条件が逆（`!optval_addr`）。
- 送り先案: GitLab の issue 1 件と 1 行のパッチ（`Fixes: 08dc3e240fc`、Helge Deller を Cc、`qemu-stable`）。
- 骨子: 再現プログラム（`repro/getsockopt-timeo.c`）、distro では通り v11.1.0 から通らない、原因の 1 行。

### 2. SysV IPC の構造体変換（N39 退行、N37、N38、N36）

- 重さ D。**N39**: arm と MIPS（o32）で `msgctl(IPC_STAT)` の欄が 1 語ずれ、`msg_qnum` に `msg_cbytes`、時刻が壊れる（`9e3df3019d2`、Helge Deller、2026-07-28、v11.1.0〜v11.1.2 に入っている。distro の 10.2.1 は arm と mipsel で通る＝退行）。**N37**: s390x で `ipc_perm.mode` が 0 になり、`IPC_SET` のあと所有者でも EACCES（権限の締め出し）。**N38**: ppc（32bit）の `semid_ds` の時刻が書かれない。**N36**: `SEM_STAT_ANY`、`MSG_STAT_ANY`、`SHM_STAT_ANY` が EINVAL。
- 再現: head で arm、mips、mipsel（N39）、s390x（N37）、ppc（N38）、全アーキ（N36）を確認。
- 既報: 問題そのものは出なかった。原因側の commit は `9e3df3019d2` と、同じ構造体の `518a4aa01b8`（msg_lspid、no92、2026-07-24）。
- 修正: N39 **小**（時刻を 32bit の語の対で持つか、アラインメントを 4 にする）、N37 **極小**、N38 **小**（ppc 用の定義を足す）、N36 **極小**（case を足す）。
- 送り先案: GitLab の issue 1 件（題は「SysV IPC structure conversions: arm/mips msqid_ds regression, s390x ipc_perm.mode, ppc semid_ds」のような形）と、アーキごとの小パッチ。N39 は `9e3df3019d2` を書いた Helge Deller 宛てに先に伝えるのが早い。
- 骨子: `repro/sysv-ipc-struct-be.c` 1 本で 4 件ぶん。

### 3. MIPS のシグナル ABI（N40、N44）

- 重さ D。**N40**: MIPS の kernel は `SI_TIMER` を -3、`SI_MESGQ` を -4、`SI_ASYNCIO` を -2 と定義し直すが、qemu は host の値（SI_TIMER = -2）をそのまま渡すので、guest には SI_ASYNCIO に見える。**glibc の `SIGEV_THREAD` タイマーが一度もコールバックを呼ばない**（glibc の helper thread が `si_code == SI_TIMER` を見る。[`timer_routines.c`](<https://raw.githubusercontent.com/bminor/glibc/master/sysdeps/unix/sysv/linux/timer_routines.c>) の71行目）。**N44**: `target_to_host_siginfo()` が `si_signo` の番号を変換しないので、番号が host と違う guest で `pidfd_send_signal` に siginfo を付けると EINVAL。
- 再現: mips、mips64（head）、mipsel、mips64el（fa36fde7ace）、distro で FAIL。aarch64、ppc64、ppc64le、loongarch64 は PASS。
- 既報: 出なかった（検索で出たのは 2014 年の `timer_create` の sigevent 変換の修正だけ）。
- 修正: N40 **小〜中**（MIPS 用の `si_code` の表を `signal.c` の両方向に）、N44 **極小**。
- 送り先案: GitLab の issue 1 件（`repro/mips-si-code.c`）とパッチ。**実際に困る人がいる**（タイマー）ので、上位に置いた。

### 4. msgrcv の失敗で qemu のヒープが guest に書かれる（N32）— 情報の漏れ

- 重さ B。`do_msgrcv()` が `g_try_malloc()`（ゼロ初期化なし）した領域の先頭を、host の `msgrcv` の戻り値に関係なく guest の `mtype` に書く。ENOMSG、EAGAIN、E2BIG のとき、guest の message バッファの先頭の語に qemu のポインタの断片が入る。kernel は失敗のとき触らない。
- 再現: head と distro、全アーキ（native は 4 回中 0 回、qemu は 3 回）。
- 既報: 出なかった。
- 修正: **極小**（成功のときだけ書く、または `g_try_malloc0`）。
- 送り先案: **別の issue にする**（漏れる件は、ほかの修正と一緒に待たされないよう分ける）。security process は不要と読んだが、判断は takano32（下の節）。

### 5. guest が決めた値で qemu が落ちる（N42、N19、N21、N18、N17、N20、N3 と N31）

- 重さ A（N17、N18 は C も：guest のバッファを越えて読む）。
  - **N42（新）**: guest が SIGILL か SIGFPE を block して `kill(getpid(), ...)` すると、`call_rcu` スレッドが受け取って `host_signal_handler()` が NULL の `thread_cpu` を読み、host の SIGSEGV で落ちる（単独で 10 回中 9〜10 回）。
  - N19: `SIOCGIFCONF` の `ifc_buf` が不正だと NULL への書き込みで落ちる。
  - N21: 32bit guest の `mremap(new_size = 0)` で assert、`new_size = 0xffffffff` で止まらなくなる。
  - N18: `msgsnd` の `msgsz` を信じて guest のバッファの外を読み、落ちる。
  - N17: `SO_ATTACH_FILTER` の `len` を信じて配列の外を読み、落ちる。
  - N20: `mprotect(0, -1, PROT_NONE)` で guest 全体が PROT_NONE になる。
  - N3 と N31: `bind`、`connect`、`sendto`、`sendmsg`、`recvmsg`、`recvfrom`、`sched_getaffinity`、`sched_setaffinity` の `alloca(guest が決めた長さ)`。
- 再現: head で全部確認（N3 の connect と sendto はコンテナの中で、ほかは直接）。
- 既報: N3 は [2017 年の議論](<https://lists.nongnu.org/archive/html/qemu-devel/2017-03/msg00767.html>)で Maydell さんが「セキュリティ穴ではなく、見つけたら直す」と書いている（要約を読んだだけ）。[2021 年に Philippe Mathieu-Daudé が alloca を g_try_malloc に替える series](<https://patchew.org/QEMU/20210507144315.1994337-1-philmd@redhat.com/20210507144315.1994337-8-philmd@redhat.com>)を出していて（題だけ読んだ）、今の head には alloca が残っている。N19 の NULL 版は [2018 年の Kan Li のパッチ](<https://lists.gnu.org/archive/html/qemu-devel/2018-10/msg05401.html>)で直っている（不正なポインタは別）。ほかは出なかった。
- 修正: N19 **極小**、N21 **極小**、N20 **小**、N18 **小**、N17 **小**、N42 **小**（`thread_cpu` が NULL のときは何もせず戻るか、helper スレッドでも block する）、N3 と N31 **中**（箇所が 10 前後）。
- 送り先案: **GitLab の issue 1 件**（「linux-user: syscalls that trust guest-supplied sizes crash qemu」）に再現プログラムを 1 つずつ並べ、パッチは箇所ごとに小さく送る。N42 は原因が別（シグナルを受けるスレッド）なので別の issue にする案もある。

### 6. BE の guest で byte order の変換が抜けている（N33、N35、N34、N12、N11）

- 重さ D（BE のみ：s390x、ppc、ppc64、mips、mips64）。
  - N33: `getsockname`、`getpeername`、`accept`、`recvfrom`、`recvmsg` の `sin6_scope_id` が 0x20000 になる。**2023 年の修正は target→host の向きだけで、host→target の `tswap16` が残っている**（2017 年の `ee1ac3a1822` の行）。
  - N35: `sendmsg` の ancillary data（`IP_TOS`、`IP_TTL`、`IP_PKTINFO`、`IPV6_*`、`UDP_SEGMENT`）を変換せず、EINVAL か ENODEV、`IPV6_HOPLIMIT` は無言で値が変わる、`UDP_SEGMENT` は分かれない。
  - N34: vsock、CAN、ALG の sockaddr の数値の欄。
  - N12: `signalfd` の `ssi_int` が 0（BE 64bit）。
  - N11: futex の語を kernel が host の順で書く（`FUTEX_WAKE_OP`、PI mutex）。
- 再現: head で、s390x、ppc、ppc64、mips、mips64 を実行して確認（CAN は vcan0 のあるコンテナの中で）。
- 既報: N33 は 2023 年の commit が半分直した型。N35 は 2017 年の Deller のパッチ（`IP_TOS`、`IPV6_TCLASS`）が今のツリーに無い（merge されなかったか後で消えたかは調べていない）。ほかは出なかった。
- 修正: N33 **極小**（`tswap16` → `tswap32`）、N35 **中**、N34 **中**（family ごとの変換）、N12 **小**、N11 **大**（kernel が host の順で書くので、変換では直らない。議論が要る）。
- 送り先案: **N33 は 1 行のパッチを別に**（一番送りやすい）。残りは GitLab の issue 1 件（表で並べる）。N11 は直し方の議論が要るので issue で相談。

### 7. fd のリークと ancillary data の受信（N27、N28）

- 重さ D（qemu 側の fd のリーク）。**N27**: `pipe2`／`socketpair` が host の fd を作ったあと guest への書き出しに失敗すると、2 本が閉じられない（`EFAULT` で返るが漏れる）。**N28**: 小さい control バッファで `SCM_RIGHTS` を受けると、`MSG_CTRUNC` が guest に届かず、届いた fd が qemu に残る。
- 再現: head で全アーキ（`repro/fd-leak-on-failure.c`）。
- 既報: 出なかった。
- 修正: **小**。
- 送り先案: GitLab の issue 1 件とパッチ。

### 8. TCP と UDP の option（N29、N30）

- 重さ D。`IPPROTO_TCP`／`IPPROTO_UDP` の option を全部 int 1 個として扱うので、`TCP_INFO`（kernel 7.0 で 280 バイト）は 4 バイト、`TCP_CONGESTION` は "cubi" の長さ 4、`TCP_FASTOPEN_KEY` は EINVAL。`ss -i` や gRPC のような道具が当たる。N30 は int の option を 2 か 3 バイトで読むと 1 バイトしか書かない。
- 再現: head で全アーキ。
- 既報: 出なかった。
- 修正: N29 **中**（`TCP_INFO` の構造体と、文字列の option を個別に）、N30 **極小**。
- 送り先案: GitLab の issue 1 件。

### 9. すでに半分の修正かパッチがあるもの（N2、N9、N23）

- 重さ E〜D。N2: `statx` の NULL path は `82ae60c8b5c` で直ったが、同じ題の `newfstatat`／`fstatat64` の case が漏れている（極小）。N9: `recvmmsg` の timeout を読まない。[Filip Bozuta の 2020-08 のパッチ](<https://lists.gnu.org/archive/html/qemu-devel/2020-08/msg06457.html>)があるが今のツリーに入っていない（中）。N23: `/proc/self/stat` が 44 欄。[steviea の 2025-09 のパッチ](<https://patchew.org/QEMU/20250918184935.2704752-1-steviea@google.com>)があるが入っていない（小）。
- 送り先案: **新しい issue を立てるより、既存のスレッドに「head でも再現した」と返す**（N2 は commit `82ae60c8b5c` を書いた人宛て）。これは量が少ない割に、メンテナの手間を増やさない。

### 10. その他のシグナル（N43、N41）

- N43（重さ E）: `sigqueue()` や timer が送る SIGCHLD と SIGIO の `si_value` が壊れる（`signal.c` が union のメンバーをシグナル番号で推測する）。小。N41（重さ D、大）: block 中の SIGSEGV／SIGBUS を `kill()` すると、`sigpending`、`sigtimedwait`、`signalfd` から見えない（host で block できない設計の帰結）。直し方が自明でないので、報告だけ。
- 送り先案: N43 は GitLab の issue 1 件（低優先）。N41 は設計の相談として、N42 の issue に一言添える。

### 11. errno と検証の違い（見た目だけの束）

N1、N4、N5、N6、N7、N10、N14、N15、N16、N24、N25（重さ E。kernel が EINVAL／EFAULT にするものを qemu が成功させる、または別の errno にする）。**1 つの issue にまとめて低優先で出す**か、出さない。1 件ずつは小さく、まとめて 1 本の「linux-user と kernel の引数検査の違い」にするのが現実的。

### 12. 設計上の制限、または既知で扱いに迷うもの

N13（ppc の `si_code` が常に MAPERR）はソースに FIXME が書いてある既知の積み残し。N22（32bit guest の穴のある範囲）、N26（`TCGETA` が `struct termio` を int として扱う）は直すには手が要る（中）。いずれも報告の優先度は低く、N26 は `ioctls.h` に構造体を配線すれば足りるので、時間があれば小さな issue にする程度。

## 全 44 の一覧（順位順）

「単位」は上の節の番号。重さは A〜E、再現は head `74f7bf4c59e6`（多くは `results/REPRO.md` の master）。★＝退行（distro 10.2.1 で通り head で通らない）。

| 順位 | 原因 | 要点 | 重さ | head で再現 | 既報 | 修正 | 単位 |
|---|---|---|---|---|---|---|---|
| 1 | N8 ★ | getsockopt の SO_RCVTIMEO／SO_SNDTIMEO が長さ 0 を返す | D | 全アーキ | 出ず | 極小 | 1 |
| 2 | N39 ★ | arm と MIPS の msqid_ds が 1 語ずれる | D | arm、mips、mipsel | 出ず（原因側の commit は有） | 小 | 2 |
| 3 | N37 | s390x の ipc_perm.mode が 0 になり締め出し | D | s390x | 出ず | 極小 | 2 |
| 4 | N40 | MIPS の SI_TIMER が SI_ASYNCIO に見える（SIGEV_THREAD が動かない） | D | mips 系 4 つ | 出ず | 小〜中 | 3 |
| 5 | N44 | MIPS で pidfd_send_signal に siginfo を付けると EINVAL | D | mips 系 4 つ | 出ず | 極小 | 3 |
| 6 | N32 | msgrcv の失敗で qemu のヒープが guest の mtype に入る | B | 全アーキ | 出ず | 極小 | 4 |
| 7 | N42 | ILL／FPE を block して自分に kill すると call_rcu スレッドで落ちる | A | 全アーキ | 出ず | 小 | 5 |
| 8 | N19 | SIOCGIFCONF の不正な ifc_buf で NULL に書いて落ちる | A | 全アーキ | NULL 版は 2018 年に修正 | 極小 | 5 |
| 9 | N21 | 32bit の mremap(new_size = 0) で assert、大きな値で止まらない | A | arm、i386、ppc、mips | 出ず（old_size = 0 は #3105） | 極小 | 5 |
| 10 | N18 | msgsnd の msgsz を信じて guest の外を読む | A／C | 全アーキ（配置次第） | 出ず | 小 | 5 |
| 11 | N17 | SO_ATTACH_FILTER の len を信じて配列の外を読む | A／C | 全アーキ | 出ず | 小 | 5 |
| 12 | N20 | mprotect(0, -1, PROT_NONE) で guest 全体が PROT_NONE | D | 64bit の guest | 出ず | 小 | 5 |
| 13 | N3、N31 | alloca(guest が決めた長さ) で host の SIGSEGV | A | 全アーキ | 2017 の議論、2021 の series（題のみ） | 中 | 5 |
| 14 | N33 | sin6_scope_id を tswap16（host→target が 2023 年に直らず） | D | BE 5 つ | 半分直した型 | 極小 | 6 |
| 15 | N35 | sendmsg の cmsg を BE で変換しない | D | BE 5 つ | 2017 のパッチが無い | 中 | 6 |
| 16 | N34 | vsock／CAN／ALG の sockaddr を BE で変換しない | D | BE 5 つ | 出ず | 中 | 6 |
| 17 | N38 | ppc（32bit）の semid_ds の時刻が書かれない | D | ppc | 出ず | 小 | 2 |
| 18 | N36 | SEM_STAT_ANY、MSG_STAT_ANY、SHM_STAT_ANY が EINVAL | E〜D | 全アーキ | 出ず | 極小 | 2 |
| 19 | N27 | pipe2／socketpair の書き出し失敗で fd が漏れる | D | 全アーキ | 出ず | 小 | 7 |
| 20 | N28 | 小さい control で SCM_RIGHTS を受けると CTRUNC が消え fd が残る | D | 全アーキ | 出ず | 小 | 7 |
| 21 | N29 | TCP／UDP の option を全部 int として扱う | D | 全アーキ | 出ず | 中 | 8 |
| 22 | N12 | signalfd の ssi_int が BE 64bit で 0 | E〜D | s390x、ppc64、mips64 | 出ず | 小 | 6 |
| 23 | N2 | newfstatat／fstatat64 が NULL path を EFAULT（statx の修正の漏れ） | E | 全アーキ | 修正の半分 | 極小 | 9 |
| 24 | N9 | recvmmsg が timeout を読まない | E〜D | 全アーキ | 2020 のパッチ（未 merge） | 中 | 9 |
| 25 | N23 | /proc/self/stat が 44 欄 | E〜D | 全アーキ | 2025 のパッチ（未 merge） | 小 | 9 |
| 26 | N43 | sigqueue／timer の SIGCHLD と SIGIO の si_value が壊れる | E | 全アーキ | 出ず | 小 | 10 |
| 27 | N11 | BE の futex の語（WAKE_OP、PI）を host の順で書く | D | BE 5 つ | 2007 の議論のみ | 大 | 6 |
| 28 | N41 | block 中の SIGSEGV／SIGBUS が失われる | D | 全アーキ | 出ず | 大 | 10 |
| 29 | N26 | TCGETA／TCSETA が termio を int として扱う | E〜D | 全アーキ | 出ず | 中 | 12 |
| 30 | N22 | 32bit の穴のある範囲の mprotect／msync／mlock が成功 | E | arm、i386、ppc、mips | 出ず | 中 | 12 |
| 31 | N13 | ppc の SIGSEGV の si_code が常に MAPERR | E | ppc 系 3 つ | ソースに FIXME | 中 | 12 |
| 32 | N30 | int の option を 2〜3 バイトで読むと 1 バイトしか書かない | E | 全アーキ | 出ず | 極小 | 8 |
| 33 | N10 | 知らないフラグのビットを黙って捨てる（pipe2、epoll_create1 ほか） | E | 全アーキ | 出ず | 小 | 11 |
| 34 | N16 | kernel が EINVAL にするサイズを ENOMEM／EFAULT にする | E | 全アーキ | 出ず | 小 | 11 |
| 35 | N4 | サイズ引数を検証しない（signalfd4、sched_getattr、statfs64 ほか） | E | 全アーキ | 出ず | 小 | 11 |
| 36 | N5 | 何もしない呼び出しの近道が fd の検査を飛ばす | E | 全アーキ | 出ず | 小 | 11 |
| 37 | N24 | mmap の知らない PROT ビットで EINVAL | E | sweep で確認（aarch64、arm。再現プログラムは無い） | 出ず | 極小 | 11 |
| 38 | N25 | iovec の 2 番目以降が不正なとき pipe でも部分転送 | E | 全アーキ | 設計上の近似 | 中 | 11 |
| 39 | N15 | POSIX timer の si_timerid が timer_create の id と違う | E | 全アーキ | 出ず | 小 | 11 |
| 40 | N7 | nice が libc の nice() を呼ぶ（nice の syscall を持つ ABI） | E | arm、i386、ppc、ppc64、s390x、mips 系の 32bit など | 出ず | 小 | 11 |
| 41 | N1 | clock_getres が書き込めない res を無視 | E | 全アーキ | 出ず | 極小 | 11 |
| 42 | N6 | sigaltstack が「変更なし」の zero を ENOMEM | E | 全アーキ | 出ず | 極小 | 11 |
| 43 | N14 | arm の SIGILL の si_code が ILL_ILLOPN | E | arm | 出ず | 極小 | 11 |

（N3 と N31 は 1 行にまとめたので、行数は 43、原因は 44。）

## security process について

QEMU の公式ページを読んだ（読んだのは 2026-11-03）。

- [Security Process](<https://www.qemu.org/contribute/security-process/>): 「QEMU プロジェクトはメールでのセキュリティ問題の報告を受け付けなくなった」、新しい報告は「report a bug の手順で GitLab の issue（work item）を立て、**送信前に『confidential』にする**」。判断に迷うときは「安全側に倒して、最初は confidential にする」。「**非 virtualization の use case に当たる code や機能は、一般にセキュリティ上の欠陥としては扱われない**」とも書いてあり、その場合は公開のバグ手順に移される。
- [Security guide](<https://www.qemu.org/docs/master/system/security.html>)（ローカルでは `docs/system/security.rst`）: TCG を使う emulation は「non-virtualization use case」で、「**non-virtualization の use case に影響する bug は、いまのところセキュリティ上の bug とは見なさない**」、「その use case のユーザは QEMU が guest の隔離やセキュリティの保証を与えると期待してはならない」。

どちらのページも `linux-user` と `qemu-user` という語を**名指しはしていない**。ただし user mode emulation は TCG なので、私の読みでは non-virtualization の use case に当たる（これは私の読みで、QEMU の明文ではない）。したがって、このリストの中でセキュリティに関わりそうな件（N32 の漏れ、N17／N18／N19 の host メモリの読み書き、N3／N31 のスタックの溢れ、N42 のクラッシュ）は、**security process の対象ではなく、公開の issue で扱われる**と読める。

迷うなら、N32 だけ confidential で立てれば、ページの言う「安全側」になる（メンテナが non-virtualization と判断すれば公開に移るだけ）。

## 確かめた範囲

- **自分で走らせて確かめた**: 表の「head で再現」。head は `74f7bf4c59e6`（aarch64、arm、i386、x86_64、s390x、ppc、ppc64、riscv64、mips、mips64。mipsel、mips64el、ppc64le、loongarch64 は fa36fde7ace）。distro は 10.2.1。N8 と N39 の「退行」は、distro と head の同じ再現プログラムの結果の差。
- **ソースを読んだだけ**: 各行の「修正の小ささ」、N33 の `host_to_target_sockaddr()` の呼び出し元のうち getsockname 以外、N42 の「ほかのプロセスから kill された場合」、N46 のうち sparc の tag overflow で SIGEMT を使う経路（実行していない）。alpha／sparc／hppa での N44 は実行で確かめた（`FINDINGS.md` の「alpha、hppa、sparc」）。
- **確かめていない**: 既報の検索は gitlab の issue の全文検索と patchew の検索（件名中心）と WebSearch だけで、メーリングリストの本文の全文検索はしていない。上の「出ず」は「自分の検索では出なかった」の意味。

## alpha、hppa、sparc の追加（2026-11-03）

- **N44** は alpha、hppa、sparc64 でも出る（`pidfd_send_signal` に siginfo で EINVAL）。上の 3 番（MIPS のシグナル ABI）に「MIPS だけでなく alpha、hppa、sparc も」と足して、N44 を MIPS から切り離した 1 件として出すほうがよい（直し方は同じ 1 行）。**N40** は alpha、hppa、sparc では出ない（kernel の uapi が汎用の値のまま）ので、MIPS のままでよい。
- **N45**（sparc64 の `ipc_perm.mode` が2バイト）は N37（s390x の `ipc_perm.mode`）と同じ型の誤りで、2 番の SysV IPC の issue に1行足すのが自然。重さ D、修正は極小（`abi_uint` にして `#if` に TARGET_SPARC64）。sparc64 の `semctl(IPC_STAT)` が EFAULT になる件は原因が未確認なので、報告に入れるなら「観測」とだけ書く。
- **N46**（sparc の SIGEMT）は影響が小さい。報告するとしても、単独では出さず、シグナルの表の件にまとめるほうがよい。
