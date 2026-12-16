	      INT   0, 28
	      SUP   0, main
	      RET   0, 0
leave_word:
	      INT   0, 16
	      LDA   1, 12
	     LITI   0, 256
	      STO   0, 1
	      LDA   1, -4
	      LOD   1, 12
	      STO   0, 1
	      RET   0, 0
	      RET   0, 0
match_char:
	      INT   0, 16
	      LDA   1, 12
	     LITI   0, 65
	     STOB   0, 0
	      LDA   0, 24
	      LDA   1, 12
	     LDIB   0, 0
	      STO   0, 1
	      JMP   0, L1
L3:
	      LDA   1, -4
	     LITI   0, 20
	      STO   0, 1
	      RET   0, 0
L4:
	      LDA   1, -4
	     LITI   0, 90
	      STO   0, 1
	      RET   0, 0
	      JMP   0, L2
L1:
	      LOD   0, 24
	     LITI   0, 65
	     EQLI   0, 0
	      JPT   0, L3
	      JMP   0, L4
L2:
	      RET   0, 0
main:
	      INT   0, 20
	      LDA   1, 12
	      INT   0, 16
	      POP   0, 3
	     ADDR   0, leave_word
	      CAL   0, 0
	      STX   0, 1
	      POP   0, 1
	      LDA   1, 16
	      INT   0, 16
	      POP   0, 3
	     ADDR   0, match_char
	      CAL   0, 0
	      STX   0, 1
	      POP   0, 1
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
