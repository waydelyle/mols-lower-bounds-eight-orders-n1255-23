# Explicit Mutually Orthogonal Latin Squares Improving Located Lower Bounds at Eight Orders

**Author:** Wayde Lyle, Independent (Isle of Man)  
**Date:** 30 December 2026

## Abstract

We present explicit, independently verified constructions of mutually orthogonal Latin squares (MOLS) at eight finite orders:

- `N(508) >= 12` (located baseline `7`, `+5`),
- `N(558) >= 9` (located baseline `7`, `+2`),
- `N(651) >= 15` (located baseline `7`, `+8`),
- `N(745) >= 17` (located baseline `15`, `+2`),
- `N(869) >= 23` (located baseline `15`, `+8`),
- `N(931) >= 25` (located baseline `18`, `+7`),
- `N(949) >= 14` (located baseline `12`, `+2`),
- `N(1255) >= 23` (located baseline `8`, `+15`).

Each construction improves the best lower bounds we located as of 30 December 2026 relative to the 2007 *Handbook of Combinatorial Designs* Table III.3.87 plus later published updates (Dinitz, Miller et al. 2024, Rosin 2026, de Messieres 2026, Gupta 2026, Jamarlli 2026, truth-mines 2026).

No new construction method is claimed. All eight constructions use a known technique: Bose-Shrikhande-Parker pairwise balanced design (PBD) filling of monomial-orbit point subsets inside Desarguesian projective planes `PG(2, q)`, following Rosin (`arXiv:2611.16299`, Section 15) and de Messieres (`Zenodo 25495888`, 21 December 2026). Our contribution consists strictly of the eight explicit verified point sets, their induced PBD decompositions, and full dense cell-by-cell verification covering 237,922 lines, 1,240 unordered square pairs, and 1,079,743,882 ordered symbol pairs.

---

## 1. Main Results and Baseline Comparison

Let `N(n)` denote the maximum number of mutually orthogonal Latin squares of order `n`. For each order below, we list the 2007 *Handbook of Combinatorial Designs* Table III.3.87 value, the baseline coverage across recent 2026 public tables and repositories, our verified MOLS count `k`, the ambient projective plane order `q`, the exponent `e`, the induced PBD block-size histogram, and the exact verification counts.

### Table 1: Eight Verified MOLS Lower Bounds vs. Located Baselines (30 December 2026)

| Order `n` | Handbook 2007 | Jamarlli 2026 | truth-mines 2026 | de Messieres / Gupta 2026 | Located baseline | Verified `k` | Gain | Plane `q` | Exp `e` | Lines checked | Pairs `C(k,2)` | Ordered pairs checked |
|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| 508 | 7 | 7 | not listed | not listed / not listed | 7 | **12** | +5 | 27 | 3 | 12,192 | 66 | 17,032,224 |
| 558 | 7 | 7 | not listed | not listed / not listed | 7 | **9** | +2 | 32 | 2 | 10,044 | 36 | 11,209,104 |
| 651 | 7 | 7 | not listed | not listed / not listed | 7 | **15** | +8 | 32 | 6 | 19,530 | 105 | 44,499,105 |
| 745 | 15 | 15 | not listed | not listed / not listed | 15 | **17** | +2 | 32 | 2 | 25,330 | 136 | 75,483,400 |
| 869 | 15 | 15 | not listed | not listed / not listed | 15 | **23** | +8 | 32 | 6 | 39,974 | 253 | 191,055,733 |
| 931 | 18 | 18 | not listed | not listed / not listed | 18 | **25** | +7 | 32 | 2 | 46,550 | 300 | 260,028,300 |
| 949 | 12 | 12 | not listed | not listed / not listed | 12 | **14** | +2 | 49 | 4 | 26,572 | 91 | 81,954,691 |
| 1255 | 8 | 8 | not listed | not listed / not listed | 8 | **23** | +15 | 43 | 8 | 57,730 | 253 | 398,481,325 |
| **Total** | | | | | | | | | | **237,922** | **1,240** | **1,079,743,882** |

### Table 2: Induced PBD Block-Size Histograms and Recipes

Each PBD satisfies the exact pair-coverage identity `C(n, 2) = sum_s c_s * C(s, 2)`, and every block size `s` is a prime power.

