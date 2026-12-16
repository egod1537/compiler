	      INT   0, 20
	      SUP   0, main
	      RET   0, 0
main:
	      INT   0, 20
	      LDA   1, 12
	      LDA   1, 16
	     LITI   0, 0
	      STO   0, 0
	      LOD   1, 16
	      STO   0, 0
	      LOD   1, 16
	      POP   0, 1
L3:
	      LDA   1, 12
	      LDA   1, 16
	      LOD   1, 12
	     LITI   0, 1
	     ADDI   0, 0
	      STO   0, 0
	      LOD   1, 16
	      STO   0, 0
	      LOD   1, 16
	      POP   0, 1
L2:
	      LOD   1, 12
	     LITI   0, 3
	     LSSI   0, 0
	      JPT   0, L3
L1:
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
