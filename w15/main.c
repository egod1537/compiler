#include "type.h"
#include <stdio.h>
#include <string.h>

extern FILE *yyin;
FILE *fout;

extern int syntax_err;
extern int semantic_err;
extern int gen_err;
extern A_NODE *root;

void initialize(void);
int yyparse(void);
void semantic_analysis(A_NODE *);
void print_sem_ast(A_NODE *);
void code_generation(A_NODE *);

int main(int argc, char *argv[]) {
  char *input;
  char *output = "a.asm";
  BOOLEAN semantic_only = FALSE;

  if (argc == 2) {
    input = argv[1];
  } else if (argc == 3 && strcmp(argv[1], "--semantic-only") == 0) {
    input = argv[2];
    semantic_only = TRUE;
  } else if (argc == 4 && strcmp(argv[1], "-o") == 0) {
    output = argv[2];
    input = argv[3];
  } else {
    printf("usage: %s [-o output] source\n       %s --semantic-only source\n",
           argv[0], argv[0]);
    return 1;
  }

  yyin = fopen(input, "r");
  if (yyin == NULL) {
    printf("cannot open input file: %s\n", input);
    return 1;
  }

  printf("start syntax analysis\n");
  initialize();

  int parse_result = yyparse();
  fclose(yyin);

  if (parse_result || syntax_err)
    return 1;

  printf("start semantic analysis\n");
  semantic_analysis(root);

  if (semantic_err)
    return 1;

  if (semantic_only) {
    print_sem_ast(root);
    return 0;
  }

  fout = fopen(output, "w");
  if (fout == NULL) {
    printf("cannot open output file: %s\n", output);
    return 1;
  }

  printf("start code generation\n");
  code_generation(root);

  int close_result = fclose(fout);

  return (gen_err || close_result != 0) ? 1 : 0;
}
