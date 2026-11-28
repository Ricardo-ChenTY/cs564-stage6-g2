# CS 564 Stage 6 — MiniRel query operators

MiniRel runs selection, projection, insertion, and deletion on heap-file relations. `SELECT` projects matching records into a result relation. `INSERT` packs values at their catalog offsets, and `DELETE` removes matching records with a heap-file scan.

## Team responsibilities

| Team member | Responsibility |
| --- | --- |
| Tianyi Chen | SELECT and projection |
| Hua Zhou | DELETE and INSERT |
| Tianrui Shang | Testing |

## Build and test

From the repository root, run `make` to build `minirel`, `dbcreate`, and `dbdestroy`. The required course tests are `qu.1`, `qu.5`, and `qu.7`.

Use the [testing handoff](TESTING.md) for a clean build, expected results, and instructions for running a single query file or the full suite.
