	      INT   0, 32
	      SUP   0, main
	      RET   0, 0
choose:
	      INT   0, 16
	      LOD   1, 12
	     LITI   0, 0
	     LEQI   0, 0
	      JPC   0, L1
	      LDA   1, -4
	     LITI   0, 0
	      STO   0, 1
	      RET   0, 0
L1:
	      LDA   0, 28
	      INT   0, 16
	      LOD   1, 12
	     LITI   0, 1
	     SUBI   0, 0
	      POP   0, 4
	     ADDR   0, choose
	      CAL   0, 0
	     LITI   0, 1
	     ADDI   0, 0
	      STO   0, 1
	      JMP   0, L2
L4:
	      LDA   1, -4
	     LITI   0, 2
	      STO   0, 1
	      RET   0, 0
L5:
	      LDA   1, -4
	     LITI   0, 4
	      STO   0, 1
	      RET   0, 0
L6:
	      LDA   1, -4
	     LITI   0, 9
	      STO   0, 1
	      RET   0, 0
	      JMP   0, L3
L2:
	      LOD   0, 28
	     LITI   0, 1
	     EQLI   0, 0
	      JPT   0, L4
	      LOD   0, 28
	     LITI   0, 3
	     EQLI   0, 0
	      JPT   0, L5
	      JMP   0, L6
L3:
	      RET   0, 0
main:
	      INT   0, 12
	      INT   0, 12
	      LDA   0, 12
	      INT   0, 16
	     LITI   0, 1
	      POP   0, 4
	     ADDR   0, choose
	      CAL   0, 0
	      INT   0, 16
	     LITI   0, 2
	      POP   0, 4
	     ADDR   0, choose
	      CAL   0, 0
	      INT   0, 16
	     LITI   0, 3
	      POP   0, 4
	     ADDR   0, choose
	      CAL   0, 0
	      POP   0, 7
	     ADDR   0, printf
	      CAL   0, 0
	      LDA   1, -4
	     LITI   0, 0
	      STO   0, 1
	      RET   0, 0
	      RET   0, 0
.literal    12  "%d,%d,%d\n"
