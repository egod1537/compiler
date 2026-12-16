	      INT   0, 20
	      SUP   0, main
	      RET   0, 0
main:
	      INT   0, 16
	      LDA   1, 12
	     LITI   0, 0
	      STX   0, 1
	      POP   0, 1
	     LITI   0, 0
	     JPCR   0, L1
	      LDA   1, 12
	      LDX   0, 1
	     INCI   0, 0
	      STX   0, 1
L1:
	      POP   0, 1
	     LITI   0, 1
	     JPTR   0, L2
	      LDA   1, 12
	      LDX   0, 1
	     INCI   0, 0
	      STX   0, 1
L2:
	      POP   0, 1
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
