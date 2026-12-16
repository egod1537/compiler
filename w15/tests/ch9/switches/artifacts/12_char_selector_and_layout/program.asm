	      INT   0, 56
	      SUP   0, main
	      RET   0, 0
.global_word 12 11
.global_byte 16 81
.global_word 20 24
main:
	      INT   0, 16
	      LDA   1, 12
	     LITI   0, 0
	      STO   0, 1
	      LDA   0, 52
	      LDA   0, 16
	     LDIB   0, 0
	      STO   0, 1
	      JMP   0, L1
L3:
	      LDA   1, 12
	     LITI   0, 10
	      STX   0, 1
	      POP   0, 1
	      JMP   0, L2
L4:
	      LDA   1, 12
	     LITI   0, 20
	      STX   0, 1
	      POP   0, 1
	      JMP   0, L2
L5:
	      LDA   1, 12
	     LITI   0, 90
	      STX   0, 1
	      POP   0, 1
	      JMP   0, L2
L1:
	      LOD   0, 52
	     LITI   0, 80
	     EQLI   0, 0
	      JPT   0, L3
	      LOD   0, 52
	     LITI   0, 81
	     EQLI   0, 0
	      JPT   0, L4
	      JMP   0, L5
L2:
	      INT   0, 12
	      LDA   0, 36
	      LOD   1, 12
	      LOD   0, 12
	      LOD   0, 20
	      POP   0, 7
	     ADDR   0, printf
	      CAL   0, 0
	      LDA   1, -4
	     LITI   0, 0
	      STO   0, 1
	      RET   0, 0
	      RET   0, 0
.literal    24  "layout"
.literal    36  "%d,%d,%s\n"