| Order `n` | `k` | `q` | `e` | `g` | Block-size histogram (`size x multiplicity`) | Filling mode |
|---:|---:|---:|---:|---:|---|---|
| 508 | 12 | 27 | 3 | 6 | `13x1, 16x169, 19x520, 25x65` | Standard idempotent + 1 exceptional block (`s = 13`) |
| 558 | 9 | 32 | 2 | 2 | `11x93, 16x93, 17x465, 19x372, 27x31, 31x3` | Standard idempotent (`min s = 11 = k + 2`) |
| 651 | 15 | 32 | 6 | 2 | `17x155, 19x558, 23x217, 25x93, 27x31, 31x3` | Standard idempotent (`min s = 17 = k + 2`) |
| 745 | 17 | 32 | 2 | 2 | `19x155, 23x651, 25x31, 27x217, 31x1` | Standard idempotent (`min s = 19 = k + 2`) |
| 869 | 23 | 32 | 6 | 2 | `25x341, 27x341, 29x310, 31x63` | Standard idempotent (`min s = 25 = k + 2`) |
| 931 | 25 | 32 | 2 | 2 | `27x217, 29x558, 31x280` | Standard idempotent (`min s = 27 = k + 2`) |
| 949 | 14 | 49 | 4 | 9 | `16x864, 19x672, 23x864, 25x36, 37x1, 49x1` | Standard idempotent (`min s = 16 = k + 2`) |
| 1255 | 23 | 43 | 8 | 3 | `25x336, 29x864, 31x336, 32x336, 37x1, 43x13` | Standard idempotent (`min s = 25 = k + 2`) |

For example, at `n = 1255`:
`336*C(25,2) + 864*C(29,2) + 336*C(31,2) + 336*C(32,2) + 1*C(37,2) + 13*C(43,2) = 100,800 + 350,784 + 156,240 + 166,656 + 666 + 11,739 = 786,885 = C(1255, 2)`.

---

## 2. Construction Method and Proper Attribution

The construction method is completely standard and is credited to prior work:

1. **Bose, Shrikhande, and Parker (1960):** Pairwise balanced design (PBD) filling of point subsets of projective planes `PG(2, q)` to obtain MOLS.
2. **Rosin (`arXiv:2611.16299`, November 2026, Section 15):** Monomial-orbit point selections in `PG(2, q)` invariant under a diagonal collineation `(x, y) -> (g x, g^e y)`.
3. **de Messieres (`Zenodo 25495888`, 21 December 2026):** Application of the same general projective-plane PBD search approach across finite orders (which already covered five earlier hits from our scan, as detailed in Section 4).

We claim no methodological innovation; we report only the eight explicit verified parameter tuples and their full orthogonality checks.

### 2.1 Monomial-Orbit Point Selection in `PG(2, q)`

Let `q = p^d` be a prime power, `m = q - 1`, and let `g` be the first primitive element of `GF(q)` under the integer labeling where base-`p` digits encode polynomial coefficients in ascending degree. For the four ambient planes used in the eight results:

- `q = 27 = 3^3`: `theta^3 = theta + 1` over `GF(3)` (`g = 6`),
- `q = 32 = 2^5`: `theta^5 = theta^2 + 1` over `GF(2)` (`g = 2`),
- `q = 43`: prime field `GF(43)` (`g = 3`),
- `q = 49 = 7^2`: `theta^2 = -1` (equivalently `theta^2 = 6`) over `GF(7)` (`g = 9`).

(For the excluded reproduction at `n = 424`, `q = 25 = 5^2` uses `theta^2 = 3` over `GF(5)`.)

Each row of `recipes/eight_orders.txt` specifies twelve decimal integers:
`n  baseline  k  q  e  A  X  Y  I  O  J  V`.
All bit masks (`A`, `Y`, `I`) use bit 0 as least significant. Under the diagonal collineation `diag(g, g^e, 1)` acting on `PG(2, q)`:

