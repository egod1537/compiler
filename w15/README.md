# Photographed appendix transcription

The photographed Appendix A2, A3, A4, and A9 programs in `img/` are restored
in `c.l`, `c.y`, `support.c`, and `main.c`. This includes storage classes,
declarator and enum initializers, specifier merging, assembly-file setup, and
the semantic-analysis/code-generation calls shown in the photographs.

## Build status

The `w15` compiler builds the parser, semantic analyzer, and code generator
with `make`. The interpreter sources live in `interpreter/`. The final test
runner uses Python 3.10 or later, `make`, `cc`, Bison and Flex, and the `yacc`
and `lex` commands for the interpreter build.

The one Bison shift/reduce conflict is the conventional dangling-`else`
conflict and resolves by shifting `else` to the nearest unmatched `if`.

## Build and run

Run these commands from `w15/`.

```sh
make clean && make
./parser tests/ch9/smoke.c
./parser -o /tmp/w15-smoke.asm tests/ch9/smoke.c
./parser --semantic-only tests/ch9/smoke.c
```

The default compiler command writes `a.asm`. `-o` selects the ASM path.
`--semantic-only` prints the semantic AST after successful analysis and exits
before code generation.

## Reproduce the final verification

```sh
python3 -B tests/final/run.py
```

The runner prints a fresh output directory. Use `--output /tmp/w15-final-retest`
to choose a new directory explicitly. It runs `make test` for the CH6 and CH7
semantic tests, builds the interpreter from scratch in a temporary directory,
and runs CH9, initializer, STX removal, recursive type, switch rejection, and
standalone VM tests. It restores the original interpreter binary after the
run. It checks all generated ASM for `STX` and statically checks the statement
function signatures for the removed switch arguments.

Use `make test` by itself to rerun CH6 and CH7. These reports also use a fresh
directory. Set `CH7_RESULTS_DIR` to give them a particular new path.

```sh
CH7_RESULTS_DIR=/tmp/w15-ch6-ch7-retest make test
```

The active list contains 47 CH6 cases and 48 CH7 cases. Historical CH7 TC31,
CH9 23, and the former switch implementation suite depend on switch support
and are excluded from the final run. Their inputs, expectations, and results
are kept. The CH7 case-outside-switch test and current switch rejection tests
run as negative tests. TC48, TC49, and CH6-5-10 are historical entries with no
input files in the corresponding suites.

The checked-in verification includes the [summary](tests/final/SUMMARY.md),
[case results](tests/final/results.tsv), [build log](tests/final/build.log),
[scan log](tests/final/scan.log), and [requirements checklist](tests/final/REQUIREMENTS.md).
For each case, the results table points to its source, optional standard input,
generated or supplied ASM, and logs with real commands, output, and exit statuses.
