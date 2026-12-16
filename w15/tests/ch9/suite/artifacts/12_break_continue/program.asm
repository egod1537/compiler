	      INT   0, 20
	      SUP   0, main
	      RET   0, 0
main:
	      INT   0, 20
	      LDA   1, 16
	     LITI   0, 0
	      STX   0, 1
	      POP   0, 1
	      LDA   1, 12
	     LITI   0, 1
	      STX   0, 1
	      POP   0, 1
L2:
	      LOD   1, 12
	     LITI   0, 10
	     LEQI   0, 0
	      JPC   0, L3
	      LOD   1, 12
	     LITI   0, 3
	     EQLI   0, 0
	      JPC   0, L4
	      JMP   0, L1
L4:
	      LOD   1, 12
	     LITI   0, 6
	     EQLI   0, 0
	      JPC   0, L5
	      JMP   0, L3
L5:
	      LDA   1, 16
	      LOD   1, 16
	      LOD   1, 12
	     ADDI   0, 0
	      STX   0, 1
	      POP   0, 1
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
	      LOD   1, 16
	      POP   0, 5
	     ADDR   0, printf
	      CAL   0, 0
	      LDA   1, -4
	     LITI   0, 0
	      STO   0, 1
	      RET   0, 0
	      RET   0, 0
.literal    12  "%d\n"
