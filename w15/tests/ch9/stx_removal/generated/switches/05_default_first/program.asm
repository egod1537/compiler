	      INT   0, 28
	      SUP   0, main
	      RET   0, 0
pick:
	      INT   0, 24
	      LDA   1, 16
	     LITI   0, 0
	      STO   0, 1
	      LDA   0, 24
	      LOD   1, 12
	      STO   0, 1
	      JMP   0, L1
L3:
	      LDA   1, 16
	      LDA   1, 20
	     LITI   0, 90
	      STO   0, 0
	      LOD   1, 20
	      STO   0, 0
	      LOD   1, 20
	      POP   0, 1
	      JMP   0, L2
L4:
	      LDA   1, 16
	      LDA   1, 20
	     LITI   0, 20
	      STO   0, 0
	      LOD   1, 20
	      STO   0, 0
	      LOD   1, 20
	      POP   0, 1
	      JMP   0, L2
	      JMP   0, L2
L1:
	      LOD   0, 24
	     LITI   0, 2
	     EQLI   0, 0
	      JPT   0, L4
	      JMP   0, L3
L2:
	      LDA   1, -4
	      LOD   1, 16
	      STO   0, 1
	      RET   0, 0
	      RET   0, 0
main:
	      INT   0, 16
	      INT   0, 12
	      LDA   0, 12
	      INT   0, 16
	     LITI   0, 2
	      POP   0, 4
	     ADDR   0, pick
	      CAL   0, 0
	      INT   0, 16
	     LITI   0, 9
	      POP   0, 4
	     ADDR   0, pick
	      CAL   0, 0
	      POP   0, 6
	     ADDR   0, printf
	      CAL   0, 0
	      LDA   1, -4
	     LITI   0, 0
	      STO   0, 1
	      RET   0, 0
	      RET   0, 0
.literal    12  "%d,%d\n"
