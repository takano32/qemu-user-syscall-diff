# qemu-user-syscall-diff

qemu-user と本物のカーネルで、syscall の境界の入力（NULL、ゼロ長、不正な fd、必須の出力ポインタの NULL など）に対する戻りが同じかを総当たりで突き合わせる。見つけたずれは原因ごとに束ねて `FINDINGS.md` に書く。

## 中身

- `src/probe.c` と `run.sh`: 最初の 10 個の syscall の総当たり（陽性対照つき）。結果は `results/REPORT.md`。
- `src/sweep.c` と `run-sweep.sh`: aarch64 の syscall 表のうち危険でないもの（`EXCLUDED.md` に除外と理由）を、引数の型から機械生成した境界値で全部。1件ごとに fork、fd は件ごとに開き直す。`ARCH=arm|x86_64` で別アーキ、`ROUND=2` で通常ファイル、pipe、epoll、eventfd の fd と実在する path を足した第二周。`run-sweep-extra.sh` は 32bit と x86_64 にしかない名前。
- `tools/gen-table.py`: カーネルのソース（`SYSCALL_DEFINEn`）から syscall 表と引数の種類を作る。`EXCLUDED.md` もここから出る。
- `sweep-compare.py`: native と qemu の結果を突き合わせ、揺れる行を外し、ずれを原因で束ねる（`MANUAL` が、手で読んで原因を決めた syscall の対応表）。
- `repro/` と `run-repro.sh`: 原因ごとの再現プログラム（C ライブラリ付きの静的リンク。aarch64、arm、x86_64、i386、s390x、riscv64、ppc）。結果は `results/REPRO.md`。
- 向きを変えた第二弾（2026-11-02）:
  - `build-nolibc.sh`、`src/nolibc-shim.h`、`run-xarch.sh`、`xarch-compare.py`: C ライブラリのクロスコンパイラが無いアーキ（ppc64le、mips64el、mipsel、loongarch64）も含め、カーネルの `tools/include/nolibc` で `sweep.c` を clang の `--target` でビルドして qemu で回す。native が無いアーキは aarch64 の native と qemu-aarch64 を基準にする。`MODE=ioctl` で、pty、socket、通常ファイルなどの fd に対する ioctl の総当たり（`sweep.c -DIOCTL`、`tools/gen-ioctl-table.py`）。
  - `src/multi.c`、`run-multi.sh`、`multi-compare.py`: signals（配送、siginfo、ucontext、sigaltstack、signalfd、SA_RESTART）、threads（clone と clone3 の flags、futex、robust list、leader の exit）、構造体の中のポインタとサイズ（pselect6、ppoll、epoll、msghdr と cmsg、iovec、openat2、fcntl、statx、setsockopt）を、C ライブラリ付きの静的バイナリで native と qemu に回す。
  - `run-danger.sh`、`src/sweep-table-danger.inc`: `EXCLUDED.md` の syscall の一部を使い捨ての docker コンテナ（ネットワーク無し、読み取り専用のルート、メモリと pid の上限）の中で回す。
- `results/`: 比較の結果。第一〜二周は `SWEEP-*.md`、`REPRO.md`（再現プログラムの結果）、`REPORT.md`。第三周は `XARCH-SUMMARY.md`（アーキを足した sweep の要約）、`XARCH-<arch>-<distro|master>.md`、`IOCTL-<arch>-*.md` と `NATIVE-nlio-*.md`（ioctl の総当たり）、`MULTI.md`（`multi.c` の比較）、`DANGER-r<N>-<arch>.md`（コンテナの中の除外 syscall）。生の結果（数十万行）は `build/sweep-out/` と `build/multi-out/` で git には入れていない（`make-results.sh` が結果ファイルを作り直す）。

```
./run.sh                     # 10 個の syscall
./run-sweep.sh               # aarch64 の第一周（native と qemu を2回ずつ、直列、nice 19）
ARCH=arm ./run-sweep.sh      # 32bit arm（native も走る）
ROUND=2 ./run-sweep.sh       # 第二周
./run-repro.sh               # 再現プログラム（aarch64、arm、x86_64、i386、s390x、riscv64、ppc）
ARCHS="s390x ppc64le riscv64" ./run-xarch.sh    # freestanding の sweep（native 無しのアーキ）。MODE=ioctl で ioctl の総当たり
./run-multi.sh               # signals、threads、構造体の中のポインタ、ioctl、/proc、netlink など（28 scenario）
./run-danger.sh              # 除外していた syscall の一部を使い捨ての docker コンテナの中で
./make-results.sh            # results/ を作り直す
```

`QEMU_EXTRA=/path/to/qemu-aarch64` でもう1つ qemu を足せる。全部 `nice -n 19`、直列。native の x86_64 はこの箱に無いので、x86_64 の比較は aarch64 の native で一致した行を基準にしている（`FINDINGS.md`）。
