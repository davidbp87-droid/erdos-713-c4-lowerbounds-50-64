# Erdős Problem #713 — explicit C4-free graphs, ex(n;C4) lower bounds for n=50..64

**Finite partial result only.** This does not solve Erdős Problem #713
($500 prize), is not a complete solution, and is not prize-eligible.
Both parts of #713 were reportedly refuted by others in December 2026
(Erdős Problem a Day submission 33v6sg, VERIFIED 2026-12-27, reporting
kernel-checked Lean disproofs by others; Kang–Wang–Zhao,
arXiv:2612.24129 and Hexagon 2612.04865). No complete claim is made or
duplicated here.

## Problem statement (nondegenerate form)

For every bipartite graph G with at least two edges, do there exist
α ∈ [1,2) and c > 0 such that ex(n;G) ~ c·n^α, where ex(n;G) is the
maximum number of edges in an n-vertex graph with no copy of G as a
subgraph? If so, must α be rational? Closing #713 completely would
require proving or disproving both parts; that is not attempted here.

## Finite result

C4 is bipartite. We give explicit C4-free graphs (edge lists in
`graphs/`) proving the following lower bounds on ex(n;C4):

| n | ex(n;C4) ≥ | OEIS A006855 upper bound |
|---|---|---|
| 50 | 179 | 186 |
| 51 | 185 | 191 |
| 52 | 191 | 196 |
| 53 | 197 | 201 |
| 54 | 204 | 207 |
| 55 | 210 | 213 |
| 56 | 217 | 220 |
| 57 | 224 | 226 |
| 58 | 226 | 231 |
| 59 | 228 | 236 |
| 60 | 230 | 241 |
| 61 | 235 | 248 |
| 62 | 242 | 254 |
| 63 | 246 | 260 |
| 64 | 254 | 267 |

Upper bounds are quoted from OEIS A006855 (Max Alekseyev, 15 Dec 2026
comment); they are not reproved here. No exact value and no optimality
is claimed for any n.

## Novelty check (2026-12-28, before computing and before publishing)

- OEIS A006855 read directly, including b-file and Links: exact values
  end at a(40)=127 (b-file last line `40 127`); lower bounds listed end
  at a(49) ≥ 174 (Brendan McKay, 2022); upper bounds listed to n=64.
  No lower-bound table for n=50..64 is listed there.
- Brendan McKay's extremal-graphs page (last modified 2026-10-09):
  C4 table exact to n=40, lower bounds to n=49 (≥174), nothing beyond.
- Zenodo API: `"Erdos 713"` 0 hits, `"A006855"` 0 hits. DataCite query
  for A006855 returned no record.
- Erdős Problem a Day #713 submissions located: 33v6sg (complete
  refutation report by others, VERIFIED 2026-12-27) and 9bm5rd
  (K_{2,s} gluing partial, VERIFIED); none giving ex(n;C4) lower-bound
  graphs for n=50..64.
- teorth/erdosproblems issue search for 713/C4: only an unrelated PR.
- Web searches for exact ex(41;C4) and C4-free lower bounds at n=50+
  located no such table. This is a negative search, not a priority
  proof; some values (e.g. polarity-graph deletions) are standard
  constructions, and better graphs may exist in the literature.

## Method

Seeds: polarity graph of PG(2,7) (57 vertices, 224 edges; vertex
deletions for n<57, isolated vertices added for n>57) and polarity
graph of PG(2,8) (73 vertices, 324 edges; deletion of the 9 absolute
points gives n=64, 252 edges). `polarity.py` constructs both.
Improvement: focused simulated annealing at fixed edge count
minimising the number of C4 subgraphs (`search_sa.c`, run with
`nice -n 10`), plus best vertex deletions from larger found graphs
(n=59,60,61). Also attempted and not decided within budget:
exact ex(41;C4) ∈ [132,133] (Kissat SAT 900 s and CP-SAT 600 s, both
UNKNOWN; local search best 4 C4s at 133 edges) and ex(38;C6) ≥ 99
(local search best 2 C6s at 99 edges). No claim is made for those.

## Verification

- `verify.py`: common-neighbour criterion (C4 iff some pair has ≥2
  common neighbours), plus 5 negative controls (synthetic C4,
  duplicate edge, loop, out-of-range vertex, forced C4), all rejected.
- `verify2.py`: independent second implementation enumerating all
  4-vertex subsets and their 3 possible 4-cycles; 0 C4 subgraphs.
- `./run.sh` runs both. Clean-copy test: PASS (see SUBMISSION.md).
- `SHA256SUMS` covers all package files.
