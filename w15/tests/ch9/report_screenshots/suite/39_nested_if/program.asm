	      INT   0, 28
	      SUP   0, main
	      RET   0, 0
classify:
	      INT   0, 20
	      LOD   1, 12
	     LITI   0, 0
	     GTRI   0, 0
	      JPC   0, L1
	      LOD   1, 12
	     LITI   0, 2
	      MOD   0, 0
	     LITI   0, 0
	     EQLI   0, 0
	      JPC   0, L2
	      LDA   1, -4
	     LITI   0, 1
	      STO   0, 1
	      RET   0, 0
	      JMP   0, L3
L2:
	      LDA   1, -4
	     LITI   0, 2
	      STO   0, 1
	      RET   0, 0
L3:
	      JMP   0, L4
L1:
	      LDA   1, -4
	     LITI   0, 3
	      STO   0, 1
	      RET   0, 0
L4:
	      RET   0, 0
main:
	      INT   0, 16
	      INT   0, 12
	      LDA   0, 12
	      INT   0, 16
	     LITI   0, 5
	      POP   0, 4
	     ADDR   0, classify
	      CAL   0, 0
	      INT   0, 16
	     LITI   0, 2
	   MINUSI   0, 0
	      POP   0, 4
	     ADDR   0, classify
	      CAL   0, 0
	      INT   0, 16
	     LITI   0, 8
	      POP   0, 4
	     ADDR   0, classify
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
