# Explicit MOLS Lower Bounds at Eight Orders (`N(1255) >= 23`)

Explicit, self-contained constructions and full cell-by-cell orthogonality verifications of mutually orthogonal Latin squares (MOLS) at eight finite orders:

- `N(508) >= 12` (located baseline `7`, `+5`, plane order `q = 27`)
- `N(558) >= 9` (located baseline `7`, `+2`, plane order `q = 32`)
- `N(651) >= 15` (located baseline `7`, `+8`, plane order `q = 32`)
- `N(745) >= 17` (located baseline `15`, `+2`, plane order `q = 32`)
- `N(869) >= 23` (located baseline `15`, `+8`, plane order `q = 32`)
- `N(931) >= 25` (located baseline `18`, `+7`, plane order `q = 32`)
- `N(949) >= 14` (located baseline `12`, `+2`, plane order `q = 49`)
- `N(1255) >= 23` (located baseline `8`, `+15`, plane order `q = 43`)

Every bound improves the best lower bounds we located as of 30 December 2026 relative to the 2007 *Handbook of Combinatorial Designs* Table III.3.87 plus later published updates (Dinitz, Miller et al. 2024, Rosin 2026, de Messieres 2026, Gupta 2026, Jamarlli 2026, truth-mines 2026). All 237,922 lines and 1,240 square pairs across the eight orders (1,079,743,882 ordered pairs in total) pass standalone integer-arithmetic verification with zero shared geometry code.

> **Method Attribution and Scope:** No new construction method is claimed. The underlying method is known: Bose-Shrikhande-Parker pairwise balanced design (PBD) filling of point subsets in Desarguesian projective planes `PG(2, q)`, using monomial-orbit selections as described by Rosin (`arXiv:2611.16299`, Section 15) and applied in the same general way by de Messieres (`Zenodo 25495888`, which already covered five earlier hits from our scan). The contribution here consists solely of the eight explicit verified point sets, their PBD decompositions, and full orthogonality checks. Because Table III.3.87 above order 500 has had limited systematic updating since 2007, large gains such as `+15` at `n = 1255` should be read in that context, and historical priority remains provisional against unindexed or unpublished work.

![Verified MOLS lower bounds across the eight orders](figures/diagnostic.png)

## Summary and Comparison Table

Each baseline reflects the 2007 Handbook Table III.3.87 plus later published updates (Dinitz, Miller et al. 2024, Rosin 2026, de Messieres 2026, Gupta 2026, Jamarlli 2026, truth-mines 2026).

| Order `n` | Handbook 2007 (Table III.3.87) | Jamarlli 2026 / truth-mines 2026 | de Messieres / Gupta 2026 | Located baseline | Verified `k` | Gain | Plane `q` | Pairs `C(k,2)` | Ordered pairs checked |
|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| `508` | 7 | 7 / not listed | not listed / not listed | 7 | **12** | +5 | 27 | 66 | 17,032,224 |
| `558` | 7 | 7 / not listed | not listed / not listed | 7 | **9** | +2 | 32 | 36 | 11,209,104 |
| `651` | 7 | 7 / not listed | not listed / not listed | 7 | **15** | +8 | 32 | 105 | 44,499,105 |
| `745` | 15 | 15 / not listed | not listed / not listed | 15 | **17** | +2 | 32 | 136 | 75,483,400 |
| `869` | 15 | 15 / not listed | not listed / not listed | 15 | **23** | +8 | 32 | 253 | 191,055,733 |
| `931` | 18 | 18 / not listed | not listed / not listed | 18 | **25** | +7 | 32 | 300 | 260,028,300 |
| `949` | 12 | 12 / not listed | not listed / not listed | 12 | **14** | +2 | 49 | 91 | 81,954,691 |
| `1255` | 8 | 8 / not listed | not listed / not listed | 8 | **23** | +15 | 43 | 253 | 398,481,325 |
| **Total** | | | | | | | | **1,240** | **1,079,743,882** |

## Literature and Direct Zenodo Check (30 December 2026)

