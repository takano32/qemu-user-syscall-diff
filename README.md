# qemu-user-syscall-diff

qemu-user と本物のカーネルで、syscall の境界の入力（NULL、ゼロ長、不正な fd、必須の出力ポインタの NULL）に対する戻りが同じかを総当たりで突き合わせる。
