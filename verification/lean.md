# Scope of the Lean companion

**v1.2 scope.** The Lean files and their package version are unchanged. The new analytic estimate and global lower bound for independent domination are outside the Lean development. The latter uses three integer programs described in Section 4.2. The run mentioned below concerns an earlier commit.

GitHub Actions run #1 at commit 1241b4f passed the reproduction job and all three Lean targets. The v1.1 paper and documentation reflect this result. This historical run does not cover v1.2. The Lean sources and witness data remain unchanged. The scope of each target is given below.

| Target | Checked result | Boundary |
| --- | --- | --- |
| [Finite](../Finite.lean) | One witness theorem and one existential bound per board, plus the half-turn check at 26 | No minimality claim |
| [Local](../Local.lean) | Evaluation of the mask algorithm on the 22-point witness | Its mathematical reduction is given below in prose |
| [Counting](../Counting.lean) | A finite weighted double count for natural numbers | The hypotheses and the analytic estimates in Sections 2 and 3 remain separate obligations |

## Running the checks

From the repository root with Node.js and Lean 4.19.0 available, run

~~~sh
node verification/sync.mjs
node verification/verify.mjs
lake build Finite
lake build Local
lake build Counting
~~~

The toolchain is pinned in [lean-toolchain](../lean-toolchain). The default Lake build includes only the finite certificates and their definitions. Local builds a native module and may take longer. The [workflow](../.github/workflows/verify.yml) also runs two C++17 checks. Include the hidden .github directory at repository root for the workflow to run. After an intentional change to the coordinates, regenerate Finite.lean with `node verification/sync.mjs --write` and inspect the diff.

## Meaning and trust

[Geometry.lean](../Geometry.lean) uses positive integer coordinates and the two sums of the determinant. A certificate specifies the exact cardinality of a duplicate-free list, its bounds, the absence of a collinear triple of distinct members, and a secant through each omitted site. The soundness lemma relates an executable checker to this proposition. The maximality lemma shows that adjoining any omitted site violates independence. At size 26 the target is an explicit example with 22 members.

The finite calculations use `native_decide`. This trusts Lean's native evaluation mechanism and compiler in addition to the kernel. Inspect the printed axiom dependencies, including the reduction axiom where applicable. The source synchronizer checks that the displayed sizes, the main half-set and its rotation, the C++ reference set and the generated witnesses agree. A reasoning error in the search heuristic cannot certify a false witness by itself.

## A second check of the local exclusion

Fix an 18-point subset C of the reference solution. Delete from the grid every point on a secant of C to obtain H. An independent extension can only add points from H. Relax independence after this restriction. Adding sites cannot destroy domination, so any dominating extension by at most three such sites can be padded to three distinct sites when |H| ≥ 3. All tested cores have at least 22 available sites.

For each q in H, let L(q,a) be the grid line through q and a. Let A(q) be the union of L(q,c) over c in C. It includes q. Fix two distinct sites x and y in H. Start with all candidates z in H except x and y.

* Skip q if x or y lies in A(q), or if q lies on the line xy. It is already covered.
* Otherwise intersect the candidates with A(q) ∪ L(q,x) ∪ L(q,y). These are exactly the ways z can cover q, either by occupying it or through a line to C, x or y. In this branch q differs from both x and y.

An empty intersection excludes this pair. This argument uses the distinctness of z from x and y. Allowing either endpoint again would produce spurious completions. If every pair is excluded for every core, any independent dominating set of size at most 21 shares at most 17 members with the reference solution.

[LocalCheck.lean](../LocalCheck.lean) indexes the grid from zero in row order with y varying fastest. It computes line masks from determinants, recursively omits four members, checks the core count and bounds on |H|, and tests every pair. The Lean statement is the value of that computation. Its connection to the overlap theorem, including completeness of enumeration, is a human argument here.

[intersect26.cpp](intersect26.cpp) constructs lines by primitive steps, enumerates subsets by permutations, and first checks that a 19-point control obtained by deleting three sites admits a completion. Run in Bash or PowerShell from the root, using the .exe suffix on Windows.

~~~sh
g++ -std=c++17 -O3 verification/intersect26.cpp -o intersect26
node -e "for (const p of require('./verification/cases.json')[26]) console.log(...p)" | ./intersect26
~~~

The reference run returned `cores=7315 holes=22..143 pairs=30684462 survivors=0`. The original [local26.cpp](local26.cpp) instead enumerates admissible extensions with independence pruning.

## Analytic scope

Counting.weightedBound has three accounting assumptions and a residual bound. Each grid site's weight is met by residual and line payments. Endpoint charges pay at least twice the total of each line's payments. Each selected point has charge at most B. For s selected points and residual sum at most Ms, the resulting inequality is 2W ≤ 2Ms + sB. The source uses natural numbers. Neither the real-valued weight, the chord integral, the uniform discretization bounds, the primitive-direction asymptotic nor Theorem 1 as a whole has been formalized here.
