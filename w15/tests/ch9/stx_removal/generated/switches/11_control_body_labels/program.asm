	      INT   0, 36
	      SUP   0, main
	      RET   0, 0
via_if:
	      INT   0, 24
	      LDA   1, 16
	     LITI   0, 0
	      STO   0, 1
	      LDA   0, 32
	      LOD   1, 12
	      STO   0, 1
	      JMP   0, L1
	     LITI   0, 0
	      JPC   0, L3
L4:
	      LDA   1, 16
	      LDA   1, 20
	     LITI   0, 11
	      STO   0, 0
	      LOD   1, 20
	      STO   0, 0
	      LOD   1, 20
	      POP   0, 1
	      JMP   0, L2
	      JMP   0, L5
L3:
L6:
	      LDA   1, 16
	      LDA   1, 20
	     LITI   0, 22
	      STO   0, 0
	      LOD   1, 20
	      STO   0, 0
	      LOD   1, 20
	      POP   0, 1
	      JMP   0, L2
L5:
L7:
	      LDA   1, 16
	      LDA   1, 20
	     LITI   0, 99
	      STO   0, 0
	      LOD   1, 20
	      STO   0, 0
	      LOD   1, 20
	      POP   0, 1
	      JMP   0, L2
L1:
	      LOD   0, 32
	     LITI   0, 1
	     EQLI   0, 0
	      JPT   0, L4
	      LOD   0, 32
	     LITI   0, 2
	     EQLI   0, 0
	      JPT   0, L6
	      JMP   0, L7
L2:
	      LDA   1, -4
	      LOD   1, 16
	      STO   0, 1
	      RET   0, 0
	      RET   0, 0
via_while:
	      INT   0, 28
	      LDA   1, 16
	     LITI   0, 0
	      STO   0, 1
	      LDA   1, 20
	     LITI   0, 0
	      STO   0, 1
	      LDA   0, 32
	      LOD   1, 12
	      STO   0, 1
	      JMP   0, L8
L11:
	      LOD   1, 16
	     LITI   0, 2
	     LSSI   0, 0
	      JPC   0, L12
L13:
	      LDA   1, 20
	      LDA   1, 24
	      LOD   1, 20
	     LITI   0, 3
	     ADDI   0, 0
	      STO   0, 0
	      LOD   1, 24
	      STO   0, 0
	      LOD   1, 24
	      POP   0, 1
	      LDA   1, 16
	      LDA   1, 24
	      LOD   1, 16
	     LITI   0, 1
	     ADDI   0, 0
	      STO   0, 0
	      LOD   1, 24
	      STO   0, 0
	      LOD   1, 24
	      POP   0, 1
	      LOD   1, 16
	     LITI   0, 1
	     EQLI   0, 0
	      JPC   0, L14
	      JMP   0, L10
L14:
	      JMP   0, L12
L10:
	      JMP   0, L11
L12:
	      LDA   1, 20
	      LDA   1, 24
	      LOD   1, 20
	     LITI   0, 10
	     ADDI   0, 0
	      STO   0, 0
	      LOD   1, 24
	      STO   0, 0
	      LOD   1, 24
	      POP   0, 1
	      JMP   0, L9
L15:
	      LDA   1, 20
	      LDA   1, 24
	     LITI   0, 99
	      STO   0, 0
	      LOD   1, 24
	      STO   0, 0
	      LOD   1, 24
	      POP   0, 1
	      JMP   0, L9
L8:
	      LOD   0, 32
	     LITI   0, 3
	     EQLI   0, 0
	      JPT   0, L13
	      JMP   0, L15
L9:
	      LDA   1, -4
	      LOD   1, 20
	      STO   0, 1
	      RET   0, 0
	      RET   0, 0
via_do:
	      INT   0, 28
	      LDA   1, 16
	     LITI   0, 0
	      STO   0, 1
	      LDA   1, 20
	     LITI   0, 0
	      STO   0, 1
	      LDA   0, 32
	      LOD   1, 12
	      STO   0, 1
	      JMP   0, L16
L20:
L21:
	      LDA   1, 20
	      LDA   1, 24
	      LOD   1, 20
	     LITI   0, 4
	     ADDI   0, 0
	      STO   0, 0
	      LOD   1, 24
	      STO   0, 0
	      LOD   1, 24
	      POP   0, 1
	      LDA   1, 16
	      LDA   1, 24
	      LOD   1, 16
	     LITI   0, 1
	     ADDI   0, 0
	      STO   0, 0
	      LOD   1, 24
	      STO   0, 0
	      LOD   1, 24
	      POP   0, 1
