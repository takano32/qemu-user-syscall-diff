# アーキを足した sweep の要約

基準は aarch64 の native（同じ freestanding ビルド）。`X-only` は「qemu-aarch64 は native と一致しているのに、その guest の qemu だけ違う」行。そのうち既知の別枠（eager、order、unimpl、zero-count）に入らない行の組を `OTHER` に数えた。OTHER は読んで外した（ABI の定数、signal の番号、sigsetsize などの違いで、`FINDINGS.md` に理由）。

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
