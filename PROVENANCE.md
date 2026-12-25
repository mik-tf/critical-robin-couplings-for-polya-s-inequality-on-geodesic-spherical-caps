# Provenance

Paper: *Critical Robin Couplings for Pólya's Inequality on Geodesic Spherical Caps* (`paper.md`); named author Michaël Perreault. Dates are UTC. Commits are those of the research repository.

## Timeline

| Date | Step | Commit |
|---|---|---|
| 2026-12-25 | Main theorems, companion introduction, figures, C99 interval certifier, and mpmath cross-check | `2272c7e4` |
| 2026-12-25 | Sixteen minor revisions addressed and independent round 2 verification recorded | `dad7ffc7`, `f412e3dd` |
| 2026-12-25 | Outward decimal printing fix (`fmt_out()`), paired sabotage controls, and boundary-hypothesis scan | `1a795dc3` |
| 2026-12-25 | Companion introduction polish, release metadata staging, and verification script hardening | this commit |

The C99 certificate (`code/verify_cert.sh`) and the 30-digit `mpmath` cross-check (`code/verify_mpmath.py`) were rerun on 2026-12-25; outputs are in `code/`.

## Authorship

- Named author: Michaël Perreault (ORCID 0009-0003-0017-7658), Independent researcher.
- Exploratory computation, derivations, code, checks, figures, literature search, and drafting were done by Claude (Anthropic) and Gemini (Google) under the author's direction in December 2026. Both the paper and the companion introduction state this in their "Use of AI" sections. Neither model is a named author.
- Three independent AI review rounds checked the work: round 1 audit (0 fatal, 0 major, 16 minor, all addressed at `dad7ffc7`), round 2 verification (ACCEPT), and round 3 residual-risk delta verification on `fmt_out()` and enclosures (ACCEPT). No external human mathematician has refereed the paper yet.
- No Lean 4 formalization was attempted; Mathlib lacks the required uniform Airy/Olver turning-point asymptotics and van der Corput bounds. Assurance rests on hand proofs, the zero-libm C99 interval certifier, and the independent `mpmath` cross-check.
- Prior work by others is cited in `paper.md`.
