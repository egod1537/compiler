	      INT   0, 24
	      SUP   0, main
	      RET   0, 0
main:
	      INT   0, 20
	      LDA   1, 12
	     LITI   0, 0
	      STO   0, 1
	      LDA   0, 20
	     LITI   0, 9
	      STO   0, 1
	      JMP   0, L1
L3:
	      LDA   1, 12
	      LDA   1, 16
	     LITI   0, 11
	      STO   0, 0
	      LOD   1, 16
	      STO   0, 0
	      LOD   1, 16
	      POP   0, 1
	      JMP   0, L2
L4:
	      LDA   1, 12
	      LDA   1, 16
	     LITI   0, 22
	      STO   0, 0
	      LOD   1, 16
	      STO   0, 0
	      LOD   1, 16
	      POP   0, 1
	      JMP   0, L2
L5:
	      LDA   1, 12
	      LDA   1, 16
	     LITI   0, 77
	      STO   0, 0
	      LOD   1, 16
	      STO   0, 0
	      LOD   1, 16
	      POP   0, 1
	      JMP   0, L2
	      JMP   0, L2
L1:
	      LOD   0, 20
	     LITI   0, 1
	     EQLI   0, 0
	      JPT   0, L3
	      LOD   0, 20
	     LITI   0, 2
	     EQLI   0, 0
	      JPT   0, L4
	      JMP   0, L5
L2:
	      INT   0, 12
	      LDA   0, 12
	      LOD   1, 12
	      POP   0, 5
	     ADDR   0, printf
	      CAL   0, 0
	      LDA   1, -4
	     LITI   0, 0
	      STO   0, 1
	      RET   0, 0
	      RET   0, 0
.literal    12  "%d\n"
