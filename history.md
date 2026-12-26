# Version history

## v1.2 · 2026-12-26 · Revised preprint

- Bounded the error in the reciprocal direction sum, removing the squared logarithm from the asymptotic remainder.
- Added a weighted incidence inequality, a global lower bound of 12 for independent domination on the 26 by 26 grid, a 91-entry weight table and three checking programs.
- Added the source of the chord density, distinguished recent claims for independent grids, and clarified ties and endpoint multiplicities.
- Enabled the fixed-order and pivot audits, a positive control and a second witness check in the existing GitHub Actions job.
- Extended the existing Node.js checks. The 22-point witness and the Lean sources are unchanged.

## v1.1.1 · 2026-12-26

- Updated the byline to Xingwu Liu, Mingxing Hu in the preprint, PDF metadata and both project introductions.
- Reflowed the paper into four A4 pages, enlarged the grid diagram and added a frequency chart and a table of the Lean checks.
- The mathematical claims, proof strategy, coordinates and verification code are unchanged from v1.1.

## v1.1 · 2026-12-26

- Added the author byline for Xingwu Liu and PDF authorship metadata.
- Recorded all four successful jobs in GitHub Actions run #1 at commit 1241b4f. Only the paper and documentation changed.

## Verification companion v1.1-rc1 · 2026-12-26

- Added Lean sources and separate CI targets. The local packaging environment could not run Lean.
- Cross-checked all 7,315 cores using a relaxed completion test with 30,684,462 pairs and no survivors.
- Kept the paper, coordinates, original checkers and search source unchanged.

## v1 · 2026-12-26

- First preprint draft. The chord-weight argument includes a uniform discretization estimate and an explicit order of the remainder.
- The 22-point certificate supersedes a preliminary 23-point example for the same grid.
- Verified 28 grid certificates using integer determinants. Reproduced the local exclusion and the seeded 26-grid search.
- Open questions include the exact minimum at size 26 and the sharp asymptotic constant. No peer review or formal proof is claimed.
