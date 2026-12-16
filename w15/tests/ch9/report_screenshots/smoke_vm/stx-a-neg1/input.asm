INT 0, 64
INT 0, 12
LITI 0, 12
LITI 0, 48
LITI 0, 42
STX 0, -1
LOD 0, 48
LOD 0, 52
POP 0, 7
ADDR 0, printf
CAL 0, 0
RET 0, 0
.literal 12 "value=%d stored=%d next=%d\n"
.literal 48 7
.literal 52 99
