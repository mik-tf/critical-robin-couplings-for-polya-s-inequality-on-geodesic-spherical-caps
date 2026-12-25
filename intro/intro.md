---
title: "When can elastic rims save Pólya's inequality on spherical caps? An introduction to critical Robin couplings"
description: "A plain-language introduction to how Robin boundary conditions tune the vibrations of a spherical cap, why equatorial waves split the phase diagram at a sharp cutoff angle beyond the hemisphere, and why dimension three tolerates repulsion at the equator while dimension two does not."
author: "Michaël Perreault"
date: "2026-12-25"
format: "article"
mainfont: "Latin Modern Roman"
mainfontoptions: "SmallCapsFont=Latin Modern Roman Caps"
sansfont: "Latin Modern Sans"
monofont: "Latin Modern Mono"
greekfont: "cmunrm.otf"
greekfontoptions: "BoldFont=cmunbx.otf,ItalicFont=cmunti.otf,BoldItalicFont=cmunbi.otf"
toc: false
header_footer_policy: "all"
footer: "© 2026 Michaël Perreault · CC BY 4.0"
pageof: true
date_footer: "YYYY-MM-DD"
header_title: "Spring-loaded rims on curved drums"
header-includes:
  - '\floatplacement{figure}{H}'
---

Michaël Perreault, ORCID 0009-0003-0017-7658, Independent researcher.

**Abstract.** Imagine a circular drumhead stretched not over a flat hoop, but over a cap cut from a sphere of radius one, with a ring of elastic springs attached all along its circular rim. A single real number, the Robin coupling $\alpha$, measures the stiffness of those springs: zero stiffness gives a completely free edge (the Neumann drum), infinite positive stiffness clamps the rim motionless (the Dirichlet drum), and negative stiffness pulls the membrane outward like an attractive border. Tuning $\alpha$ moves every natural pitch of the drum smoothly upward, raising the question of which couplings keep all pitches below Hermann Weyl's universal area-and-volume benchmark known as Pólya's inequality. It accompanies the research paper *Critical Robin Couplings for Pólya's Inequality on Geodesic Spherical Caps*.

**Keywords.** Robin eigenvalues; Pólya's conjecture; spherical cap; Weyl's law; trapped modes; hemisphere.