- **Interior affine points `(x, y)` with `x != 0, y != 0`:** keep `(x, y)` if bit `(log_g(y) - e * log_g(x)) mod m` is set in `A`. This selects a union of orbits of size `m` under `(x, y) -> (g x, g^e y)`.
- **Nonzero horizontal axis `(x, 0)` with `x != 0`:** keep all `m` points if `X = 1`, else none.
- **Nonzero vertical axis `(0, y)` with `y != 0`:** keep `(0, y)` if bit `log_g(y) mod gcd(e, m)` is set in `Y`.
- **Points at infinity of nonzero slope `a != 0`:** keep slope `a` if bit `log_g(a) mod gcd(e - 1, m)` is set in `I`.
- **Fixed points:** keep the origin `(0, 0)` if `O = 1`, horizontal infinity (slope `0`) if `J = 1`, and vertical infinity if `V = 1`.

### 2.2 Induced PBD and Standard Idempotent Filling

Because `PG(2, q)` is a Steiner system `S(2, q + 1, q^2 + q + 1)`, intersecting any point subset `S` of size `n` with all `q^2 + q + 1` projective lines and discarding intersections of size at most 1 yields a `PBD(n, K, 1)` in which every unordered pair of distinct points of `S` lies in a unique block.

When every block has prime-power size `s >= k + 2`:

1. Set the global diagonal entry `L_a(u, u) = u` for every square `a in {0, ..., k - 1}` and every `u in {0, ..., n - 1}`.
2. On each block `B` of prime-power size `s`, identify `B` with `GF(s)` and choose `k` distinct field elements `t_0, ..., t_{k-1} in GF(s) \ {0, 1}` (specifically, integer labels `2, 3, ..., k + 1` in `GF(s)`). Fill each off-diagonal position `(u, v)` (`u != v`) of `B x B` with
   `L_a(u, v) = (1 - t_a) u + t_a v` in `GF(s)`.

Since `1 - t_a != 0` and `t_a != 0`, each local square is Latin and idempotent (`L_a(u, u) = u`), so off-diagonal entries on `B` partition `B \ {u}` in every row and column. For distinct `a != b`, the `2 x 2` determinant `(1 - t_a) t_b - t_a (1 - t_b) = t_b - t_a != 0` in `GF(s)`, so the superposition `(L_a, L_b)` is a bijection on `B x B` with equal pairs `(u, u)` occurring exclusively on the diagonal. Because every unordered pair `{u, v}` (`u != v`) lies in a unique block `B`, every unequal ordered pair `(x, y)` occurs in exactly one cell globally, and every equal pair `(x, x)` occurs on the global diagonal.

### 2.3 Exceptional Block Filling at `n = 508`

At `n = 508` (`q = 27, e = 3`), the induced PBD has block histogram `13x1, 16x169, 19x520, 25x65`. Standard idempotent filling achieves `k = 11` (limited by `13 - 2 = 11`). Because there is only a single block `E` of size `13` (and all other blocks have prime-power size `>= 16 >= 14`), we apply the standard clear-set / non-idempotent filling on `E`:

- On the entire `13 x 13` subarray `E x E` (including its diagonal), set `L_a(u, v) = u + t_a v` in `GF(13)` for all `12` nonzero elements `t_a in GF(13)^*` (`t_a = a + 1` for `a = 0, ..., 11`).

Every local square is Latin on `E`, every pair `(L_a, L_b)` has determinant `t_b - t_a != 0` and therefore produces every ordered pair in `E x E` exactly once (with equal pairs `(u, u)` appearing at local cell `(u, 0)`), and every non-exceptional block intersects `E` in at most one point, supplying only symbols outside `E` in its off-diagonal entries. This yields `k = 12` MOLS of order `508`. (The same rule extends to pairwise-disjoint exceptional blocks, as in the excluded `1441` reproduction with 8 disjoint blocks of size 25, or a star of exceptional blocks meeting at one shared label `0`.)

### 2.4 Why Standard Recursive Constructions Miss These Orders

In `PG(2, 32)` (`q = 32` even), exponents `e = 2` (Frobenius translation ovals) and `e = 6` (Segre hyperovals) interact cleanly with line intersections; for example, at `n = 931 = 49 * 19` (where MacNeish gives `min(48, 18) = 18`), deleting two axes and two orbits leaves block sizes strictly in `{27, 29, 31}`, avoiding the non-prime-powers `28` and `30` that bottleneck truncated transversal-design recursions.

