# CS 564 MiniRel Stage 6 — Test Report

## Environment and procedure

The supplied `cs564-stage6-g2-main.zip` snapshot (archive identifier `7518218b8a1c7507eca9e8217aec1371f3f7d3bd`) was built from source with `make clean` and `make` on macOS (Darwin, arm64), using Apple clang 21.0.0 through `g++`. The build succeeded with warnings. The required tests were run together with:

```sh
./qutest 1 5 7
```

Each test created a fresh database and loaded its own data. The complete console output is available separately in `test-results.log`.

## Results

| Test | Coverage | Observed record counts, in print order | Result |
| --- | --- | --- | --- |
| `qu.1` | Selection and projection, including conditions, empty results, and insertion into a result relation | 9, 9, 3, 12, 6, 0, 3, 6, 20 | Matches the counts and key values in the repository's `TESTING.md` |
| `qu.5` | INSERT, including attributes supplied out of catalog order | 29, 31 | Matches the counts and both inserted records in `TESTING.md` |
| `qu.7` | Conditional and unconditional DELETE | 29, 27, 24, 0, 3 | Matches the counts and remaining NBC records in `TESTING.md` |

For `qu.1`, the first projection matched the printed `soaps` table, the NBC projection preserved the requested column order, and the second write to `ned` appended three records. For `qu.5`, both inserted records appeared with the expected values, including the reordered INSERT. For `qu.7`, the final `stars` table was empty and the remaining `soaps` records had IDs 0, 4, and 7. No error diagnostic was observed in the test output.

## Limits

These results were compared with the expectations in the supplied repository's `TESTING.md`, not with the official Canvas output files, which were not available for this run. The tests were run on macOS, not on a UW–Madison CS machine; rerun and compare against the official `qu1.txt`, `qu5.txt`, and `qu7.txt` there before submission. This report covers only the three required query files.