*Version 1.0.1, 2026-12-25. DOI: [10.5281/zenodo.25641778](https://doi.org/10.5281/zenodo.25641778). CC BY 4.0.*

# From flat drums to curved caps {#sec.curved}

For any vibrating region, Weyl's law predicts how many tones lie below a given frequency cutoff purely from the region's volume. In 1954, George Pólya conjectured for flat Euclidean shapes that this volume formula is never just a rough large-frequency estimate, but an exact divider: clamping the rim always pushes every tone above Weyl's benchmark, while freeing the rim always keeps every tone below it. On a curved sphere, however, positive curvature bends geodesics back toward each other and changes the rules. Earlier work [Per26] showed that on the ordinary two-dimensional sphere, both the clamped and free-edge Pólya inequalities hold on a spherical cap of angular radius $T$ up to the hemisphere ($T = 90^\circ$) and break immediately past it, whereas on the three-dimensional sphere the clamped inequality already breaks below a hemisphere.

With a Robin boundary condition $\partial_\nu u + \alpha u = 0$, every pitch $\lambda_k(\alpha)$ increases strictly and continuously as the spring stiffness $\alpha$ grows from $-\infty$ to $+\infty$. For each individual tone index $k \ge 1$ on a cap of radius $T$, either the clamped pitch already stays at or below Weyl's benchmark (in which case every finite stiffness works and we set $\alpha_k(T) = +\infty$), or there is a unique finite crossing stiffness $\alpha_k(T)$ at which that tone meets Weyl's benchmark. All tones stay below Weyl's benchmark together precisely when $\alpha$ does not exceed the lowest crossing stiffness, $\alpha^*(d, T) = \inf_{k \ge 1} \alpha_k(T)$. Mapping the curve $T \mapsto \alpha^*(d, T)$ reveals the complete phase diagram of the problem across all dimensions $d \ge 2$.

![Phase boundary in dimensions two and three, computed numerically from the first 300 tones. The solid curve lies below the first-tone threshold (dashed) beyond the hemisphere and plunges to minus infinity past the equatorial-trapping cutoff.](../figures/fig1-critical-coupling.png){width=100%}

<!-- audio-description
Figure 1 plots the Robin parameter alpha vertically from -2.0 to 0.45 against cap radius T in degrees horizontally from 62 to 146. Two families of curves are shown: blue for dimension 2 and orange for dimension 3. Solid curves show the minimum crossing coupling over the first 300 eigenvalues and dashed curves show the first-eigenvalue coupling alpha_1(T). A solid gray vertical line marks 90 degrees (the hemisphere), where the blue curve crosses zero and the orange curve passes through 0.186. Two dotted vertical lines mark T_asymp(3) near 125.26 degrees and T_asymp(2) near 138.19 degrees, beyond which the true critical coupling is minus infinity.
-->

Figure 1 previews this phase boundary in dimensions two and three: the threshold decreases smoothly across the hemisphere before breaking away from the first-tone curve and plunging steeply toward the vertical cutoff lines. That sudden change reflects a geometric transition in the paths of high-frequency waves on the sphere.

# Three regimes separated by the equator {#sec.regimes}

The geometry of great circles on a sphere splits the phase diagram into three sharply distinct regimes depending on whether the cap stays inside, equals, or extends past the hemisphere.

When a cap is smaller than a hemisphere ($T < 90^\circ$), every geodesic ray launched inside the cap hits the rim in bounded time. High-frequency waves explore the boundary uniformly, and the crossing stiffness $\alpha_k(T)$ grows in proportion to the frequency scale $M_k$ at an explicit universal rate $a_d > 0$ (equal to $3/4$ on the two-sphere and approximately $0.6212$ on the three-sphere). Because $\alpha_k(T)$ diverges to $+\infty$ as $k$ grows, only finitely many tones can ever challenge Pólya's inequality for any fixed coupling, and $\alpha^*(d, T)$ is always finite and attained.

When a cap reaches past the hemisphere ($T > 90^\circ$), it encloses an entire equatorial belt whose great circles never touch the boundary. Waves orbiting inside that belt barely sense the rim at all: their pitches cling exponentially close to the tightly clustered eigenvalues of the full sphere. Instead of cancelling out as frequency rises, their counting errors add up coherently into a giant sawtooth wave. Comparing the downward swing of this equatorial sawtooth against the positive boundary surplus produces an exact finite-versus-infinite cutoff at
$$T_{\mathrm{asymp}}(d) = \pi - \arcsin\big((2/3)^{1/(d-1)}\big),$$
which equals $138.19^\circ$ on the two-sphere and $125.26^\circ$ on the three-sphere. Below $T_{\mathrm{asymp}}(d)$, the critical coupling $\alpha^*(d, T)$ remains finite and continuous. Past $T_{\mathrm{asymp}}(d)$, the equatorial oscillations overwhelm any fixed boundary attraction: $\alpha^*(d, T) = -\infty$, meaning that no attractive spring, no matter how strong, can restore Pólya's inequality for all frequencies.

![Semiclassical cutoff angle against scaled Robin slope in dimensions 2, 3, 5, and 10. Making the rim more attractive (moving left) widens the admissible angle toward 180 degrees, while increasing dimension compresses the super-hemispherical window toward 90 degrees.](../figures/fig3-semiclassical-threshold.png){width=85%}

<!-- audio-description
Figure 3 plots the semiclassical threshold angle T_asymp(d, a) in degrees from 86 to 172 against the scaled Robin slope a from -1.85 to 0.95. Four smooth descending curves are labeled d=2 (blue), d=3 (orange), d=5 (green), and d=10 (purple). Each curve starts high on the left for negative a, crosses the vertical axis a=0 at the fixed-coupling cutoff T_asymp(d), and terminates in a solid dot on the horizontal line T=90 degrees at a=a_d.
-->

Allowing the boundary attraction to grow in proportion to the frequency ($a < 0$) pushes the cutoff angle steadily toward the full sphere, whereas raising the dimension pulls every curve down toward $90^\circ$. In every dimension, the curves terminate right at the equator, where the averaging picture itself changes character.

# Why the hemisphere splits dimension two from dimension three {#sec.hemisphere}

Right at the hemisphere ($T = 90^\circ$), the reflection symmetry of the equator makes every wave coherent at once, so the smooth high-frequency averaging law breaks down completely. Yet the exact spectrum of the hemisphere is governed by an explicit transcendental equation involving gamma functions, which lets us resolve the hemisphere exactly.

On the two-dimensional hemisphere, the first nonzero free-edge tone already sits exactly on Weyl's benchmark. Turning on even the tiniest repulsive spring lifts it above the benchmark immediately, so $\alpha^*(2, 90^\circ) = 0$. In dimension three and every higher dimension, however, positive curvature gives the free-edge hemisphere genuine breathing room below Weyl's benchmark at every cluster of tones. As a result, $\alpha^*(d, 90^\circ) > 0$ for all $d \ge 3$: the hemisphere tolerates a definite repulsive spring before any tone crosses Weyl's curve. On the three-dimensional hemisphere, we prove that the very first nonzero tone is the tightest constraint across the entire infinite spectrum, yielding the exact closed-form threshold
$$\alpha^*(3, 90^\circ) = \frac{\nu_1^2 - 1}{\nu_1}\tan\frac{\pi\nu_1}{2} \approx 0.186163, \qquad \nu_1 = \sqrt{1 + 6^{2/3}}.$$

Figure 3 plots the first 600 crossing couplings on the three-sphere hemisphere against this exact threshold.

![Critical Robin couplings on the three-dimensional hemisphere across the first 600 tones. The horizontal orange line marks the exact global minimum at the first tone (0.18616...), while the dashed green line marks the asymptotic cluster limit $\pi/12$.](../figures/fig4-hemisphere.png){width=88%}

<!-- audio-description
Figure 4 is a scatter plot of the critical couplings alpha_k(pi/2) in dimension 3 on the vertical axis from 0.05 to 1.2 against the eigenvalue index k from 1 to 600 horizontally. Blue dots sit in vertical clusters corresponding to spherical harmonic degrees, with the lowest point of each cluster hugging a horizontal dashed green line at pi/12 near 0.2618. The very first dot at k=1 lies strictly lower, on a solid orange horizontal line labeled alpha_1 = alpha*(3, pi/2) = 0.18616...
-->

As the tone index grows in Figure 3, the lowest coupling in each cluster rises quickly toward $\pi/12 \approx 0.2618$ and stays well above the orange line. The first tone alone therefore sets the exact global threshold on the three-dimensional hemisphere.

# High dimensions and certified calculations {#sec.highd}

As the dimension $d$ grows, the volume of a sphere concentrates tightly around its equator, shrinking the super-hemispherical window $T_{\mathrm{asymp}}(d) - 90^\circ$ at the rate $\sqrt{2\ln(3/2)/(d-1)}$. Rescaling the Robin slope by $1/\sqrt{d}$ yields a clean Gaussian limit law governed by the complementary error function, showing how boundary stiffness and equatorial geometry compete in high dimension.

Every exact numerical constant and finite spectral check in the paper is verified by a self-contained C99 interval-arithmetic program that uses only basic floating-point arithmetic, calls no external math library, produces byte-identical output across compiler optimization levels, and rejects deliberate test perturbations. An independent arbitrary-precision Python script cross-checks every scalar enclosure and identity using completely different formulas.

# Use of AI {#sec.ai .unnumbered}

Claude (Anthropic) and Gemini (Google) were used in December 2026, under the author's direction, for drafting, figures and checks.

# Read the research paper {#sec.read .unnumbered}

*Critical Robin Couplings for Pólya's Inequality on Geodesic Spherical Caps*, Michaël Perreault. Research paper, version 1.0, 2026-12-25 (available in this repository as `paper.md` and its compiled PDF); it continues the earlier work [Per26].

# References {#sec.refs .unnumbered}

- **[Per26]** M. Perreault, *The Sharp Pólya Radius for Geodesic Caps: Dirichlet and Neumann on the Two-Sphere, Dirichlet on the Three-Sphere*, v1.0.1, Zenodo (2026), doi:10.5281/zenodo.25571365.
