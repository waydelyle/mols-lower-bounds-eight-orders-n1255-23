#!/usr/bin/env python3
"""Screen standard recursive MOLS constructions against the baseline table."""
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
B = list(map(int, (ROOT / "data" / "live.txt").read_text().split()))
B[0] = B[1] = 10000

targets = {}
for line in (ROOT / "recipes" / "eight_orders.txt").read_text().splitlines():
    line = line.strip()
    if not line or line.startswith("#"):
        continue
    parts = list(map(int, line.split()))
    targets[parts[0]] = parts[2]

for n in range(2, max(targets) + 1):
    base = B[n]
    best = base
    reason = "table"

    def note(nk, desc):
        global best, reason
        if nk > best:
            best, reason = nk, desc

    for q in range(2, n):
        if B[q] <= base:
            continue
        if n % q == 0:
            note(min(B[q], B[n // q]), ("product", q, n // q))
            for a in range(2, q + 1):
                if (n // q) % a == 0 and a <= (n // q) // a <= q:
                    note(min(B[q], B[a] + 1, B[(n // q) // a]), ("three factors", a, (n // q) // a, q))
        for m in range(max(2, n // q - 3), n // q + 1):
            u = n - q * m
            joint = min(B[m], B[m + 1])
            triple = min(joint, B[m + 2])
            if u <= q:
                note(min(B[q] - 1, B[u], joint), ("C1", q, m, u))
                note(min(B[q] - u, joint, B[m + u]), ("C3", q, m, u))
                if B[q] == q - 1:
                    note(min(B[q] - u, triple), ("C6", q, m, u))
            if triple > base:
                for s in range(max(0, u - q), min(q, u) + 1):
                    r = u - s
                    note(min(B[q] - 2, triple, B[r], B[s]), ("C2", q, m, r, s))
                    if 1 <= s < q:
                        note(min(B[q] - r - 1, triple, B[s], max(B[m + r], B[m + r + 1])), ("C4", q, m, r, s))
            v = min(B[q] - 3, *B[m + 1 : m + 4])
            if v > base:
                for s in range(min(q, u + 1)):
                    for r in range(max(0, u - s - q + 1), min(s, u - s) + 1):
                        t = u - r - s
                        if (q - r - 1) * (q - s) < t:
                            note(min(v, B[r], B[s], B[t]), ("C5", q, m, r, s, t))
    B[n] = best
    if n in targets:
        print(f"n={n} baseline={base} verified={targets[n]} screened={best} source={reason}")
