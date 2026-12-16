INT 0, 64
INT 0, 12
LITI 0, 12
LITI 0, 48
LDX 0, -1
POP 0, 6
ADDR 0, printf
CAL 0, 0
RET 0, 0
.literal 12 "addr=%d result=%d\n"
.literal 48 42
