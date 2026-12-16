	      INT   0, 24
	      SUP   0, main
	      RET   0, 0
main:
	      INT   0, 16
	      LDA   1, 12
	     LITI   0, 0
	      STO   0, 1
	      LDA   0, 20
	     LITI   0, 2
	      STO   0, 1
	      JMP   0, L1
L3:
	      LDA   1, 12
	     LITI   0, 10
	      STX   0, 1
	      POP   0, 1
	      LDA   0, 20
	     LITI   0, 3
	      STO   0, 1
	      JMP   0, L4
L6:
	      LDA   1, 12
	     LITI   0, 70
	      STX   0, 1
	      POP   0, 1
	      JMP   0, L5
L7:
	      LDA   1, 12
	      LOD   1, 12
	     LITI   0, 4
	     ADDI   0, 0
	      STX   0, 1
	      POP   0, 1
	      JMP   0, L5
L8:
	      LDA   1, 12
	     LITI   0, 80
	      STX   0, 1
	      POP   0, 1
	      JMP   0, L5
L4:
	      LOD   0, 20
	     LITI   0, 2
	     EQLI   0, 0
	      JPT   0, L6
	      LOD   0, 20
	     LITI   0, 3
	     EQLI   0, 0
	      JPT   0, L7
	      JMP   0, L8
L5:
	      LDA   1, 12
	      LOD   1, 12
	     LITI   0, 6
	     ADDI   0, 0
	      STX   0, 1
	      POP   0, 1
	      JMP   0, L2
L9:
	      LDA   1, 12
	     LITI   0, 90
	      STX   0, 1
	      POP   0, 1
	      JMP   0, L2
	      JMP   0, L2
L1:
	      LOD   0, 20
	     LITI   0, 2
	     EQLI   0, 0
	      JPT   0, L3
	      LOD   0, 20
	     LITI   0, 3
	     EQLI   0, 0
	      JPT   0, L9
	      JMP   0, L2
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