L19:
	      LOD   1, 16
	     LITI   0, 2
	     LSSI   0, 0
	      JPT   0, L20
L18:
	      LDA   1, 20
	      LDA   1, 24
	      LOD   1, 20
	     LITI   0, 10
	     ADDI   0, 0
	      STO   0, 0
	      LOD   1, 24
	      STO   0, 0
	      LOD   1, 24
	      POP   0, 1
	      JMP   0, L17
L22:
	      LDA   1, 20
	      LDA   1, 24
	     LITI   0, 99
	      STO   0, 0
	      LOD   1, 24
	      STO   0, 0
	      LOD   1, 24
	      POP   0, 1
	      JMP   0, L17
L16:
	      LOD   0, 32
	     LITI   0, 4
	     EQLI   0, 0
	      JPT   0, L21
	      JMP   0, L22
L17:
	      LDA   1, -4
	      LOD   1, 20
	      STO   0, 1
	      RET   0, 0
	      RET   0, 0
via_for:
	      INT   0, 28
	      LDA   1, 16
	     LITI   0, 0
	      STO   0, 1
	      LDA   1, 20
	     LITI   0, 0
	      STO   0, 1
	      LDA   0, 32
	      LOD   1, 12
	      STO   0, 1
	      JMP   0, L23
	      LDA   1, 16
	      LDA   1, 24
	     LITI   0, 88
	      STO   0, 0
	      LOD   1, 24
	      STO   0, 0
	      LOD   1, 24
	      POP   0, 1
L26:
	      LOD   1, 16
	     LITI   0, 2
	     LSSI   0, 0
	      JPC   0, L27
L28:
	      LDA   1, 20
	      LDA   1, 24
	      LOD   1, 20
	     LITI   0, 5
	     ADDI   0, 0
	      STO   0, 0
	      LOD   1, 24
	      STO   0, 0
	      LOD   1, 24
	      POP   0, 1
	      LOD   1, 16
	     LITI   0, 0
	     EQLI   0, 0
	      JPC   0, L29
	      JMP   0, L25
L29:
	      JMP   0, L27
L25:
	      LDA   1, 16
	      LDA   1, 24
	      LOD   1, 16
	     LITI   0, 1
	     ADDI   0, 0
	      STO   0, 0
	      LOD   1, 24
	      STO   0, 0
	      LOD   1, 24
	      POP   0, 1
	      JMP   0, L26
L27:
	      LDA   1, 20
	      LDA   1, 24
	      LOD   1, 20
	     LITI   0, 10
	     ADDI   0, 0
	      STO   0, 0
	      LOD   1, 24
	      STO   0, 0
	      LOD   1, 24
	      POP   0, 1
	      JMP   0, L24
L30:
	      LDA   1, 20
	      LDA   1, 24
	     LITI   0, 99
	      STO   0, 0
	      LOD   1, 24
	      STO   0, 0
	      LOD   1, 24
	      POP   0, 1
	      JMP   0, L24
L23:
	      LOD   0, 32
	     LITI   0, 5
	     EQLI   0, 0
	      JPT   0, L28
	      JMP   0, L30
L24:
	      LDA   1, -4
	      LOD   1, 20
	      STO   0, 1
	      RET   0, 0
	      RET   0, 0
main:
	      INT   0, 16
	      INT   0, 12
	      LDA   0, 12
	      INT   0, 16
	     LITI   0, 1
	      POP   0, 4
	     ADDR   0, via_if
	      CAL   0, 0
	      INT   0, 16
	     LITI   0, 2
	      POP   0, 4
	     ADDR   0, via_if
	      CAL   0, 0
	      INT   0, 16
	     LITI   0, 3
	      POP   0, 4
	     ADDR   0, via_while
	      CAL   0, 0
	      INT   0, 16
	     LITI   0, 4
	      POP   0, 4
	     ADDR   0, via_do
	      CAL   0, 0
	      INT   0, 16
	     LITI   0, 5
	      POP   0, 4
	     ADDR   0, via_for
	      CAL   0, 0
	      POP   0, 9
	     ADDR   0, printf
	      CAL   0, 0
	      LDA   1, -4
	     LITI   0, 0
	      STO   0, 1
	      RET   0, 0
	      RET   0, 0
.literal    12  "%d,%d,%d,%d,%d\n"