- **Direct Zenodo file check:** On 30 December 2026, the complete tables of **de Messieres** (`Zenodo 25495888`, latest version of concept `25349239`, all 42 rows of `zenodo-mols-42-orders/results.csv`) and **Gupta** (`Zenodo 25544198`, latest version of concept `25544197`, all 32 orders in `mols_30_orders_Gupta_2026.pdf`) were downloaded and checked directly. Five earlier hits from our scan (`(424, 11)`, `(807, 21)`, `(1177, 21)`, `(1261, 23)`, `(1441, 24)`) matched de Messieres and were excluded (their recipes remain in `recipes/prior_reproductions.txt` purely as reproductions). Across the eight retained orders, there is **zero overlap** with either deposit.
- **Public GitHub repositories:** Checked against **`Jamarlli/erdos-results`** (Problem #724, 29 December 2026, 119 improved orders from `566` to `9805` plus a full closure to `10000`, whose values at our eight orders are `7, 7, 7, 15, 15, 18, 12, 8`, identical to our baselines) and **`tomato414941/truth-mines`** (PRs 95, 206, and 250, December 2026, 33 orders: 10 orders below 500 plus 23 orders from `945` to `9585`, zero overlap).
- **Asymptotic interval deposit:** **`Zenodo 25574309` / `Hexagon 2612.07303v1`** (*Mutually orthogonal Latin squares at even orders in prescribed intervals*) is asymptotic and conditional on the Generalized Riemann Hypothesis (GRH), with no explicit finite orders; it does not produce explicit bounds for the even orders `508` or `558`.
- **Published tables and recursive screening:** Checked against Handbook Table III.3.87 (via SageMath `MOLS_handbook_data.py`), Dinitz's official Part III updates (last edited September 2019), Dukes and Ling (2014), Miller, Abel, Valkov, and Fraser (2024, Table 1 and Theorem 4), Abel, Janiszczak, and Staszewski (2024), and Rosin (`arXiv:2611.16299`, Table 1, orders 22 to 494). Standard recursive screening (MacNeish products, three-factor products, Miller et al. Constructions 1 through 6, Wilson truncations, and Brouwer separable designs) leaves all eight baselines unchanged.

See [`paper/MANUSCRIPT.md`](paper/MANUSCRIPT.md) for the full mathematical exposition, construction details (including the single exceptional block of size 13 at `n = 508`), PBD block histograms, and literature audit.

## Quick Verification

Requires a C++20 compiler (`clang++` or `g++`), Bash, and Python 3. No external libraries, SageMath, or network access are needed.

```sh
shasum -a 256 -c SHA256SUMS
bash verification/verify_all.sh
```

`verification/verify_all.sh` compiles `build.cpp`, `decode.cpp`, `verify.cpp`, and `search.cpp` with `-std=c++20 -O3 -Wall -Wextra -DNDEBUG`, confirms all runtime validation checks remain active under `-DNDEBUG`, runs the tight field control (`n = 9, k = 8`) plus 12 hostile negative controls (swapped entries, corrupted cells, duplicated square, Latin-preserving row transposition, truncated/oversized streams, and malformed `.pbd` inputs), deterministically rebuilds all eight `.pbd` witnesses from `recipes/eight_orders.txt` and verifies byte-for-byte identity with `data/witness/*.pbd`, and pipes the dense expansions through the standalone verifier `verify.cpp`. Pass `--include-reproductions` to also verify the five excluded de Messieres reproductions in `recipes/prior_reproductions.txt`.

To verify a single witness directly without using `build.cpp` or any finite-field arithmetic:

```sh
c++ -std=c++20 -O3 -Wall -Wextra -DNDEBUG verification/decode.cpp -o decode
c++ -std=c++20 -O3 -Wall -Wextra -DNDEBUG verification/verify.cpp -o verify
./decode data/witness/1255.pbd | ./verify /dev/stdin 1255 23
rm -f decode verify
```

## Repository Layout

- `paper/MANUSCRIPT.md`: Full technical report covering constructions, PBD decompositions, search parameters, verification methodology, and literature audit.
- `recipes/eight_orders.txt`: Compact deterministic parameter tuples `(n, baseline, k, q, e, A, X, Y, I, O, J, V)` for all eight orders.
- `recipes/prior_reproductions.txt`: The five excluded matches to de Messieres (`Zenodo 25495888`), kept solely for transparent reproduction.
- `data/witness/`: Explicit `.pbd` witnesses for the eight orders plus the `n = 9, k = 8` tight control (explicit local MOLS templates and global block point lists; no field arithmetic needed to decode).
- `data/bounds.txt`, `data/updates.csv`, `data/live.txt`: Baseline tables through order 2500.
- `data/dead_end_ledger.csv`: Complete scan totals across all 20 plane orders (`q = 11` to `64`) and 320 `(q, e)` parameter profiles (3,356,903,502 necklace representatives visited).
- `verification/`: C++20 field arithmetic (`field.hpp`), recipe-to-PBD builder (`build.cpp`), runtime-checked PBD decoder (`decode.cpp`), standalone dense verifier (`verify.cpp`), orbit search (`search.cpp`), recursive baseline screen (`screen.py`), hostile negative-control suite (`edge_tests.py`), and end-to-end verification script (`verify_all.sh`).
- `figures/diagnostic.png`: Summary plot of the eight verified lower bounds against located baselines.
- `SHA256SUMS`: SHA-256 manifest covering all tracked repository files.

## License

Released under the [MIT License](LICENSE).
