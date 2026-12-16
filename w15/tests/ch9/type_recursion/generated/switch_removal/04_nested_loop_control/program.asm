	      INT   0, 28
	      SUP   0, main
	      RET   0, 0
main:
	      INT   0, 28
	      LDA   1, 12
	     LITI   0, 0
	      STO   0, 1
	      LDA   1, 20
	     LITI   0, 0
	      STO   0, 1
L2:
	      LOD   1, 12
	     LITI   0, 3
	     LSSI   0, 0
	      JPC   0, L3
	      LDA   1, 12
	      LDA   1, 24
	      LOD   1, 12
	     LITI   0, 1
	     ADDI   0, 0
	      STO   0, 0
	      LOD   1, 24
	      STO   0, 0
	      LOD   1, 24
	      POP   0, 1
	      LDA   1, 16
	      LDA   1, 24
	     LITI   0, 1
	      STO   0, 0
	      LOD   1, 24
	      STO   0, 0
	      LOD   1, 24
	      POP   0, 1
L5:
	      LOD   1, 16
	     LITI   0, 5
	     LEQI   0, 0
	      JPC   0, L6
	      LOD   1, 16
	     LITI   0, 2
	     EQLI   0, 0
	      JPC   0, L7
	      JMP   0, L4
L7:
	      LOD   1, 16
	     LITI   0, 4
	     EQLI   0, 0
	      JPC   0, L8
	      JMP   0, L6
L8:
	      LOD   1, 12
	     LITI   0, 2
	     EQLI   0, 0
	      JPC   0, L9
	      LDA   1, 20
	      LDA   1, 24
	      LOD   1, 20
	      LOD   1, 16
	     LITI   0, 10
	     MULI   0, 0
	     ADDI   0, 0
	      STO   0, 0
	      LOD   1, 24
	      STO   0, 0
	      LOD   1, 24
	      POP   0, 1
	      JMP   0, L10
L9:
	      LDA   1, 20
	      LDA   1, 24
	      LOD   1, 20
	      LOD   1, 16
	     ADDI   0, 0
	      STO   0, 0
	      LOD   1, 24
	      STO   0, 0
	      LOD   1, 24
	      POP   0, 1
L10:
L4:
	      LDA   1, 16
	      LDA   1, 24
	      LOD   1, 16
	     LITI   0, 1
	     ADDI   0, 0
	      STO   0, 0
	      LOD   1, 24
	      STO   0, 0
	      LOD   1, 24
	      POP   0, 1
	      JMP   0, L5
L6:
	      LOD   1, 12
	     LITI   0, 2
	     EQLI   0, 0
	      JPC   0, L11
	      JMP   0, L1
L11:
	      LDA   1, 20
	      LDA   1, 24
	      LOD   1, 20
	     LITI   0, 100
	     ADDI   0, 0
	      STO   0, 0
	      LOD   1, 24
	      STO   0, 0
	      LOD   1, 24
	      POP   0, 1
L1:
	      JMP   0, L2
L3:
	      INT   0, 12
	      LDA   0, 12
	      LOD   1, 20
	      LOD   1, 12
	      LOD   1, 16
	      POP   0, 7
	     ADDR   0, printf
	      CAL   0, 0
	      LDA   1, -4
	     LITI   0, 0
	      STO   0, 1
	      RET   0, 0
	      RET   0, 0
.literal    12  "%d,%d,%d\n"
