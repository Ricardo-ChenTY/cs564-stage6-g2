# CS 564 Stage 6 — MiniRel query operators

MiniRel runs selection, projection, insertion, and deletion on heap-file relations. `SELECT` projects matching records into a result relation. `INSERT` packs values at their catalog offsets, and `DELETE` removes matching records with a heap-file scan.

## Team responsibilities

| Team member | Responsibility |
| --- | --- |
| Tianyi Chen | SELECT and Projection |
| Hua Zhou | INSERT and Submission |
| Tianrui Shang | DELETE and Testing |

## Build and test

Follow the [testing handoff](TESTING.md) to build MiniRel from source. Run the required course cases with `./qutest 1 5 7`, or run `./qutest` for all 12 supplied query files.
