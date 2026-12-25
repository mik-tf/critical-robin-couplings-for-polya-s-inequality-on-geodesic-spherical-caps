# Critical Robin Couplings for Pólya's Inequality on Geodesic Spherical Caps

Michaël Perreault (ORCID 0009-0003-0017-7658), Independent researcher

Version 1.0.1, 2026-12-25. (DOI: [10.5281/zenodo.25641778](https://doi.org/10.5281/zenodo.25641778))

[![DOI](https://zenodo.org/badge/DOI/10.5281/zenodo.25641778.svg)](https://doi.org/10.5281/zenodo.25641778)

We determine the sharp high-frequency growth of the Robin crossing couplings `alpha_k(T)` on geodesic caps `B_T` of `S^d` (`d >= 2`), establish the finite-versus-infinite phase dichotomy at `T_asymp(d) = pi - arcsin((2/3)^(1/(d-1)))`, and prove the exact hemisphere thresholds including `alpha*(2, pi/2) = 0` and `alpha*(3, pi/2) = 0.186163058418...`.

## Main results

- **Critical slopes (Theorem 1):** For `T < pi/2`, `alpha_k(T)/M_k -> a_d > 0` (`a_2 = 3/4`, `a_3 = 0.6211844599...`). For `T > pi/2`, equatorial trapped modes split the lower and upper limits of `alpha_k(T)/M_k`.
- **Dichotomy and continuity (Corollary 1):** `alpha*(d, T) > -infinity` for `T < T_asymp(d)`, whereas `alpha*(d, T) = -infinity` for `T > T_asymp(d)`.
- **Hemisphere thresholds (Theorems 3 and 4):** `alpha*(2, pi/2) = 0`, `alpha*(d, pi/2) > 0` for all `d >= 3`, and `alpha*(3, pi/2) = alpha_1(pi/2)` is attained at `k = 1`.
- **Certified enclosures (Proposition 2):** All finite spectral checks and scalar enclosures in `d = 2, 3` are certified by a zero-libm IEEE-754 interval-arithmetic program in C99 (`code/cert_robin.c`) and cross-checked in 30-digit `mpmath` (`code/verify_mpmath.py`).

## Contents

- `critical-robin-couplings-for-polya-s-inequality-on-geodesic-spherical-caps.pdf` and `paper.md`: the research manuscript.
- `intro/`: a plain-language companion introduction (`intro.md`, `intro.pdf`).
- `figures/`: the four manuscript figures.
- `code/`: zero-libm C99 interval certifier (`cert_robin.c`), `verify_cert.sh`, `verify_mpmath.py`, `check_counting_law.c`, `generate_figures.py`, archived outputs (`cert_robin.txt`, `cert_robin_sabotage.txt`, `cert_audit.log`, `verify_mpmath.txt`, `check_counting_law.txt`), and `SHA256SUMS`.
- `results/`: residual-risk audit and boundary-hypothesis scan receipt (`residual_risk_audit_2026-12-25.txt`).
- `PROVENANCE.md`: timeline and authorship record.

## Verification

On x86-64 Linux with `gcc`, `objdump`, `ldd`, and Python 3 (with `mpmath`):

```bash
cd code
bash verify_cert.sh
python3 verify_mpmath.py
```

`code/verify_cert.sh` compiles `code/cert_robin.c` at `-O2` and `-O0` with `-std=c99 -Wall -Wextra -mfpmath=sse -msse2 -mno-fma -fno-fast-math -ffp-contract=off -fno-builtin`, audits both binaries for zero FMA, zero hardware square root, zero x87, and zero `libm`, confirms byte-identical `-O0` and `-O2` output, and verifies rejection across all seven sabotage modes.

## Licenses

The manuscripts and figures are under CC BY 4.0 (`LICENSE-paper.md`). The code is under the MIT license (`LICENSE`).
