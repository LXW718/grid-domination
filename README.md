# A chord-weighted lower bound for geometric domination of square grids

[Read the paper (PDF)](paper/grid-domination.pdf) · [LaTeX](paper/grid-domination.tex) · [中文说明](README.zh-CN.md) · [Verification](#verification) · [History](history.md)

**Xingwu Liu, Mingxing Hu**

**Revised preprint v1.2 · 26 December 2026**

How few points suffice to cover every unselected site of a square grid by lines through two chosen points? In the independent version one chooses grid sites with no collinear triple. The resulting sets are precisely the inclusion-maximal no-three-in-line sets.

## Results and scope

- **Asymptotic lower bound.** Even when the chosen points may lie anywhere in the plane, the paper derives $D_n^*\ge(\pi/3)^{1/3}n^{2/3}-Cn^{1/3}$ for an absolute constant $C$. Sections 2–3 remove the previous logarithmic loss by bounding the error in a sum of reciprocal primitive lengths uniformly.
- **The 26 by 26 grid.** Section 4 gives $12\le I_{26}\le22$ for independent domination. An incidence inequality and an exhaustive integer check rule out size 11 without imposing symmetry or overlap with any reference set. The exact minimum remains open in this work.
- **Separate local result.** A smaller solution can share at most 17 sites with the displayed 22-point set. This check uses its 7,315 subsets of size 18. The [coordinates](verification/cases.json) for sizes 13–40 provide upper bounds only.
- **Verification limits.** The [Lean companion](verification/lean.md) still covers the finite witnesses, a local computation and discrete weighted counting. The analytic proof, the new lower bound and the local-to-overlap deduction are outside this formalization. This draft has not undergone independent peer review.

## Verification

Run from the repository root with Node.js 18+ and a C++17 compiler. The checks need no search for witnesses or optimization software.

**1. Check the tables, upper bounds and global lower bound.**

```sh
node verification/sync.mjs
node verification/verify.mjs
```

Expect `PASS: 28 boards` followed by the separate lower-bound check ending in `PASS: I_26 >= 12`. To run only that check use `node verification/lower26.mjs`. The [workflow](.github/workflows/verify.yml) invokes it through `verify.mjs`.

**Full audit.** Run `node verification/verify.mjs --audits` with Node.js 18+, g++ and Python 3. The existing GitHub Actions workflow enables this mode automatically via `GITHUB_ACTIONS=true`. To run the extra checks alone, use `node verification/audits.mjs`. Set `PYTHON` to the interpreter path if needed.

- [audit26.cpp](verification/audit26.cpp) reproduces all eight counts in Section 4.2.
- [pivot12.cpp](verification/pivot12.cpp) uses the bound on incident costs at one selected site. It enumerates directions by sweeping primitive steps and needs no prescribed corner. Its default run uses only the weight table. A separate positive control restricts the search to 11 known independent sites and relaxes the budget to their actual cost. Finding them tests the success branch and makes no claim about domination.
- [crosscheck12.py](verification/crosscheck12.py) walks lines in primitive steps to verify all 28 witnesses and the coverage histogram.

All three lower-bound programs rely on Lemma 5 and Table 1. The two C++ checks are independent implementations of the search.

**Reproducing the paper's counts alone.** The C++ audit groups lines by determinants and counts all affordable rooted sets through size 10 in fixed order. The JavaScript check uses primitive directions and additional pruning, so its call counts differ.

```sh
g++ -std=c++17 -O3 verification/audit26.cpp -o audit26
./audit26 < verification/weights26.txt
```

In Windows PowerShell use `Get-Content verification/weights26.txt | .\audit26.exe`. The expected counts for sizes 3–10 are `318188 10015980 45858468 47886448 11841980 670164 3600 0`. A set with several marked corners is counted once per corner.

**2. Reproduce the local exclusion** with a C++17 compiler.

```sh
g++ -std=c++17 -O3 verification/local26.cpp -o local26
./local26
```

Expected output: `cores checked = 7315; uncovered range = 22..143; no completion with at most 3 additions.` The reference coordinates are embedded in [local26.cpp](verification/local26.cpp). Compare them with the JSON entry for 26 or Section 4 of the paper.

**3. Optional discovery run.** [pairs.cpp](search/pairs.cpp) implements the heuristic search for the main example. It does not prove optimality. The supplied coordinates suffice to check the result even if a time-limited search stops early.

```sh
g++ -std=c++17 -O3 search/pairs.cpp -o pairs
./pairs 26 22 1 18 771
```

Arguments in this example specify grid size, target size, half-turn symmetry, time budget in seconds and seed. Each output line gives the grid size, symmetry code, target size, number of uncovered orbits, move count and coordinates. A zero in column four means success. The recorded run succeeded at move 2,066,798. Timing can vary. Other examples used a mixture of symmetric enumeration, cropping and local completion. Their final coordinates are provided for verification.

On Windows PowerShell, replace `./local26` and `./pairs` with `.\local26.exe` and `.\pairs.exe`.

## Build the paper

Use a TeX Live installation including newtx, TikZ and microtype. The figure and bibliography are in the source.

```sh
cd paper
pdflatex -no-shell-escape grid-domination.tex
pdflatex -no-shell-escape grid-domination.tex
```

## Review and provenance

This repository presents AI-assisted mathematical work. ChatGPT and Codex assisted with the construction, proof, software and writing. No claim of priority or endorsement is made. To report a problem, please identify the version and the relevant lemma or data entry. Especially welcome are checks of the uniform mesh error, the directional count and relevant earlier results. For the density see [Ilmavirta and Paternain, Eq. (32)](https://arxiv.org/pdf/1812.03515). The introduction distinguishes the unrestricted theorem from [recent claims for independent sets](https://rstation.ai/problems/no_three_in_line/papers/147). The comparisons use [Ganz, Proposition 7.3](https://hexagonmath.org/2612.07591v1) and [OEIS A277433](https://oeis.org/A277433).
