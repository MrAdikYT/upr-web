# UPR: cvičné závěrečné testy

Statický web s cvičnými testy k předmětu Úvod do programování (jazyk C, VŠB): závěrečné testy jako jeden program, cvičné testy po třech úlohách a cvičné midtermy. Každá úloha má přesně zadaný vstup a výstup, sadu testů a referenční řešení.

- `index.html`: rozcestník
- `jak-na-test.html`: překlad, časté chyby, vzory kódu
- `testy/zaverecny-N.html`, `testy/test-N.html`, `testy/midterm-N.html`: testy
- `testy/*.tar.gz`: testy ke stažení (`test_00/stdin`, `stdout`, `args`, `exitcode`) se skriptem `run-tests.sh`
- `assets/judge.js`: odevzdání řešení na webu (Clang ve WebAssembly v `assets/clang`, WASI v `assets/wasi`)
- `reseni/`: referenční řešení

**Web:** https://mradikyt.github.io/upr-web/
