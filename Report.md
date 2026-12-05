# CS 564 Stage 6 — Report

## Group Members and Contributions

### Tianyi Chen

Email: tchen523@wisc.edu

**Part A: SELECT and projection.** Responsible for `QU_Select` and `ScanSelect` in `select.C`, including scans with and without a `WHERE` condition and writing projected columns to the result relation in the specified order.

### Hua Zhou

Email: hzhou397@wisc.edu

**Part B: INSERT and submission materials.** Responsible for `QU_Insert` in `insert.C`, placing values at their catalog-defined offsets and handling reordered and missing attributes. Organized the group contribution document and final submission package.

### Tianrui Shang

Email: tshang7@wisc.edu

**Part C: DELETE and integration testing.** Responsible for `QU_Delete` in `delete.C`, including conditional and unconditional deletion. Responsible for building the integrated project, running `qu.1`, `qu.5`, and `qu.7`, comparing results, and retesting after fixes.

## Test Results

| Test | Coverage | Observed record counts, in print order | Result |
| --- | --- | --- | --- |
| `qu.1` | Selection and projection, including conditions, empty results, and insertion into a result relation | 9, 9, 3, 12, 6, 0, 3, 6, 20 | Matches the counts and key values in the repository's `TESTING.md` |
| `qu.5` | INSERT, including attributes supplied out of catalog order | 29, 31 | Matches the counts and both inserted records in `TESTING.md` |
| `qu.7` | Conditional and unconditional DELETE | 29, 27, 24, 0, 3 | Matches the counts and remaining NBC records in `TESTING.md` |

For `qu.1`, the first projection matched the printed `soaps` table, the NBC projection preserved the requested column order, and the second write to `ned` appended three records. For `qu.5`, both inserted records appeared with the expected values, including the reordered INSERT. For `qu.7`, the final `stars` table was empty and the remaining `soaps` records had IDs 0, 4, and 7. No error diagnostic was observed in the test output.
