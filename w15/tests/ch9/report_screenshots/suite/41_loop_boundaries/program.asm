	      INT   0, 24
	      SUP   0, main
	      RET   0, 0
main:
	      INT   0, 24
	      LDA   1, 12
	      LDA   1, 20
	     LITI   0, 0
	      STO   0, 0
	      LOD   1, 20
	      STO   0, 0
	      LOD   1, 20
	      POP   0, 1
	      LDA   1, 16
	      LDA   1, 20
	     LITI   0, 0
	      STO   0, 0
	      LOD   1, 20
	      STO   0, 0
	      LOD   1, 20
	      POP   0, 1
L2:
	      LOD   1, 12
	     LITI   0, 0
	     LSSI   0, 0
	      JPC   0, L3
	      LDA   1, 12
	      LDA   1, 20
	      LOD   1, 12
	     LITI   0, 1
	     ADDI   0, 0
	      STO   0, 0
	      LOD   1, 20
	      STO   0, 0
	      LOD   1, 20
	      POP   0, 1
L1:
	      JMP   0, L2
L3:
L6:
	      LDA   1, 16
	      LDA   1, 20
	      LOD   1, 16
	     LITI   0, 1
	     ADDI   0, 0
	      STO   0, 0
	      LOD   1, 20
	      STO   0, 0
	      LOD   1, 20
	      POP   0, 1
L5:
	      LOD   1, 16
	     LITI   0, 0
	     LSSI   0, 0
	      JPT   0, L6
L4:
	      INT   0, 12
	      LDA   0, 12
	      LOD   1, 12
	      LOD   1, 16
	      POP   0, 6
	     ADDR   0, printf
	      CAL   0, 0
	      LDA   1, -4
	     LITI   0, 0
	      STO   0, 1
	      RET   0, 0
	      RET   0, 0
.literal    12  "%d,%d\n"