At `n = 1255`, standard factorizations and Wilson-type decompositions stall on weak ingredients (`5 * 251` gives `4`, `31 * 40 + 15` gives `4`, `37 * 33 + 34` gives `4`, `29 * 43 + 8` gives `5`, `25 * 50 + 5` gives `4`; even a relaxed Brouwer separable design `1255 = 22 * 57 + 1` stops at `22`). At `n = 949`, Brouwer's separable design `949 = 16 * 57 + 37` requires a transversal design on `16 + 7 + 1 = 24` points per group, where the known bound is `N(24) >= 7`, failing to reach `14`.

---

## 3. Search Parameters and Verification Protocol

### 3.1 Orbit Search Summary

The search program `verification/search.cpp` enumerates cyclic binary necklaces of coefficient masks `A` across 20 prime-power plane orders `q in [11, 64]` and 320 `(q, e)` combinations (`2 <= e <= floor(q/2)`), visiting `3,356,903,502` necklace representatives and `35,679,384` eligible selections across `345` distinct orders (`n <= 2500`, block sizes in `{0, 1}` or prime powers `>= 8`). Complete per-profile scan totals are recorded in `data/dead_end_ledger.csv`. Because coefficient periods and boundary periods are restricted for larger `q`, zero hits in the ledger imply no global nonexistence claim.

### 3.2 Explicit Witness Format and Standalone Verification

To decouple verification completely from finite-field arithmetic and projective geometry, each witness is stored in `data/witness/<n>.pbd` as an explicit list of local `k x s x s` symbol tables (one per distinct block size `s`) followed by explicit global point lists for every block.

1. **`verification/build.cpp`** deterministically reconstructs each `.pbd` file from `recipes/eight_orders.txt`. All array bounds and field invariants are checked at runtime (with `logg[0]` initialized cleanly to `-1` in `verification/field.hpp`).
2. **`verification/decode.cpp`** parses a `.pbd` file using explicit runtime checks (no `assert(...)`, so checks remain fully active when compiled with `-DNDEBUG`), verifies exact `PBD(n, K, 1)` pair coverage, label bounds, exceptional-block disjoint/star overlap, and EOF, and streams the dense `k` squares of order `n` (ASCII header `"n k\n"` followed by `k * n^2` little-endian 16-bit unsigned integers).
3. **`verification/verify.cpp`** shares zero code or headers with the builder or decoder and performs no field or geometry arithmetic. It validates the exact header, exact byte length (rejecting truncation and trailing bytes), strict alphabet range `0 <= v < n`, every row and column of every square (`2 * k * n` lines), and every unordered pair of distinct squares (`C(k, 2)` pairs, `n^2 * C(k, 2)` ordered symbol pairs) via exact pair-occurrence tracking.

In addition to verifying all eight orders (237,922 lines, 1,240 pairs, 1,079,743,882 ordered pairs), `verification/verify_all.sh` verifies the tight field control `N(9) >= 8` and executes 12 hostile negative controls (`verification/edge_tests.py`): header mismatch, truncated payload, trailing byte, out-of-range symbol, corrupted cell (row Latin failure), swapped entries (column Latin failure), duplicated square (orthogonality failure), Latin-preserving row transposition in square 0 (orthogonality failure), plus 4 malformed `.pbd` inputs confirming that `decode.cpp` runtime checks remain active under `-DNDEBUG`.

---

## 4. Literature Audit and Direct Zenodo Check (30 December 2026)

Priority comparisons are against the strongest explicit lower bound we located per order as of 30 December 2026. The baseline combines the 2007 Handbook Table III.3.87 plus later published updates (Dinitz, Miller et al. 2024, Rosin 2026, de Messieres 2026, Gupta 2026, Jamarlli 2026, truth-mines 2026):

