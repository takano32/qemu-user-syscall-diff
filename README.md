# qemu-user-syscall-diff

qemu-user と本物のカーネルで、syscall の境界の入力（NULL、ゼロ長、不正な fd、必須の出力ポインタの NULL）に対する戻りが同じかを総当たりで突き合わせる。

## 仕組み

- `src/probe.c` は aarch64 専用の静的リンクのバイナリで、10 個の syscall を `svc #0` で直接呼ぶ（libc のラッパーを通さない）。引数ごとに境界の値の一覧（NULL、有効な領域、アドレス 1、PROT_NONE のページ、ガードページの 8 バイト手前 `EDGE`、ゼロ長、巨大な長さ `BIG*`、有効・閉じた・負・書き込み専用の fd など）を持ち、直積を全部試す。1 件ごとに fork して `alarm(1)` を掛けるので、ブロックやクラッシュも結果（`SIG14` など）として出る。
- 出力は `syscall<TAB>引数のラベル<TAB>結果`。結果は戻り値か `-ERRNO`。出力バッファが書き換わったら `+w`、`EDGE` の手前の 8 バイトが書き換わったら `+e`。
- 同じバイナリをネイティブと qemu-user で流し、`compare.py` が突き合わせる。陽性対照（既知のずれ）が検出できるかも表の先頭に出す。
- 同じアーキの guest（aarch64 を aarch64 の箱で）を比べるので、ABI の違いによる偽陽性が入らない。別アーキの guest は未実施。

```
./run.sh                                  # 配布版の qemu-aarch64 とネイティブ
QEMU_EXTRA=/path/to/qemu-aarch64 ./run.sh # もう1つ qemu を足す
```

結果は `results/`（`ENV.txt` に版、`*.tsv` に全件、`REPORT.md` に比較）。全部 `nice -n 19` で、`/` を cwd にして流す。
