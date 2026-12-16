	      INT   0, 24
	      SUP   0, main
	      RET   0, 0
main:
	      INT   0, 24
	      LDA   1, 20
	     LITI   0, 0
	      STO   0, 1
	      LDA   1, 12
	     LITI   0, 0
	      STX   0, 1
	      POP   0, 1
L2:
	      LOD   1, 12
	     LITI   0, 24000
	     LSSI   0, 0
	      JPC   0, L3
	      LOD   1, 12
	     LITI   0, 3
	      MOD   0, 0
	     LITI   0, 0
	     EQLI   0, 0
	      JPC   0, L4
	      LDA   1, 16
	     LITI   0, 2
	   MINUSI   0, 0
	      STX   0, 1
	      POP   0, 1
	      JMP   0, L5
L4:
	      LOD   1, 12
	     LITI   0, 3
	      MOD   0, 0
	     LITI   0, 1
	     EQLI   0, 0
	      JPC   0, L6
	      LDA   1, 16
	     LITI   0, 65
	      STX   0, 1
	      POP   0, 1
	      JMP   0, L7
L6:
	      LDA   1, 16
	     LITI   0, 3
	      STX   0, 1
	      POP   0, 1
L7:
L5:
	      LDA   0, 20
	      LOD   1, 16
	      STO   0, 1
	      JMP   0, L8
L10:
	      LDA   1, 20
	      LOD   1, 20
	     LITI   0, 1
	     ADDI   0, 0
	      STX   0, 1
	      POP   0, 1
	      JMP   0, L9
L11:
	      LDA   1, 20
	      LOD   1, 20
	     LITI   0, 2
	     ADDI   0, 0
	      STX   0, 1
	      POP   0, 1
	      JMP   0, L9
L12:
	      LDA   1, 20
	      LOD   1, 20
	     LITI   0, 3
	     ADDI   0, 0
	      STX   0, 1
	      POP   0, 1
	      JMP   0, L9
L13:
	      LDA   1, 20
	      LOD   1, 20
	     LITI   0, 100
	     ADDI   0, 0
	      STX   0, 1
	      POP   0, 1
	      JMP   0, L9
L8:
	      LOD   0, 20
	     LITI   0, -2
	     EQLI   0, 0
	      JPT   0, L10
	      LOD   0, 20
	     LITI   0, 89104449
	     EQLI   0, 0
	      JPT   0, L11
	      LOD   0, 20
	     LITI   0, 3
	     EQLI   0, 0
	      JPT   0, L12
	      JMP   0, L13
L9:
L1:
	      LDA   1, 12
	      LOD   1, 12
	     LITI   0, 1
	     ADDI   0, 0
	      STX   0, 1
	      POP   0, 1
	      JMP   0, L2
L3:
	      INT   0, 12
	      LDA   0, 12
	      LOD   1, 20
	      POP   0, 5
	     ADDR   0, printf
	      CAL   0, 0
	      LDA   1, -4
	     LITI   0, 0
	      STO   0, 1
	      RET   0, 0
	      RET   0, 0
.literal    12  "%d\n"