1. **Handbook Table III.3.87 (2007) and Dinitz updates:** Abel, Colbourn, and Dinitz, *Handbook of Combinatorial Designs*, 2nd ed. (2007), Part III, Table III.3.87 (via SageMath `MOLS_handbook_data.py`), together with Dinitz's official Part III updates (`https://site.uvm.edu/jdinitz/?page_id=389`, last edited September 2019).
2. **Published journal and arXiv tables (2014 to 2026):**
   - Dukes and Ling (2014), `arXiv:1401.1466` (Table 1);
   - Janiszczak and Staszewski (2019), `arXiv:1812.06886`;
   - Miller, Abel, Valkov, and Fraser (2024), *Symmetry* 16(12), 1678 (`doi:10.3390/sym16121678`, Table 1 and Theorem 4 covering 18 orders in `500 < n < 1000`, none overlapping our eight orders);
   - Abel, Janiszczak, and Staszewski (2024), `arXiv:2412.00480`;
   - Rosin (November 2026), `arXiv:2611.16299` (Table 1 and Section 15; orders 22 to 494 only) and `Constructive-Codes/MOLS` / `innov8ion/mols-lower-bounds`.
3. **Direct Zenodo file check (30 December 2026):**
   - **de Messieres** (`https://zenodo.org/records/25495888`, 21 December 2026, v2, latest of concept `25349239`): directly downloaded and inspected all 42 rows of `zenodo-mols-42-orders/results.csv`. Five earlier search hits at orders `424` (`k = 11`), `807` (`k = 21`), `1177` (`k = 21`), `1261` (`k = 23`), and `1441` (`k = 24`) matched de Messieres and were excluded (retained in `recipes/prior_reproductions.txt` as reproductions). All eight retained orders have **zero overlap** with de Messieres.
   - **Gupta** (`https://zenodo.org/records/25544198`, 22 December 2026, latest of concept `25544197`): directly downloaded and inspected all 32 orders in `mols_30_orders_Gupta_2026.pdf` (30 bounds plus 2 older consequences, all even orders). All eight retained orders have **zero overlap** with Gupta.
   - **Zenodo `25574309` / Hexagon `2612.07303v1`** (*Mutually orthogonal Latin squares at even orders in prescribed intervals*): verified to be asymptotic and conditional on the Generalized Riemann Hypothesis (GRH), with no explicit finite orders; it does not yield explicit bounds at the even orders `508` or `558`.
4. **Public GitHub repositories (December 2026):**
   - **`Jamarlli/erdos-results`** (`https://github.com/Jamarlli/erdos-results`, Problem #724, 29 December 2026): reports 119 improved orders from `566` to `9805` together with an independent recursive closure of the MOLS table up to `10000`. Its table values at our eight orders are `7, 7, 7, 15, 15, 18, 12, 8`, identical to our baselines.
   - **`tomato414941/truth-mines`** (`https://github.com/tomato414941/truth-mines`, PRs 95, 206, and 250, December 2026): covers 33 orders (10 orders below 500, plus 23 orders from `945` to `9585`, including `7377` and `8337`), with zero overlap on our eight orders.
   - **`davidbp87-droid/erdos-724-mols-478`** (order `478`, incorporated in `data/bounds.txt`).
5. **Recursive baseline screening:** Running `verification/screen.py` (MacNeish products, three-factor products, Miller et al. Constructions 1 through 6) plus extended SageMath-style recursive closures (Wilson truncations and Brouwer separable designs) on the merged table leaves all eight baselines unchanged.

### Limitations and Priority Caveat

Existence of the eight MOLS sets is mathematically proved by the explicit witnesses and exhaustive cell-by-cell verification. Historical priority, however, remains provisional: no single continuously maintained global MOLS register above order 500 existed as of 30 December 2026, journal tables published without exhaustive order lists (such as unlisted recursive consequences) or unindexed private tables cannot be ruled out by negative searches, and the smaller-margin bounds (`N(558) >= 9` and `N(949) >= 14`, each `+2`) are the most likely to be matched or surpassed by other recursive or PBD constructions. No claim of optimality is made at any order.

---

## 5. Reproducibility

All verification artifacts, recipes, explicit `.pbd` witnesses, scan ledgers, and C++20 verification source code are included in this repository. Running:

```sh
shasum -a 256 -c SHA256SUMS
bash verification/verify_all.sh
```

recompiles all C++20 programs with `-std=c++20 -O3 -Wall -Wextra -DNDEBUG`, verifies all 12 hostile negative controls, checks byte-for-byte agreement between rebuilt and shipped `.pbd` witnesses, and independently verifies all 237,922 lines, 1,240 square pairs, and 1,079,743,882 ordered pairs across the eight orders.
