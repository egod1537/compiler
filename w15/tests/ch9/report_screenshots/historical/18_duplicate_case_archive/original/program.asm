	      INT   0, 16
	      SUP   0, main
	      RET   0, 0
main:
	      INT   0, 12
	      LDA   0, 12
	     LITI   0, 65
	      STO   0, 1
	      JMP   0, L1
L3:
	      JMP   0, L2
L4:
	      JMP   0, L2
	      JMP   0, L2
L1:
	      LOD   0, 12
	     LITI   0, 1805280577
	     EQLI   0, 0
	      JPT   0, L3
	      LOD   0, 12
	     LITI   0, 65
	     EQLI   0, 0
	      JPT   0, L4
	      JMP   0, L2
L2:
	      LDA   1, -4
	     LITI   0, 0
	      STO   0, 1
	      RET   0, 0
	      RET   0, 0
