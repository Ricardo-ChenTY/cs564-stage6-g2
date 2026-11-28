# Stage 6 testing handoff

Tianrui Shang owns testing. Start with selection and projection (`qu.1`), insertion (`qu.5`), and deletion (`qu.7`). These are the three required course cases. They use heap scans.

## Build a clean test copy

Run these commands from the repository root. The temporary directory keeps the logs and test databases together and lets the build regenerate the starter's checked-in parser objects. The build uses a C++ compiler, Make, Flex, and Bison. The `qutest` script uses `/bin/csh`.

```sh
git rev-parse --short HEAD
stage6_test_dir=$(mktemp -d)
git archive HEAD | tar -x -C "$stage6_test_dir"
cd "$stage6_test_dir"
make
./qutest 1 5 7 > required.log 2>&1
grep -E '^running test|^Number of records:' required.log
```

`qutest` creates and removes a directory named `testdb` for each case. Use a fresh directory as shown above. Each case loads its own fixtures from `data/`. The runner prints query output and leaves comparison to the tester. Inspect the full log for unexpected errors, missing queries, and incorrect values as well as row counts.

## Required results

The counts below correspond to the `Number of records:` lines in print order. The separate load messages report how many fixture rows were inserted.

| Case | Expected counts | Rows and columns to verify |
| --- | --- | --- |
| [qu.1](testqueries/qu.1) | 9, 9, 3, 12, 6, 0, 3, 6, 20 | The first projection matches the following print of `soaps`. The NBC projection prints `name, rating, network` in that order, including `Days of Our Lives, 7.02, NBC`. The empty selection prints zero rows. The second write to `ned` appends three NBC rows to the three CBS rows. |
| [qu.5](testqueries/qu.5) | 29, 31 | In catalog order `(starid, real_name, plays, soapid)`, the two new records are `(100, "Posey, Parker", "Tess", 6)` and `(101, "Bonarrigo, Laura", "Cassie", 3)`. The second INSERT supplies its fields out of order. |
| [qu.7](testqueries/qu.7) | 29, 27, 24, 0, 3 | The first four counts belong to `stars`. After the two name/role deletions, deleting `soapid = 1` removes three more rows. An unconditional delete empties the table. The last print belongs to `soaps` and contains only NBC rows, with IDs 0, 4, and 7. |

## Extended coverage

```sh
./qutest 2 3 4 6 8 9 10 11 12 13 14 > extended.log 2>&1
grep -E '^running test|^Number of records:|result tuples' extended.log
```

- `qu.2`, `qu.6`, and `qu.8` exercise additional selections, inserts, and deletes. The course has disabled index creation, including in cases whose comments mention indexes.
- `qu.3` and `qu.4` combine the default nested-loops join with selection and projection. The six joins in `qu.9` should produce 493, 541, 516, 523, 1221, and 1171 rows in order. `qu.10` exercises aliases and duplicate keys and should produce six rows.
- `qu.11` and `qu.12` join the 1K and 10K unique-key fixtures. Expect 1,000 and 10,000 output pairs respectively, with matching keys on both sides and each input key represented once.
- [qu.13](testqueries/qu.13) checks signed integer boundaries. Expect counts of 2, 3, and 1. Deleting values below the minimum signed integer preserves all three rows, and the final survivor has ID `2147483647`.
- [qu.14](testqueries/qu.14) checks full-width strings and small REAL literals. Expect counts of 2, 1, 0, 1, 2, and 1. The first projection displays `ABCD` and `ABCE`. Comparing for equality with `"ABCDE"` matches neither. Only ID 66 remains after deleting the row with score `0.0000004`.

## Inspect one case manually

From the same build directory, use a fresh database name for each query file. This keeps the database available for follow-up queries.

```sh
./dbcreate inspect5
./minirel inspect5 < testqueries/qu.5
./minirel inspect5 <<'SQL'
select starid, plays from stars where starid >= 100;
SQL
```

Expect `(100, "Tess")` and `(101, "Cassie")` after reopening the database. The supplied interpreter exits with status 1 at normal end of input. For a manual run, use the output and diagnostics to determine whether it passed.

For rejection checks, run the following against that same 31-row database. The missing column produces `bad catalog parameter`. The next three diagnostics are `duplicate attribute names`, `attribute type mismatch`, and `attributes must be from selected relation(s)`. The final print should still contain the original 31 records.

```sql
insert into stars (starid, soapid) values (105, 3);
insert into stars (starid, real_name, plays, plays) values (105, "Test", "A", "B");
select starid from stars where starid = "oops";
delete from stars where soaps.starid = 100;
print table stars;
```

When reporting a failure, include the commit, platform and compiler, query file or SQL statement, expected and observed rows, and the first unexpected diagnostic. If adding a case, use the next available `testqueries/qu.N` and record its expected output here.
