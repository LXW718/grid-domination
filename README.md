# A chord-weighted lower bound for geometric domination of square grids

[Read the paper (PDF)](paper/grid-domination.pdf) · [LaTeX](paper/grid-domination.tex) · [中文说明](README.zh-CN.md) · [Verification](#verification) · [History](history.md)

**Xingwu Liu, Mingxing Hu**

**Preprint v1.1.1 · 26 December 2026 · Open for review**

**Verification companion v1.1** · [Lean statements, assumptions and commands](verification/lean.md) · [CI](.github/workflows/verify.yml)

GitHub Actions run #2 passed all four jobs at commit 49f409e (v1.1). The 28 certificates, the local computation and a discrete counting lemma were checked. The full analytic bound and the reduction from the local computation to the overlap statement remain outside the Lean proofs. This revision leaves the verification code and data unchanged.

How few points can one select on a square grid before every remaining point lies on a line through two selected points? If the chosen points must themselves have no collinear triple, this asks for the smallest inclusion-maximal no-three-in-line set.

## Results and scope

* **Analytic bound.** Even allowing selected points anywhere in the plane, the paper derives
  $\mathcal D_n^* \ge (\pi/3)^{1/3} n^{2/3} - O(n^{1/3}\log^2(2n))$.
  The proof uses a truncated radial weight on the inscribed disk. Its untruncated integral along every nondegenerate chord is the same. Sections 2–3 contain the argument. This is a mathematical proof draft, without formal verification or independent peer review.
* **Finite certificate.** A centrally symmetric 22-point set on the 26 by 26 grid improves the bound 24 in [Aichholzer, Eppstein and Hainzl, Table 2](https://arxiv.org/pdf/2203.13170#page=8). The exact minimum remains undetermined here.
* **Local exclusion.** Any smaller solution on this board shares at most 17 points with this particular set. The computation covers all 7,315 of its 18-point subsets, not all configurations on the grid.
* **Data.** [Coordinates](verification/cases.json) give a checked example for every size from 13 through 40. These are upper bounds. At size 30 the file gives 26 points, whereas the cited paper gives an upper bound of 25.

## Verification

Run from the repository root. No external packages, network access or search runs are needed for the checks.

**1. Check every certificate** with Node.js 18 or newer.

```sh
node verification/verify.mjs
```

The JSON keys are grid sizes. Each value lists integer pairs with coordinates from 1 to the grid size. The verifier checks bounds, distinctness, all triples and every empty site using exact integer determinants. At size 26 it checks 1,540 triples and 654 empty sites. The last line should read `PASS: 28 boards`.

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

This repository presents AI-assisted mathematical work. ChatGPT and Codex assisted with the construction, proof, software and writing. No claim of priority or endorsement is made. To report a problem, please identify the version and the relevant lemma or data entry. Especially welcome are checks of the uniform mesh error, the directional count and relevant earlier results. The comparisons use [Ganz, Proposition 7.3](https://hexagonmath.org/2612.07591v1) and [OEIS A277433](https://oeis.org/A277433).
