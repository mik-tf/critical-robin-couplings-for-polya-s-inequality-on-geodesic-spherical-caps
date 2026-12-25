---
title: "Critical Robin Couplings for Pólya's Inequality on Geodesic Spherical Caps"
description: "Sharp growth of the Robin coupling at which the k-th eigenvalue of a spherical cap meets its Weyl value, a finite/infinite dichotomy at sin^(d-1) T = 2/3 beyond the hemisphere, exact hemisphere constants, and certified enclosures for d = 2, 3."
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
header_title: "Critical Robin couplings on spherical caps"
header-includes:
  - '\newtheorem{proposition}{Proposition}'
  - '\floatplacement{figure}{H}'
---

Michaël Perreault, ORCID 0009-0003-0017-7658, Independent researcher.

**Abstract.** On the geodesic cap $B_T \subset S^d$ of radius $T \in (0,\pi)$, $d \ge 2$, consider the Laplacian with the Robin condition $\partial_\nu u + \alpha u = 0$, where $\alpha$ may have either sign. For $k \ge 1$ let $\alpha_k(T)$ be the coupling at which the eigenvalue $\lambda_k$ equals its Weyl value $M_k^2 = (k/V)^{2/d}$. The upper Pólya inequality $\lambda_k \le M_k^2$ for all $k \ge 1$ holds exactly when $\alpha \le \alpha^*(d,T) := \inf_k \alpha_k(T)$. We determine the sharp growth of $\alpha_k$. If $T < \pi/2$, then $\alpha_k / M_k$ converges to an explicit constant $a_d > 0$ ($a_2 = 3/4$). If $T > \pi/2$, modes trapped near the equator prevent convergence, and we compute the lower and upper limits of $\alpha_k/M_k$. The consequence is a dichotomy. Let $T_{\mathrm{asymp}}(d) = \pi - \arcsin((2/3)^{1/(d-1)})$. For $T < T_{\mathrm{asymp}}(d)$ the critical coupling is finite; for $T > T_{\mathrm{asymp}}(d)$ it is $-\infty$, so that no attractive coupling, however strong, restores the inequality. The proof rests on a two-term counting law in the scaling $\alpha = a\sqrt{\Lambda}$ with a coherent contribution of the trapped modes. At the hemisphere we prove $\alpha^*(2,\pi/2) = 0$, that $\alpha^*(d,\pi/2) > 0$ for all $d \ge 3$, and that $\alpha^*(3,\pi/2) = 0.186163058418\ldots$ is attained by the first nonzero eigenvalue. Constants for $d = 2, 3$ are enclosed by an interval-arithmetic program in C99 that calls no mathematical library.

**Keywords.** Robin eigenvalues; Pólya's conjecture; spherical cap; Weyl's law; trapped modes; hemisphere; Laplace-Beltrami operator; interval arithmetic.

**MSC 2020.** 35P15, 35P20, 58J50, 33C45.

*Version 1.0.1, 2026-12-25. DOI: [10.5281/zenodo.25641778](https://doi.org/10.5281/zenodo.25641778). CC BY 4.0; the accompanying code is MIT-licensed.*

# Introduction {#sec.intro}

Let $d \ge 2$ and let $B_T \subset S^d$ be the open geodesic cap of radius $T \in (0,\pi)$ on the unit sphere. For $\alpha \in \mathbb{R}$ consider
$$-\Delta u = \lambda u \ \text{ in } B_T, \qquad \partial_\nu u + \alpha u = 0 \ \text{ on } \partial B_T, \tag{1.1}$$
with $\nu$ the outward normal, and list the eigenvalues with multiplicity, starting from index zero,
$$\lambda_0(\alpha) < \lambda_1(\alpha) \le \lambda_2(\alpha) \le \cdots .$$
The value $\alpha = 0$ is the Neumann problem, $\alpha \to +\infty$ gives the Dirichlet problem, and $\alpha < 0$ is the attractive case. Write
$$N(\Lambda;\alpha) = \#\{k \ge 0 : \lambda_k(\alpha) \le \Lambda\}, \qquad W(\Lambda) = V \Lambda^{d/2},$$
where $V = V_d(T) = (2\pi)^{-d}\omega_d |B_T|$ is Weyl's constant and $\omega_d$ is the volume of the unit ball of $\mathbb{R}^d$. Thus $V_2(T) = (1-\cos T)/2$, $V_3(T) = (2T - \sin 2T)/(6\pi)$, and $V_d(\pi/2) = 1/d!$. Set $M_k = (k/V)^{1/d}$, so that $W(M_k^2) = k$.

Pólya's inequality for the Neumann problem reads $\lambda_k \le M_k^2$ for all $k \ge 1$. We ask for which couplings it survives:
$$\lambda_k(\alpha) \le M_k^2 \quad \text{for all } k \ge 1. \tag{1.2}$$
The index $k = 0$ is left out because (1.2) would then say $\lambda_0(\alpha) \le 0$, that is, $\alpha \le 0$.

Each $\lambda_k$ is continuous and strictly increasing in $\alpha$, and runs from $-\infty$ to the Dirichlet eigenvalue $\lambda_k^D$ (Section \ref{sec.prelim}). So there is a unique *critical coupling* $\alpha_k(T) \in (-\infty, +\infty]$ with
$$\lambda_k(\alpha) \le M_k^2 \iff \alpha \le \alpha_k(T),$$
where $\alpha_k(T) = +\infty$ if $\lambda_k^D \le M_k^2$. Therefore (1.2) holds if and only if
$$\alpha \le \alpha^*(d,T) := \inf_{k \ge 1} \alpha_k(T) \in [-\infty, +\infty). \tag{1.3}$$
The curve $T \mapsto \alpha^*(d,T)$ is the phase boundary of the problem in the $(T,\alpha)$ plane.

## Main results {#sec.results}

Put $s = \sin^{d-1} T$. For $a \in \mathbb{R}$ define
$$\kappa_d(a) = \frac12 - \frac{2(d-1)}{\pi} \int_0^1 x^{d-2} \arctan\frac{a}{\sqrt{1-x^2}}\,dx + 2\big((1+a_-^2)^{\frac{d-1}{2}} - 1\big), \tag{1.4}$$
with $a_- = \max(-a, 0)$. This is, up to normalisation, the boundary coefficient known for flat domains (see Section \ref{sec.prior}). It is a strictly decreasing continuous bijection from $\mathbb{R}$ to $(-\frac12, \infty)$ with $\kappa_d(0) = \frac12$ (Lemma \ref{lem:kappa}). Let $a_d = \kappa_d^{-1}(0) > 0$. In the plane case $\kappa_2(a) = \sqrt{1+a^2} - a - \frac12$, so $a_2 = \frac34$; also $a_3 = 0.6211844599\ldots$.

```{=latex}
\begin{theorem}[Critical slopes]\label{thm:slopes}
```
Let $d \ge 2$, $T \in (0,\pi)$ and $s = \sin^{d-1}T$.

(i) If $T < \pi/2$, then $\alpha_k(T)/M_k \to a_d$ as $k \to \infty$.

(ii) If $T > \pi/2$, then
$$\liminf_{k\to\infty} \frac{\alpha_k(T)}{M_k} = \kappa_d^{-1}\Big(\frac1s - 1\Big), \qquad \limsup_{k\to\infty} \frac{\alpha_k(T)}{M_k} = \begin{cases} \kappa_d^{-1}\big(1 - \tfrac1s\big), & s > \tfrac23, \\[6pt] +\infty, & s \le \tfrac23. \end{cases}$$

(iii) If $T = \pi/2$, then $\liminf_k \alpha_k/M_k = 0$, and $\alpha_k$ is even bounded along a subsequence.

```{=latex}
\end{theorem}
```

<!-- statement
id: T1
label: PROVED
-->

The lower limit in (ii) is positive exactly when $1/s - 1 < 1/2$. This gives the following dichotomy. Let
$$T_{\mathrm{asymp}}(d) = \pi - \arcsin\big((2/3)^{1/(d-1)}\big) \in (\pi/2, \pi).$$

```{=latex}
\begin{corollary}[Dichotomy and continuity]\label{cor:dichotomy}
```
Let $d \ge 2$.

(i) If $T < T_{\mathrm{asymp}}(d)$, then $\alpha^*(d,T) > -\infty$. If moreover $T \ne \pi/2$, then $\alpha_k(T) \to +\infty$, the infimum in (1.3) is attained, and for each fixed $\alpha$ the inequality $\lambda_k(\alpha) \le M_k^2$ fails for at most finitely many $k$.

(ii) If $T > T_{\mathrm{asymp}}(d)$, then $\alpha^*(d,T) = -\infty$: for each fixed $\alpha$ the inequality $\lambda_k(\alpha) \le M_k^2$ fails for infinitely many $k$.

(iii) The function $\alpha^*(d,\cdot)$ is upper semicontinuous on $(0,\pi)$ and continuous on $(0,T_{\mathrm{asymp}}(d)) \setminus \{\pi/2\}$.

```{=latex}
\end{corollary}
```

<!-- statement
id: C1
label: PROVED
-->

For $d = 2$ and $d = 3$ the angle $T_{\mathrm{asymp}}$ is $138.19^\circ$ and $125.26^\circ$. The case $T = T_{\mathrm{asymp}}(d)$ is not settled here.

Theorem \ref{thm:slopes} follows from a counting law in the scaling where the coupling grows with the frequency.

```{=latex}
\begin{theorem}[Counting law]\label{thm:counting}
```
Fix $d \ge 2$, $a \in \mathbb{R}$ and $T \in (0,\pi) \setminus \{\pi/2\}$. Put $\nu^2 = \Lambda + (d-1)^2/4$ and let $\delta \in [0,1)$ be the fractional part of $\nu - (d-1)/2$. For every $\eta \in (0, 1/2)$, as $\Lambda \to \infty$ with $\delta \in (\eta, 1-\eta)$,
$$\frac{N(\Lambda; a\sqrt\Lambda) - W(\Lambda)}{\Lambda^{(d-1)/2}} = \frac{s\,\kappa_d(a) + (1-2\delta)(1-s)\mathbf{1}_{T > \pi/2}}{(d-1)!} + o(1), \tag{1.5}$$
uniformly for $T$ in compact subsets of $(0,\pi)\setminus\{\pi/2\}$. Without restriction on $\delta$: if $T < \pi/2$ the left side converges to $s\kappa_d(a)/(d-1)!$, and if $T > \pi/2$ its lower and upper limits are
$$\frac{s\,\kappa_d(a) \mp (1-s)}{(d-1)!}.$$
For a fixed coupling $\alpha$ the same limits hold with $a = 0$.

```{=latex}
\end{theorem}
```

<!-- statement
id: T2
label: PROVED
-->

The term $(1-2\delta)(1-s)$ comes from modes that live in the band $\{\sin r > \sin T\}$ around the equator. They do not feel the boundary, and their eigenvalues are exponentially close to those of the full sphere, so their counting errors add up instead of averaging out. For a fixed $a \le a_d$, equation (1.5) also gives a semiclassical threshold
$$T_{\mathrm{asymp}}(d,a) = \pi - \arcsin\big((1+\kappa_d(a))^{-1/(d-1)}\big),$$
which decreases in $a$, equals $T_{\mathrm{asymp}}(d)$ at $a = 0$ and tends to $\pi$ as $a \to -\infty$. For $T \neq \pi/2$, $N(\Lambda; a\sqrt\Lambda) > W(\Lambda)$ holds for all large $\Lambda$ if $a<a_d$ and $T < T_{\mathrm{asymp}}(d,a)$, and fails for arbitrarily large $\Lambda$ if $T > T_{\mathrm{asymp}}(d,a)$.

The hemisphere is excluded from (1.5), and there the picture is different: *every* mode is coherent.

```{=latex}
\begin{theorem}[Hemisphere]\label{thm:hemi}
```
(i) $\alpha^*(2,\pi/2) = 0$, attained at $k = 1$.

(ii) For every $d \ge 3$,
$$0 < \alpha^*(d,\pi/2) \le \min\Big(\alpha_1(\pi/2),\ \frac{\pi(d-1)(d-2)}{24}\Big).$$

```{=latex}
\end{theorem}
```

<!-- statement
id: T3
label: PROVED
-->

```{=latex}
\begin{theorem}[Exact constant on the hemisphere of $S^3$]\label{thm:hemi3}
```
With $\nu_1 = \sqrt{1 + 6^{2/3}}$,
$$\alpha^*(3,\pi/2) = \alpha_1(\pi/2) = \frac{\nu_1^2 - 1}{\nu_1}\tan\frac{\pi\nu_1}{2} = 0.186163058418\ldots$$

```{=latex}
\end{theorem}
```

<!-- statement
id: T4
label: PROVED
certificate: code/cert_robin.txt
-->

So on $S^2$ the Neumann inequality is lost as soon as any repulsion is switched on at the hemisphere, while in dimension $d \ge 3$ the hemisphere tolerates a definite amount of repulsion.

```{=latex}
\begin{proposition}[High dimension]\label{prop:highd}
```
For fixed $b \in \mathbb{R}$, as $d \to \infty$,
$$\kappa_d\big(b/\sqrt d\big) \to \kappa_\infty(b) := e^{b^2/2}\,\mathrm{erfc}\big(b/\sqrt2\big) - \tfrac12 .$$
Hence $\sqrt d\,a_d \to b^*$, the unique zero of $\kappa_\infty$, and for $b < b^*$
$$T_{\mathrm{asymp}}\big(d, b/\sqrt d\big) - \frac\pi2 \sim \sqrt{\frac{2\ln\big(\frac12 + e^{b^2/2}\mathrm{erfc}(b/\sqrt2)\big)}{d-1}}.$$

```{=latex}
\end{proposition}
```

<!-- statement
id: P1
label: PROVED
-->

At $b = 0$ this is $\sqrt{2\ln(3/2)/(d-1)}$. The window beyond the hemisphere in which finitely many eigenvalues decide the matter closes like $d^{-1/2}$, and a coupling of size $\sqrt{\Lambda/d}$ moves it by the same order.

```{=latex}
\begin{proposition}[Certified enclosures, $d=2,3$]\label{prop:cert}
```
The values in Table 1 are correct in all digits shown, up to one unit in the last digit. Moreover,
$$a_3 \in [0.621184459919106,\, 0.621184459919164], \qquad b^* \in [1.08764304275,\, 1.08764304281].$$

```{=latex}
\end{proposition}
```

<!-- statement
id: P2
label: PROVED
certificate: code/cert_robin.txt
-->

Table 1 lists the resulting certified values of $\alpha_1(T)$ and $T_{\mathrm{asymp}}(d,a)$ for $d = 2$ and $d = 3$.

| $T$ | $\alpha_1$, $d=2$ | $\alpha_1$, $d=3$ | | $a$ | $T_{\mathrm{asymp}}(2,a)$ | $T_{\mathrm{asymp}}(3,a)$ |
|:--|--:|--:|:-:|--:|--:|--:|
| $60^\circ$ | $0.153636$ | $0.404785$ | | $-1$ | $159.931^\circ$ | $150.549^\circ$ |
| $75^\circ$ | $0.078829$ | $0.296277$ | | $-0.75$ | $156.422^\circ$ | $145.891^\circ$ |
| $90^\circ$ | $0$ | $0.186163$ | | $-0.5$ | $151.827^\circ$ | $140.168^\circ$ |
| $100^\circ$ | $-0.064792$ | $0.091078$ | | $-0.25$ | $145.837^\circ$ | $133.289^\circ$ |
| $120^\circ$ | $-0.266984$ | $-0.253602$ | | $0$ | $138.190^\circ$ | $125.264^\circ$ |
| $135^\circ$ | $-0.565897$ | $-0.862774$ | | $0.25$ | $128.668^\circ$ | $115.988^\circ$ |
| | | | | $0.5$ | $116.565^\circ$ | $104.061^\circ$ |

: First critical coupling $\alpha_1(T)$ and semiclassical threshold $T_{\mathrm{asymp}}(d,a)$. The entry $0$ for $d=2$, $T=90^\circ$ is exact (Theorem \ref{thm:hemi}).

Since $\alpha^* \le \alpha_1$, the $\alpha_1$ columns are certified upper bounds for the phase boundary. Figure 1 shows it numerically.

![Phase boundary, computed numerically from finitely many eigenvalues. The curve is an upper bound for the critical coupling at every radius and is not a certified value. The vertical lines mark the hemisphere and $T_{\mathrm{asymp}}(d)$, beyond which the critical coupling is $-\infty$ by Corollary 1.](figures/fig1-critical-coupling.png){width=100%}

<!-- audio-description
Figure 1 plots the Robin parameter alpha from -2.0 to 0.45 against the cap radius T in degrees from 62 to 146 for dimensions d=2 (blue) and d=3 (orange). Solid curves show the numerical minimum of alpha_k(T) over k <= 300, dashed curves show the first-eigenvalue coupling alpha_1(T), a solid vertical gray line marks the hemisphere at 90 degrees, and dotted vertical lines mark T_asymp(3) near 125.26 degrees and T_asymp(2) near 138.19 degrees.
-->

**What is not claimed.** One may ask instead for a threshold radius at fixed $\alpha$. The set of admissible radii $\{T : \alpha \le \alpha^*(d,T)\}$ shrinks as $\alpha$ grows, but a single number $\Theta_R^*(d,\alpha)$ describes it only if it is an interval. Our numerics suggest that it is not one in general: for $d = 3$ and $k < 1500$ the minimum of $\alpha_k(T)$ is $-0.2754$ at $T = 114^\circ$ (at $k = 26$) but $-0.1576$ at $T = 116^\circ$ (at $k = 1$). For this reason we describe the phase boundary by $\alpha^*(d,T)$. We also have no formula for $\alpha^*(d,T)$ away from the hemisphere; what is sharp here is the growth of $\alpha_k$, the dichotomy, and the hemisphere constants.

## Relation to prior work {#sec.prior}

*Pólya's conjecture.* Pólya [Pol61] proved the Dirichlet inequality for tiling domains. Filonov, Levitin, Polterovich and Sher proved it for Euclidean balls [FLPS23], for Dirichlet annuli [FLPS25] and for Neumann balls in higher dimension [FLPS26]; Li independently proved the Neumann inequality on Euclidean balls [Li26a] and the Dirichlet inequality on spherical shells and Aharonov-Bohm annuli [Li26b]. On spheres the inequality can fail: Freitas, Mao and Salavessa [FMS25] study spheres and hemispheres, and Coleman [Col22] treats the sphere. The author's paper [Per26] shows that on $S^2$ both the Dirichlet and the Neumann inequality hold on $B_T$ if and only if $T \le \pi/2$, and finds the sharp Dirichlet radius on $S^3$. In the present notation, the Neumann part of [Per26] says $\alpha^*(2,T) \ge 0$ if and only if $T \le \pi/2$.

*The boundary coefficient.* The function $\kappa_d$ is not new. For the scaling $\alpha \sim \sqrt\Lambda$ it appears in the two-term asymptotics for Riesz means of Frank and Geisinger [FG12] on Euclidean domains, including the extra term for negative coupling, and, for nonnegative coupling, in the counting function asymptotics of Baur and Larson [BL26] on cuboids. Baur and Larson also ask for which $\beta$ an upper Pólya bound holds for all cuboids at coupling $\beta\sqrt\Lambda$, and relate the answer to the zero of the same coefficient, our $a_{d}$. Two-term asymptotics of Riesz means on Lipschitz sets are due to Frank and Larson [FL25], and semiclassical Weyl formulas for strong attraction to Kachmar, Keraval and Raymond [KKR16]. What is new here is the setting of curved caps, the coherent term $(1-2\delta)(1-s)$, the critical slopes, the dichotomy, and the hemisphere constants. For $T > \pi/2$ the periodic geodesics in the band form a set of positive measure, so the classical two-term theorem of Ivrii [Ivr80] (see also Safarov and Vassiliev [SV97]) does not apply; oscillating second terms are expected in that situation.

*Robin eigenvalues.* Sharp upper bounds for low Robin eigenvalues are due to Freitas and Laugesen [FrL20, FrL21], Langford and Laugesen [LL25], Chen and Huang [CH26] in simply connected space forms, and Levitin, Polterovich and Vinokurov [LPV26], who state a Pólya-type conjecture for planar simply connected domains. The large coupling limit $\alpha \to -\infty$ at fixed index is classical, due to Levitin and Parnovski [LP08], Daners and Kennedy [DK10], and Exner, Minakov and Parnovski [EMP14]. The survey of Bucur, Freitas and Kennedy [BFK17] covers much of the theory.

*The Robin hemisphere.* Rudnick and Wigman [RW22] study the Robin problem on the hemisphere of $S^2$ for constant $\sigma \ge 0$. The secular equation of Section \ref{sec.hemi} is theirs for $d = 2$, and they bound the Robin-Neumann gaps. They call the hemisphere singular among caps and expect, for other caps, no cluster structure in the spectrum. Theorem \ref{thm:counting} is a statement about the counting function, not about spacings, but it shows that for $T > \pi/2$ a positive proportion of the angular sectors keeps the clusters of the full sphere at leading order.

A search of arXiv, OpenAlex, Crossref, Zenodo, GitHub, and Hexagon on 25 December 2026 found no earlier result on Pólya's inequality or two-term counting for the Robin problem on spherical caps. The search was limited to titles, abstracts, and extracts.

# Preliminaries {#sec.prelim}

**Separation.** Put $c = \frac{d-1}{2}$ and $\nu^2 = \Lambda + c^2$. For the spherical harmonics of degree $\ell \ge 0$ on $S^{d-1}$, with multiplicity $m_\ell$, let $L = \ell + \frac{d-2}{2}$. The radial part $R(r)$ satisfies
$$R'' + (d-1)\cot r\,R' + \Big(\Lambda - \frac{\ell(\ell+d-2)}{\sin^2 r}\Big)R = 0, \qquad R'(T) + \alpha R(T) = 0,$$
and $w = \sin^{c} r\,R$ satisfies
$$w'' + \Big(\nu^2 - \frac{L^2 - \frac14}{\sin^2 r}\Big)w = 0. \tag{2.1}$$
We always take the solution regular at $r = 0$. Let $n_\ell(\Lambda;\alpha)$ be the number of eigenvalues $\le \Lambda$ in sector $\ell$, so $N = \sum_\ell m_\ell n_\ell$. The multiplicity $m_\ell$ is a polynomial in $L$ for $\ell \ge 1$, with
$$m_\ell = \frac{2L^{d-2}}{(d-2)!} + O\big((1+L)^{d-4}\big); \tag{2.2}$$
for instance $m_\ell = 2$ ($\ell \ge 1$) if $d = 2$, and $m_\ell = 2\ell+1$ if $d = 3$.

```{=latex}
\begin{lemma}[Sector count]\label{lem:sturm}
```
Let $Z_\ell$ be the number of zeros of $R$ in $(0,T)$. Then
$$n_\ell(\Lambda;\alpha) = Z_\ell + \mathbf{1}\big[R(T) = 0 \ \text{or}\ R'(T)/R(T) \le -\alpha\big].$$

```{=latex}
\end{lemma}
```

<!-- statement
id: L1
label: PROVED
-->

*Proof of Lemma \ref{lem:sturm}.* The logarithmic derivative $R'(T)/R(T)$ is strictly decreasing in $\Lambda$ between its poles, which are the sector Dirichlet eigenvalues, and falls from $+\infty$ to $-\infty$ between two of them. Below the first Dirichlet eigenvalue it falls from $+\infty$ as $\Lambda$ rises from $-\infty$. So there is exactly one Robin eigenvalue in each interval between consecutive Dirichlet eigenvalues, and one below the first. The number of Dirichlet eigenvalues below $\Lambda$ is $Z_\ell$ by Sturm's theorem, and the indicator tells whether the Robin eigenvalue of the current interval has been passed; if $R(T)=0$ the interval just completed counts. $\square$

**Monotonicity.** Differentiating the Rayleigh quotient with respect to $\alpha$ gives
$$\frac{d\lambda}{d\alpha} = \frac{R(T)^2\sin^{d-1}T}{\int_0^T R(r)^2\sin^{d-1}r\,dr} > 0,$$
since $R(T) = R'(T) = 0$ is impossible. Every sector eigenvalue is thus continuous and strictly increasing in $\alpha$. The lowest one in each sector tends to $-\infty$ as $\alpha \to -\infty$ (use a fixed trial function with $R(T) \ne 0$), and all tend to the Dirichlet values as $\alpha \to +\infty$. The ordered eigenvalues inherit these properties, which justifies the definition of $\alpha_k(T)$. The eigenvalues depend continuously on $(\alpha, T)$, including at $\alpha = +\infty$, and strict monotonicity then makes $\alpha_k(\cdot)$ continuous with values in $(-\infty,+\infty]$.

**Counting along the scaling.** For fixed $a$ put $\mathcal N_a(M) = N(M^2; aM)$. It is the number of nonpositive eigenvalues of the form
$$\frac1M\int_{B_T}|\nabla u|^2 + a\int_{\partial B_T}u^2 - M\int_{B_T}u^2,$$
which decreases in $M$. Hence $\mathcal N_a(M)$ is nondecreasing in $M$. It is also nonincreasing in $a$. By definition of $\alpha_k$,
$$a \le \frac{\alpha_k(T)}{M_k} \iff \lambda_k(aM_k) \le M_k^2 \iff \mathcal N_a(M_k) - W(M_k^2) \ge 1. \tag{2.3}$$

# The boundary coefficient {#sec.kappa}

```{=latex}
\begin{lemma}\label{lem:kappa}
```
The function $\kappa_d$ in (1.4) is continuous and strictly decreasing, with $\kappa_d(0) = \frac12$, $\kappa_d(+\infty) = -\frac12$ and $\kappa_d(-\infty) = +\infty$. Moreover
$$\kappa_2(a) = \sqrt{1+a^2} - a - \tfrac12 \quad (a \in \mathbb R), \qquad \kappa_3(a) = \tfrac12 - \tfrac2\pi\big(\arctan a + a - a^2\arctan\tfrac1a\big) \quad (a > 0),$$
and $\kappa_3(-a) = 1 - \kappa_3(a) + 2a^2$ for $a>0$.

```{=latex}
\end{lemma}
```

<!-- statement
id: L2
label: PROVED
-->

*Proof of Lemma \ref{lem:kappa}.* For $a \neq 0$,
$$\kappa_d'(a) = -\frac{2(d-1)}{\pi}\int_0^1\frac{x^{d-2}\sqrt{1-x^2}}{1-x^2+a^2}\,dx + 2(d-1)\,a(1+a^2)^{\frac{d-3}{2}}\mathbf 1_{a<0} < 0,$$
and continuity at $0$ is clear. The limits follow from $(d-1)\int_0^1x^{d-2}dx = 1$; as $a \to -\infty$ the last term of (1.4) grows without bound. For $d = 2$ and $a>0$ substitute $x = \sin\theta$:
$$\int_0^{\pi/2}\frac{\cos^2\theta}{\cos^2\theta + a^2}\,d\theta = \frac\pi2\Big(1 - \frac{a}{\sqrt{1+a^2}}\Big),$$
so $\kappa_2' = -1 + a/\sqrt{1+a^2}$, and integrate. For $a<0$ the integral in (1.4) is odd, which gives $\kappa_2(a) = 1 - \kappa_2(|a|) + 2(\sqrt{1+a^2}-1) = \sqrt{1+a^2} + |a| - \frac12$. For $d = 3$ put $y = \sqrt{1-x^2}$: $\int_0^1x\arctan(a/\sqrt{1-x^2})dx = \int_0^1 y\arctan(a/y)dy = \frac12(\arctan a + a - a^2\arctan\frac1a)$. The reflection formula is the oddness of the integral. $\square$

# A uniform bound for the number of zeros {#sec.uniform}

For $x > 0$ let
$$\sigma(x) = \sigma_T(x) = \int_0^T\Big(1 - \frac{x^2}{\sin^2r}\Big)_+^{1/2}dr,$$
so that $\sigma(x) = 0$ for $x \ge 1$.

```{=latex}
\begin{lemma}[Uniform sector bound]\label{lem:uniform}
```
There is an absolute constant $C_0$ such that, for all $T \in (0,\pi)$, all $\alpha\in\mathbb R$, all $\nu \ge 1$ and all $L \ge \frac12$,
$$\Big|n_\ell(\Lambda;\alpha) - \frac{\nu}{\pi}\sigma\Big(\frac L\nu\Big)\Big| \le C_0. \tag{4.1}$$
For $d = 2$ and $\ell = 0$ (the only case with $L=0$), $n_0 = \nu T/\pi + O(1)$ uniformly for $T$ in compact subsets of $(0,\pi)$.

```{=latex}
\end{lemma}
```

<!-- statement
id: L3
label: PROVED
-->

*Proof of Lemma \ref{lem:uniform}.* By Lemma \ref{lem:sturm} it is enough to treat $Z_\ell$.

*Change of variable.* Let $t = \ln\tan(r/2)$, so $\sin r = \mathrm{sech}\,t$, $dt = dr/\sin r$, and write $w = \sqrt{\sin r}\,F$. Then (2.1) becomes exactly
$$F_{tt} + q(t)F = 0, \qquad q = A^2\mathrm{sech}^2t - L^2, \quad A^2 = \nu^2 - \tfrac14. \tag{4.2}$$
If $L \ge A$ then $q \le 0$, $F$ has at most one zero, and $\nu\sigma(L/\nu) \le \pi(\nu-L)_+ \le \pi(\nu - A) \le \pi$. Let $L < A$. Put $\tau = \tanh t$, $e = L/A$, $\tau_0^2 = 1 - e^2$, so that $q = A^2y$ with $y = \tau_0^2 - \tau^2$, and $q > 0$ exactly on $(-t_0,t_0)$ with $\tanh t_0 = \tau_0$. Cut the range of $t$ at $-t_0$, $0$, $t_0$. On each piece the zero counts of any two solutions differ by at most one, and where $q \le 0$ a solution has at most one zero. By symmetry it remains to compare the number of zeros with $\frac1\pi\int\sqrt q\,dt$ on a subinterval of $[-t_0,0]$ that starts at $-t_0$, or that ends at $0$.

*Prüfer angle.* Define $\theta$ by $\tan\theta = \sqrt q\,F/F_t$. Then
$$\theta_t = \sqrt q\,(1 + h\sin2\theta), \qquad h = \frac{q'}{4q^{3/2}} = \frac{|\tau|(y+e^2)}{2A\,y^{3/2}}.$$
On $(-t_0,0]$ the function $h$ decreases strictly from $+\infty$ to $0$. Let $t_1$ be the point with $h(t_1) = \frac12$, and write $u = |\tau|$, $u_1 = u(t_1)$, $y_1 = y(t_1)$.

*On $[t_1,0]$.* Since $\sqrt q\,dt = d\theta - \sqrt q\,h\sin2\theta\,dt$,
$$\int\sqrt q\,h\sin2\theta\,dt = \int h\sin2\theta\,d\theta - \int h^2\sin^22\theta\sqrt q\,dt.$$
Here $\theta$ is increasing because $h \le \frac12$. The first integral is at most $h(t_1) \le \frac12$ in absolute value, by the second mean value theorem. For the second, $dt = du/(y+e^2)$ up to sign, and
$$\int h^2\sqrt q\,dt \le \frac{1}{4A}\int_0^{u_1}\frac{u^2(y+e^2)}{y^{5/2}}\,du \le \frac{u_1(y_1+e^2)}{4A\,y_1^{3/2}} = \frac{h(t_1)}{2} = \frac14 .$$
The second inequality uses $u^2 \le u_1u$, $\int_0^{u_1}uy^{-3/2}du \le y_1^{-1/2}$ and $\int_0^{u_1}uy^{-5/2}du \le \frac13y_1^{-3/2}$. So $\theta$ and $\int\sqrt q\,dt$ differ by at most $\frac34$ over any subinterval.

*On $[-t_0,t_1]$.* Here $q \le q(t_1) = A^2y_1 =: K$. Since $t_1 + t_0 = \int_{u_1}^{\tau_0}\frac{du}{1-u^2} \le \frac{\tau_0-u_1}{e^2} \le \frac{y_1}{2u_1e^2}$, we get
$$\sqrt K\,(t_1+t_0) \le \frac{K^{3/2}}{2u_1L^2}.$$
The equation $h(t_1) = \frac12$ reads $K^{3/2} = u_1(K + L^2)$. So the right side equals $(K+L^2)/(2L^2)$. If $K > 8L^2$, then $K^{3/2} \le \frac98K$ gives $K \le \frac{81}{64} < 2 \le 8L^2$, a contradiction. Hence it is at most $\frac92$. Both $\int\sqrt q$ over $[-t_0,t_1]$ and, by Sturm comparison, $\pi$ times the number of zeros minus $\pi$ are at most $\frac92$.

*Conclusion.* $Z_\ell$ differs from $\frac1\pi\int(q_+)^{1/2}dt = \frac A\pi\sigma(L/A)$ by an absolute constant. Finally $\frac{d}{d\nu}[\nu\sigma(L/\nu)] = \int_{\sin r>L/\nu}(1 - \frac{L^2}{\nu^2\sin^2r})^{-1/2}dr \le \pi$, because the integral over $(0,\pi)$ equals $\pi$; and $\nu - A \le 1$.

*The case $L = 0$.* Now (2.1) is $w'' + (\nu^2 + \frac{1}{4\sin^2r})w = 0$. Comparison with $w'' + \nu^2w = 0$ gives at least $\nu T/\pi - 1$ zeros. On $(0,T]$ we have $\frac{1}{4\sin^2r} \le \frac1{4r^2} + C_T$. The comparison function $\sqrt r\,J_0(Kr)$, $K^2 = \nu^2 + C_T$, is the regular solution of the majorant equation and has at most $KT/\pi + 1$ zeros in $(0,T]$; since $K - \nu = O(1/\nu)$, the claim follows. $\square$

# Proof of the counting law {#sec.count}

*Proof of Theorem \ref{thm:counting}.* Write $s_1 = \sin T$, $x = L/\nu$, $s = s_1^{d-1}$. We first take $\alpha = a\nu$; replacing $a\sqrt\Lambda$ by $a\nu$ changes $a$ by $O(\nu^{-2})$, which is harmless since $\mathcal N_a$ is monotone in $a$ and the limits are continuous in $a$. All error terms are uniform for $T$ in a compact set $K \subset (0,\pi)\setminus\{\pi/2\}$.

**Step 1: the main term.** We claim
$$\sum_{\ell \ge 0}m_\ell\,\frac\nu\pi\,\sigma\Big(\frac L\nu\Big) = V\nu^d + o(\nu^{d-1}). \tag{5.1}$$
Insert (2.2); the error $O((1+L)^{d-4})$ contributes $o(\nu^{d-1})$. For the leading part apply the trapezoid rule at integer $L$ ($d$ even) or the midpoint rule at half-integer $L$ ($d$ odd) to $g(L) = \frac{2L^{d-2}}{(d-2)!}\frac\nu\pi\sigma(L/\nu)$. The function $\sigma$ is $C^1$ on $(0,1)$, including at $s_1$, with an integrable second derivative, and has a finite one-sided slope at $x = 1$. Therefore $\int|g''| + |g'(0)| + |g'(\nu^-)| = O(\nu^{d-2})$, apart from the endpoint term $\frac12g(0)$, which for $d = 2$ is accounted for by $m_0 = 1$ (half of the generic value $2$) and vanishes for even $d \ge 4$. The integral is
$$\frac{2\nu^d}{\pi(d-2)!}\int_0^1x^{d-2}\sigma(x)\,dx = \frac{2\nu^d}{\pi(d-2)!}\int_0^1x^{d-2}\sqrt{1-x^2}\,dx\int_0^T\sin^{d-1}r\,dr,$$
which is $\nu^d$ times a constant multiple of $|B_T|$; at $T = \pi$ it must be $2\nu^d/d!$, Weyl's constant for the sphere, so it equals $V\nu^d$. Since $V\nu^d - V\Lambda^{d/2} = O(\nu^{d-2})$, the left side of (1.5) equals
$$\nu^{-(d-1)}\sum_\ell m_\ell\Big(n_\ell - \frac\nu\pi\sigma\Big(\frac L\nu\Big)\Big) + o(1). \tag{5.2}$$

**Step 2: sectors to be discarded.** Fix small $\varepsilon > 0$. By Lemma \ref{lem:uniform} the sectors with $x$ within $\varepsilon$ of $0$, $s_1$, $1$ or $s_1\sqrt{1+a^2}$ contribute $O(\varepsilon)$ to (5.2). Sectors with $x \geq X$, for $X = X(a,T)$ large, contribute nothing by Step 5. For the remaining sectors we find the limit of the summand and let $\varepsilon \to 0$ at the end.

**Step 3: sectors that reach the boundary, $\varepsilon \le x \le s_1 - \varepsilon$.** In (4.2) the solution regular at $r = 0$ is the one decaying as $t \to -\infty$. Olver's uniform Airy approximation at the turning point $-t_0$ [Olv97, Chapter 11, Theorem 3.1] holds up to $t_T = \ln\tan(T/2)$, which stays away from $t_0$, and gives
$$F = Cq^{-1/4}\big(\sin\varphi + O(\nu^{-1})\big), \quad F_t = Cq^{1/4}\big(\cos\varphi + O(\nu^{-1})\big), \quad \varphi = \int_{-t_0}^t\sqrt q + \frac\pi4 .$$
At $t = t_T$ we have $\varphi = \nu\sigma(x) + \frac\pi4 + O(\nu^{-1})$ and $\sqrt q = \nu s_1p + O(\nu^{-1})$ with $p = \sqrt{1 - x^2/s_1^2}$. Since
$$\sin T\,\frac{R'(T)}{R(T)} = \frac{F_t}{F} - \frac{d-2}{2}\cos T, \tag{5.3}$$
the condition $R'/R \le -a\nu$ in Lemma \ref{lem:sturm} becomes $\cot\varphi \le -a/p + O(\nu^{-1})$. Counting zeros of $\sin\varphi$ and then the indicator gives
$$n_\ell = \Big\lfloor\frac{\nu\sigma(x)}\pi + \frac34 - \frac1\pi\arctan\frac ap + o(1)\Big\rfloor. \tag{5.4}$$
(Check: $a = 0$ gives the Neumann shift $\frac34$, $a = +\infty$ the Dirichlet shift $\frac14$.)

*Equidistribution.* Direct computation gives, for $x < s_1$,
$$\sigma'(x) = -\arccos\Big(\frac{x\cot T}{\sqrt{1-x^2}}\Big), \qquad \sigma''(x) = \frac{\cot T\,(1-x^2)^{-3/2}}{\sqrt{1 - x^2\cot^2T/(1-x^2)}} .$$
As $T \ne \pi/2$, $\sigma''$ has no zero, and $f(L) = \nu\sigma(L/\nu)/\pi$ satisfies $|f''| \asymp 1/\nu$ on the range considered. The second derivative test of van der Corput [GK91, Theorem 2.2] gives $\sum e^{2\pi ihf(L)} = O_h(\sqrt\nu)$ over any interval of $L$ in this range. By Weyl's criterion the fractional parts of $f(L)$ are equidistributed on every block of $\varepsilon'\nu$ consecutive $L$. On a short block the threshold $\vartheta = \frac34 - \frac1\pi\arctan\frac ap$ is nearly constant, and the mean of $\lfloor f + \vartheta\rfloor - f$ over equidistributed $f$ is $\vartheta - \frac12$. Hence these sectors contribute to (5.2), as $\nu\to\infty$ and then $\varepsilon', \varepsilon \to 0$,
$$\begin{aligned}
&\frac{2}{(d-2)!}\int_0^{s_1}x^{d-2}\Big(\frac14 - \frac1\pi\arctan\frac{a}{\sqrt{1-x^2/s_1^2}}\Big)dx \\
&\qquad = \frac{s}{(d-1)!}\Big(\frac12 - \frac{2(d-1)}\pi\int_0^1y^{d-2}\arctan\frac{a}{\sqrt{1-y^2}}\,dy\Big).
\end{aligned} \tag{5.5}$$

**Step 4: trapped sectors, $T > \pi/2$, $s_1 + \varepsilon \le x \le 1 - \varepsilon$.** Now $t_T > t_0$, and the well $(-t_0,t_0)$ is separated from the boundary by a barrier. Write $\nu = m + c + \delta$ with integer $m$ and $\delta \in (\eta,1-\eta)$; then $\nu - L = j + \frac12 + \delta$ with $j = m - \ell$. Let $\varphi^* = \int_t^{t_0}\sqrt q + \frac\pi4$. Since $\int_{-t_0}^{t_0}\sqrt q\,dt = \pi(A - L) = \pi(\nu - L) + O(\nu^{-1})$, in the well
$$\varphi = \pi(\nu - L) + \frac\pi2 - \varphi^* + O(\nu^{-1}) = \pi(j + 1 + \delta) - \varphi^* + O(\nu^{-1}),$$
$$\sin\varphi = (-1)^{j+1}\big(\sin\pi\delta\cos\varphi^* - \cos\pi\delta\sin\varphi^*\big) + O(\nu^{-1}).$$
By Olver's theorem at $t_0$, the solutions with amplitudes $\sin\varphi^*$ and $\cos\varphi^*$ continue past $t_0$ as the decaying Airy solution and the growing one. The coefficient of the growing one is $\pm\sin\pi\delta + O(\nu^{-1})$, which is bounded away from zero. So near $t_T$ the solution $F$ is a nonzero multiple of a growing solution, with
$$\frac{F_t}{F} = \sqrt{-q}\,\big(1 + O(\nu^{-1})\big) = \nu\sqrt{x^2 - s_1^2}\,\big(1 + O(\nu^{-1})\big). \tag{5.6}$$
Past a point where $F$ and $F_t$ have the same sign and $q<0$, no further zero occurs. Hence $Z_\ell$ equals the number of zeros on the whole line, which is the number of eigenvalues of the full sphere below $\Lambda$ in this sector. These are given by $\nu - L = i + \frac12$, $i = 0, 1, \ldots$, so $Z_\ell = j + 1$. As $\frac\nu\pi\sigma(x) = \nu - L$ here,
$$Z_\ell - \frac\nu\pi\sigma(x) = \frac12 - \delta .$$
The value is the same in all these sectors, and they contribute
$$\frac{2}{(d-2)!}\int_{s_1}^1x^{d-2}dx\,\Big(\frac12 - \delta\Big) = \frac{(1-2\delta)(1-s)}{(d-1)!}. \tag{5.7}$$

**Step 5: the surface term.** Let $x \ge s_1 + \varepsilon$. If $T < \pi/2$ the interval $(-\infty,t_T]$ lies in the region $q < 0$, and if $x \ge 1 + \varepsilon$ this is so for every $T$; the regular solution then has no zeros and the Liouville-Green approximation gives (5.6) with error $O((\nu x)^{-1})$. If $T > \pi/2$ and $x < 1$, use Step 4. By (5.3) the condition $R'/R \le -a\nu$ reads $\sqrt{x^2 - s_1^2} \le -as_1 + o(1)$. For $a \ge 0$ it fails when $x \geq s_1+\varepsilon$ and $\nu$ is large. For $a < 0$ it holds for $x < s_1\sqrt{1+a^2}$ and fails beyond, up to $o(1)$. The contribution is
$$\frac{2}{(d-2)!}\int_{s_1}^{s_1\sqrt{1+a^2}}x^{d-2}dx = \frac{2s}{(d-1)!}\big((1+a^2)^{\frac{d-1}2} - 1\big) \qquad (a < 0). \tag{5.8}$$
Adding (5.5), (5.7) and (5.8) proves (1.5).

**Step 6: all $\delta$.** For $T < \pi/2$ Step 4 is not needed and $\delta$ plays no role, so the limit exists. Let $T > \pi/2$. By (1.5), as $\delta$ runs through $(\eta,1-\eta)$ the values fill, up to $o(1)$, the interval between $s\kappa_d(a) \pm (1-2\eta)(1-s)$, over $(d-1)!$. If $\delta$ is within $\eta$ of an integer, compare $\nu$ with the nearest values $\nu^- < \nu < \nu^+$ at distance at most $2\eta$ for which $\delta\in[\eta,1-\eta]$. Since $\mathcal N_a$ is nondecreasing and $W$ changes by $O(\eta\nu^{d-1})$, the left side of (1.5) at $\nu$ lies between its values at $\nu^\pm$, up to $O(\eta) + o(1)$. Let $\eta \to 0$.

For a fixed coupling $\alpha$, $-\varepsilon\sqrt\Lambda \le \alpha \le \varepsilon\sqrt\Lambda$ for large $\Lambda$; by monotonicity and continuity of $\kappa_d$ at $0$ the limits are those for $a = 0$. This completes the proof. $\square$

A direct floating-point numerical check for four choices of $(d,T,a)$ with $M \le 400$ agrees with (1.5); details are recorded in the accompanying code directory.

# Slopes, dichotomy, continuity {#sec.slopes}

*Proof of Theorem \ref{thm:slopes}(i), (ii).* By (2.3), $a \le \alpha_k/M_k$ if and only if $\mathcal N_a(M_k) - W(M_k^2) \ge 1$. Let $\nu_k^2 = M_k^2 + c^2$ and let $\delta_k$ be the fractional part of $\nu_k - c$. As $M_{k+1} - M_k = O(M_k^{1-d}) \to 0$, the $\delta_k$ are dense in $[0,1]$; more precisely, every $\delta \in (0,1)$ is the limit of $\delta_k$ along a subsequence. So the lower and upper limits in Theorem \ref{thm:counting} are the same along the sequence $\Lambda = M_k^2$.

Let $T < \pi/2$. If $a < a_d$ then $\kappa_d(a) > 0$ and $\mathcal N_a(M_k) - k \to +\infty$, so $\alpha_k/M_k \ge a$ for large $k$. If $a > a_d$, then $\mathcal N_a(M_k) - k \to -\infty$ and $\alpha_k/M_k < a$ for large $k$. This is (i).

Let $T > \pi/2$. If $s\kappa_d(a) > 1 - s$, then $\mathcal N_a(M_k) - k \to +\infty$ and $\alpha_k/M_k \ge a$ eventually; if $s\kappa_d(a) < 1 - s$, it tends to $-\infty$ along a subsequence with $\delta_k$ near $1$, and $\alpha_k/M_k < a$ there. So the lower limit is $\kappa_d^{-1}(1/s - 1)$. In the same way, $\alpha_k/M_k \ge a$ for infinitely many $k$ if $s\kappa_d(a) > -(1-s)$, and for only finitely many if $s\kappa_d(a) < -(1-s)$. If $s > 2/3$, then $1 - 1/s > -1/2$ lies in the range of $\kappa_d$ and the upper limit is as stated. If $s \le 2/3$, then since $\kappa_d(a) > -1/2$ for every $a \in \mathbb{R}$, we have $s\kappa_d(a) + 1 - s > 1 - \tfrac32 s \ge 0$ for all $a$, and the upper limit is $+\infty$. Part (iii) is proved in Section \ref{sec.hemi}. $\square$

![Critical slopes at finite $k$, numerical. (a) $T = 100^\circ$ in $S^2$: the slopes scatter between about $0.4$ and $1.0$, around the limits $0.71$ and $0.79$ of Theorem 1. (b) $T = 150^\circ$: the smallest slopes are about $-0.28$ near $M = 35$, still above their limit $-0.4167$. The convergence is slow.](figures/fig2-critical-slope.png){width=96%}

<!-- audio-description
Figure 2 has two side-by-side panels plotting the critical slope alpha_k(T)/M_k vertically from -1.1 to 2.32 against M_k=(k/V)^(1/2) horizontally for d=2. Panel (a), at T=100 degrees (< T_asymp), shows blue dots scattered around horizontal orange and green lines marking the theoretical liminf (0.71) and limsup (0.79) with a legend in the empty lower-right region. Panel (b), at T=150 degrees (> T_asymp), shows blue dots bounded below by an orange horizontal line at the negative liminf (-0.4167), clipped at 1.95 with a label above the clipped points stating limsup is plus infinity.
-->

Figure 2 illustrates the slow rate at which the finite-index slopes settle onto the asymptotic envelope of Theorem \ref{thm:slopes}(ii): even at $k = 1200$ ($M_k \approx 35$ to $45$), the oscillation band at $T = 100^\circ$ still extends well outside $[0.71, 0.79]$, and at $T = 150^\circ$ the lowest slopes around $M_k \approx 35$ remain above the theoretical lower limit $-0.4167$ while upper values already escape past the vertical clip.

*Proof of Corollary \ref{cor:dichotomy}.* Note that $1/s - 1 < 1/2$ if and only if $s > 2/3$, which for $T > \pi/2$ means $T < T_{\mathrm{asymp}}(d)$. For $T < T_{\mathrm{asymp}}(d)$, $T \ne \pi/2$, the lower limit of $\alpha_k/M_k$ is therefore positive and finite. Hence $\alpha_k \to +\infty$, and infinitely many $\alpha_k$ are finite, since the lower limit of $\alpha_k/M_k$ is finite; therefore the infimum in (1.3) is attained. The last claim of (i) is a restatement of $\alpha_k \to +\infty$. At $T = \pi/2$, $\alpha^* \ge 0$ by Theorem \ref{thm:hemi}. For $T > T_{\mathrm{asymp}}(d)$ the lower limit is negative, so $\alpha_k \to -\infty$ along a subsequence, which gives (ii).

For (iii), $\alpha^*(d,\cdot)$ is an infimum of continuous functions, hence upper semicontinuous. Let $K$ be a compact interval in $(0,T_{\mathrm{asymp}}(d))\setminus\{\pi/2\}$. There is $a > 0$ with $s\kappa_d(a) > 1 - s$ on $K$ if $K$ lies beyond $\pi/2$, and with $\kappa_d(a) > 0$ if it lies before. By the uniformity in Theorem \ref{thm:counting}, which Step 6 preserves, $\alpha_k(T) \ge aM_k(T)$ for all $T \in K$ and $k \ge k_0(K)$. Upper semicontinuity bounds $\alpha^*$ above on $K$. So on $K$ the infimum is a minimum over a fixed finite set of indices, and a finite minimum of continuous functions with values in $(-\infty,+\infty]$ is continuous. $\square$

![The semiclassical threshold $T_{\mathrm{asymp}}(d,a)$ against $a$ for several dimensions. Below the curve the count exceeds Weyl's term for all large $\Lambda$ at coupling $a\sqrt\Lambda$; above it the excess changes sign infinitely often, or is negative.](figures/fig3-semiclassical-threshold.png){width=82%}

<!-- audio-description
Figure 3 plots the semiclassical threshold angle T_asymp(d,a) in degrees from 86 to 172 against the scaled Robin slope a from -1.85 to 0.95 for dimensions d=2 (blue), d=3 (orange), d=5 (green), and d=10 (purple). All four curves decrease monotonically from left to right and terminate in circular markers on the horizontal line T=90 degrees at a=a_d.
-->

Figure 3 illustrates how the semiclassical threshold $T_{\mathrm{asymp}}(d,a)$ interpolates between the fixed-coupling cutoff at $a = 0$ and the sub-hemispherical limit $a_d$ as $T \downarrow \pi/2$, while compressing toward the equator as $d$ grows. At the dividing angle $T = \pi/2$ itself, every angular sector becomes coherent simultaneously and requires a separate analysis.

# The hemisphere {#sec.hemi}

**Secular equation.** At $T = \pi/2$ the regular solution is $R = \sin^{-(d-2)/2}r\;P^{-L}_{\nu-1/2}(\cos r)$. The values of the Legendre function and its derivative at $0$ [DLMF24, 14.5.1 and 14.5.2] give, with $g(z) = \Gamma(z+\frac12)/\Gamma(z)$,
$$\alpha = -2\,g(z_1)\,g(z_2)\cot(\pi z_2), \qquad z_1 = \tfrac12(\nu + L + \tfrac12), \quad z_2 = \tfrac12(\nu - L + \tfrac12).$$
Write $\nu = m + c + \delta$. For $\alpha > 0$ the solutions are exactly those with $m \ge \ell$, $m \equiv \ell \pmod 2$, $\delta \in (0,1)$, and
$$\alpha = G(\nu,L)\tan\frac{\pi\delta}2, \qquad G(\nu,L) = 2g(z_1)g(z_2). \tag{7.1}$$
Indeed, $z_2 = (m - \ell + 1 + \delta)/2$, and for $m - \ell$ even $-\cot\pi z_2 = \tan(\pi\delta/2)$, while for $m - \ell$ odd the right side would be negative. The function $G$ increases in $\nu$. For $\alpha = 0$ we get $\delta = 0$ and the Neumann eigenvalues $m(m+d-1)$, with cluster $m$ made of all $\ell \le m$ of the same parity. For $\alpha > 0$ each cluster moves up but stays below the next one. For $d = 2$, equation (7.1) is due to Rudnick and Wigman [RW22].

```{=latex}
\begin{lemma}\label{lem:G}
```
$G(\nu,L) > \sqrt{\nu^2 - L^2}$, and at fixed $\alpha > 0$ and $m$, the shift $\delta$ increases with $\ell$.

```{=latex}
\end{lemma}
```

<!-- statement
id: L4
label: PROVED
-->

*Proof of Lemma \ref{lem:G}.* Watson's inequality [Wat59] (see also Qi [Qi10, (5.5)]) says $g(z) > \sqrt{z - \frac14}$ for $z > \frac14$; apply it to $z_1$ and $z_2$. By $\Gamma(z+1) = z\Gamma(z)$,
$$\frac{G(\nu,L+2)}{G(\nu,L)} = \frac{\nu^2 - (L+\frac32)^2}{\nu^2 - (L+\frac12)^2} < 1 .$$
So $G$ decreases as $\ell$ increases by $2$, and $\delta$ increases. $\square$

**Room.** The number of eigenvalues in clusters below $m$ is $k_m = \binom{m+d-1}d$. With $n = m + c$,
$$d!\,k_m = \prod_{i=0}^{d-1}(n + i - c). \tag{7.2}$$
Pairing $i$ with $d-1-i$, $(d!k_m)^2 = \prod_i(n^2 - (i-c)^2)$, and each factor is at least $n^2 - c^2 = m(m+d-1)$. Hence
$$\rho_{d,m} := (d!\,k_m)^{2/d} - m(m+d-1) \ge 0, \tag{7.3}$$
with equality for all $m$ if $d = 2$, and strict inequality for $d \ge 3$, $m \ge 1$. As $m \to \infty$, $\rho_{d,m} \to c^2 - (d^2-1)/12 = (d-1)(d-2)/6$.

*Proof of Theorem \ref{thm:hemi}.* By (7.3) all $\alpha_k(\pi/2) \ge 0$, because an index $k$ in cluster $m\ge1$ has $k \ge k_m$ and Neumann eigenvalue $m(m+d-1) \le (d!k_m)^{2/d} \le M_k^2$. For $d = 2$ equality holds at $k = k_m$, in particular at $k = 1$; since $\lambda_k$ is strictly increasing in $\alpha$, $\alpha_{k_m} = 0$. This proves (i).

Let $d \ge 3$. For the upper bound, by Lemma \ref{lem:G} the lowest eigenvalue of cluster $m$ has $\ell \in \{0,1\}$ and index $k_m$. At $\alpha_{k_m}$ its shift satisfies $2n\delta + \delta^2 = \rho_{d,m}$. As $L = O(1)$ and $m \to \infty$, $G \sim \nu$, so (7.1) gives $\alpha_{k_m} \sim (\pi/2)n\delta \to \pi(d-1)(d-2)/24$.

For positivity, note first that each $\alpha_k > 0$, $k \ge 1$, by strictness in (7.3). It remains to bound $\alpha_k$ below for large $k$. Let $0 < \alpha \le 1$ and take an eigenvalue in cluster $m$ with angular index $\ell$. From (7.1), $\delta \le 2\alpha/(\pi G)$, so its shift $2n\delta + \delta^2$ is at most $C\alpha n/G + C \alpha^2/G^2$. If $\ell \le m/2$, then $G \ge c'n$ by Lemma \ref{lem:G}, the shift is at most $C\alpha$, and the room is at least $\rho_{d,m} \ge \rho > 0$. If $\ell > m/2$, then $G^2 \ge (\nu - L)(\nu + L) \ge \nu/2$ gives a shift of at most $C\alpha\sqrt m$. But at least $c''m^{d-1}$ eigenvalues of the cluster precede this one, so the room is at least
$$\big(d!(k_m + c''m^{d-1})\big)^{2/d} - m(m+d-1) \ge c'''m$$
for large $m$. So for $\alpha$ small enough, independent of $k$, and $k \ge k_0$, the shift is less than the room, which means $\alpha_k > \alpha$. With the finitely many $k < k_0$, $\alpha^* > 0$. $\square$

*Proof of Theorem \ref{thm:slopes}(iii).* All $\alpha_k(\pi/2) \ge 0$, and $\alpha_{k_m}$ is bounded: it is $0$ for $d = 2$ and converges for $d \ge 3$. $\square$

*Proof of Theorem \ref{thm:hemi3}.* Let $d = 3$; then $c = 1$, $n = m + 1$, $L = \ell + 1/2$, and $k_m = (n^3-n)/6$. For $d = 3$ the radial function of sector $\ell = 1$ is elementary, $R(r) = (\nu\cos\nu r - \cot r\sin\nu r)/\sin r$, so $R(\pi/2) = \nu\cos(\pi\nu/2)$ and $R'(\pi/2) = -(\nu^2-1)\sin(\pi\nu/2)$, giving
$$\alpha = -\frac{R'(\pi/2)}{R(\pi/2)} = \frac{\nu^2-1}\nu\tan\frac{\pi\nu}2 .$$
The eigenvalue $\lambda_1$ at small $\alpha > 0$ is the first of cluster $m = 1$, which has only $\ell = 1$, and $M_1^2 = 6^{2/3}$. This gives the formula for $\alpha_1$. Let $\alpha_1$ denote this number, $\alpha_1 < 0.186164$, and put $A = 4\alpha_1/\pi < 0.23704$. We show $\lambda_k(\alpha_1) \le M_k^2$ for all $k \ge 1$.

Consider cluster $n \ge 2$ and angular index $\ell$. Since $\sum_{\ell' < \ell,\,\ell' \equiv \ell}(2\ell'+1) = \ell(\ell-1)/2$, all indices $k$ in this group satisfy $6k \ge n^3 - n + 3\ell(\ell-1)$. The eigenvalue is $n^2 - 1 + 2n\delta + \delta^2$ with $\delta \le (2/\pi)(\alpha_1/G) = A/(2G)$. So it suffices that
$$\frac{An}G + \frac{A^2}{4G^2} \le (6k)^{2/3} - n^2 + 1. \tag{7.4}$$
By the mean value theorem, and as the argument stays below $(n+1)^3$, the right side is at least
$$\rho_n + \frac{2\ell(\ell-1)}{n+1}, \qquad \rho_n = 1 - \frac{1 - (1-y)^{2/3}}y, \quad y = n^{-2}.$$
The quotient is a chord slope of the convex function $1 - (1-y)^{2/3}$, so $\rho_n$ increases with $n$, and $\rho_n \ge \rho_2 = 6^{2/3} - 3 > 0.3019$.

*Case $\ell + 1/2 \le n/2$, $n \ge 3$.* Then $G > \sqrt{n^2 - n^2/4} = (\sqrt3/2)n$, and the left side of (7.4) is below $2A/\sqrt3 + A^2/27 < 0.2759 < \rho_2$.

*Case $\ell + 1/2 > n/2$, $n \ge 6$.* Then $\ell \ge n/2$ and $\ell(\ell-1) \ge n(n-2)/4$, while $G^2 > n^2 - (n-1/2)^2 = n - 1/4$. The left side is at most $0.2422\sqrt n + 0.0025$, and the right side at least $0.3019 + n(n-2)/(2(n+1)) \ge 0.3019 + 0.2857n$.

*The cases $n = 3, 4, 5$.* The certificate checks (7.4) with $G$ replaced by $\sqrt{n^2-L^2}$ for every $\ell \equiv n - 1 \pmod 2$ with $0 \le \ell \le n - 1$. It does so for all $3 \le n \le 400$; the least margin is $0.0694\ldots$, at $n = 4$, $\ell = 1$.

*The case $n = 2$.* Only $\ell = 1$ occurs, with $k = 1, 2, 3$, and one common eigenvalue. Equality holds at $k = 1$ by definition of $\alpha_1$, and the others have more room. $\square$

![The hemisphere. The critical couplings $\alpha_k(\pi/2)$ on $S^3$ (numerical) with their minimum at $k = 1$, and the bound $\pi/12$ reached in the limit $k = k_m$, $m \to \infty$.](figures/fig4-hemisphere.png){width=86%}

<!-- audio-description
Figure 4 plots the critical couplings alpha_k(pi/2) for d=3 vertically from 0.05 to 1.2 against the eigenvalue index k from 1 to 600 horizontally. Blue dots appear in vertical cluster columns whose lowest points approach the horizontal dashed green line at pi/12 near 0.2618, while the global minimum at k=1 lies on the solid orange horizontal line labeled alpha_1 = alpha*(3, pi/2) = 0.18616...
-->

Figure 4 displays this cluster hierarchy on the three-dimensional hemisphere: the lowest coupling in each cluster approaches the asymptotic level $\pi/12 \approx 0.2618$ from below, leaving the first mode at $k = 1$ cleanly isolated as the global minimum $\alpha^*(3,\pi/2)$.

# High dimension {#sec.highd}

*Proof of Proposition \ref{prop:highd}.* In (1.4) with $a = b/\sqrt d$ substitute $x = e^{-t/(d-1)}$. Then $(d-1)x^{d-2}dx$ becomes $e^{-t}dt$, and $d(1-x^2) \to 2t$. By dominated convergence the integral term tends to
$$-\frac2\pi\int_0^\infty e^{-t}\arctan\frac b{\sqrt{2t}}\,dt .$$
Let $b > 0$. With $t = u^2/2$ and integration by parts,
$$\frac2\pi\int_0^\infty e^{-t}\arctan\frac b{\sqrt{2t}}\,dt = 1 - \frac{2b}\pi\int_0^\infty\frac{e^{-u^2/2}}{u^2+b^2}\,du = 1 - e^{b^2/2}\,\mathrm{erfc}\frac b{\sqrt2} .$$
This gives $\kappa_\infty(b)$. For $b < 0$ the integral is odd and the last term of (1.4) tends to $2(e^{b^2/2} - 1)$; with $\mathrm{erfc}(-y) = 2 - \mathrm{erfc}(y)$ the same formula results. The function $e^{b^2/2}\mathrm{erfc}(b/\sqrt2)$ is strictly decreasing from $+\infty$ to $0$, since each $\kappa_d$ is decreasing and, for $b>0$, $\int_0^\infty e^{-t}\arctan(b/\sqrt{2t})dt$ is strictly increasing, while for $b < 0$ both factors decrease. So $\kappa_\infty$ has one zero $b^*$, and monotone functions converging pointwise to a strictly monotone limit have converging zeros: $\sqrt d\,a_d \to b^*$. Finally $\sin^{d-1}T = (1 + \kappa_d)^{-1}$ with $T = \frac\pi2 + \tau$ gives $(d-1)\ln\cos\tau = -\ln(1+\kappa_d)$, hence $\tau^2 \sim 2\ln(1+\kappa_\infty(b))/(d-1)$. $\square$

# Certification {#sec.cert}

The numerical statements in Theorem \ref{thm:hemi3} and Proposition \ref{prop:cert} are proved by a standalone interval-arithmetic C99 program that evaluates all elementary and special functions from convergent series with explicit remainder bounds, widening every basic IEEE-754 arithmetic operation outward and calling no function of the C mathematical library. Table 2 summarizes the five sections of the certificate.

| Section | Statement checked |
|:--|:-----------|
| A | $\alpha_1(\pi/2)$ on $S^3$ lies in $[0.186163058418265, 0.186163058418319]$; $\rho_2 > 2A/\sqrt3 + A^2/27$; inequality (7.4) for $3 \le n \le 400$ |
| B | enclosures of $\alpha_1(T)$ on $S^2$ from the hypergeometric power series, together with Lemma \ref{lem:first} |
| C | enclosures of $\alpha_1(T)$ on $S^3$ from the elementary radial function, together with Lemma \ref{lem:first} |
| D | $\kappa_2(3/4) = 0$, and sign-change enclosures of $a_3$ and $b^*$ |
| E | enclosures of $T_{\mathrm{asymp}}(2,a)$ and $T_{\mathrm{asymp}}(3,a)$ |

: Sections of the interval certificate.

In sections B and C the enclosed quantity is $-R_1'(T)/R_1(T)$ for the sector $\ell = 1$ at $\Lambda = M_1^2$, which equals $\alpha_1(T)$ whenever $\lambda_1$ is attained in sector $\ell = 1$ at that energy. The next lemma gives the exact check verified by the certificate at every angle in Table 1 except $d = 2$, $T = 90^\circ$ (where $\alpha_1(90^\circ) = 0$ is exact by Theorem \ref{thm:hemi}).

```{=latex}
\begin{lemma}\label{lem:first}
```
Let $\Lambda = M_1^2 = V^{-2/d}$, and let $R_\ell$ be the regular radial solution of sector $\ell$ at energy $\Lambda$. Suppose $R_1$ has no zero in $(0,T]$, and write $\alpha_* = -R_1'(T)/R_1(T)$. Suppose moreover that either:

(a) $R_0$ has no zero in $(0,T)$, or

(b) $R_0$ has exactly one zero in $(0,T)$, $R_0(T) \ne 0$, and $-R_0'(T)/R_0(T) \le \alpha_*$.

Then $\alpha_1(T) = \alpha_*$.

```{=latex}
\end{lemma}
```

<!-- statement
id: L5
label: PROVED
-->

*Proof of Lemma \ref{lem:first}.* Since $N(\Lambda;\alpha) \ge 2$ if and only if $\lambda_1(\alpha) \le \Lambda$, we must show that $N(\Lambda;\alpha_*) \ge 2$ and $N(\Lambda;\alpha) \le 1$ for every $\alpha > \alpha_*$. For any two sectors $\ell_2 > \ell_1 \ge 0$, the Wronskian $W(r) = \sin^{d-1}r\,(R_{\ell_2}'(r)R_{\ell_1}(r) - R_{\ell_2}(r)R_{\ell_1}'(r))$ satisfies $W(0^+) = 0$ and
$$W'(r) = \frac{\ell_2(\ell_2+d-2) - \ell_1(\ell_1+d-2)}{\sin^2 r}\,R_{\ell_1}(r)R_{\ell_2}(r)\sin^{d-1}r .$$
Since $R_1 > 0$ on $(0,T]$, Sturm comparison implies that for every $\ell \ge 2$, $R_\ell$ has no zero in $(0,T]$ and $W(T) > 0$, whence $R_\ell'(T)/R_\ell(T) > R_1'(T)/R_1(T) = -\alpha_*$. By Lemma \ref{lem:sturm}, $n_\ell(\Lambda;\alpha) = 0$ for all $\ell \ge 2$ and all $\alpha \ge \alpha_*$. Likewise $n_1(\Lambda;\alpha_*) = 1$ (with multiplicity $m_1 = d \ge 2$) and $n_1(\Lambda;\alpha) = 0$ for every $\alpha > \alpha_*$.

It remains to evaluate $n_0(\Lambda;\alpha)$ by Lemma \ref{lem:sturm}. In case (a), if $R_0(T) = 0$ then $n_0(\Lambda;\alpha) = 1$ for all $\alpha$; if $R_0(T) \ne 0$ then $R_0 > 0$ on $(0,T]$, so the Wronskian with $\ell_2 = 1$ and $\ell_1 = 0$ yields $R_0'(T)/R_0(T) < R_1'(T)/R_1(T) = -\alpha_*$, hence $n_0(\Lambda;\alpha) \le 1$ for all $\alpha$ and $n_0(\Lambda;\alpha_*) = 1$. In case (b), $Z_0 = 1$ and $R_0'(T)/R_0(T) \ge -\alpha_*$, so for every $\alpha > \alpha_*$ we have $R_0'(T)/R_0(T) > -\alpha$ and therefore $n_0(\Lambda;\alpha) = 1$, while $n_0(\Lambda;\alpha_*) \ge 1$. In both cases $N(\Lambda;\alpha_*) = n_0(\Lambda;\alpha_*) + d \ge 3$ and $N(\Lambda;\alpha) = n_0(\Lambda;\alpha) \le 1$ for all $\alpha > \alpha_*$. Therefore $\alpha_1(T) = \alpha_*$. $\square$

*Proof of Proposition \ref{prop:cert}.* The certificate verifies the hypotheses of Lemma \ref{lem:first} at every angle of sections B and C (every entry of Table 1 except $d = 2$, $T = 90^\circ$, which is exact by Theorem \ref{thm:hemi}) directly from the radial formulas. On $S^2$, with $x = \sin^2(r/2)$ and $\Lambda = 1/x_T < 6$, the series $R_1(r)/\sin r = \sum_{j\ge 0} c_j x^j$ has ratio $c_{j+1}/c_j = 1 - \Lambda/((j+1)(j+2)) > 0$ for all $j \ge 1$, so $R_1(r)/\sin r$ is monotone on $[0, x_T]$ and verifying its positive value at $x_T$ proves $Z_1 = 0$. Similarly $R_0(r) = \sum_{j\ge 0} d_j x^j$ has ratio $d_{j+1}/d_j = (j(j+1)-\Lambda)/(j+1)^2$: when $\Lambda < 2$ ($T > \pi/2$), $d_j < 0$ for all $j \ge 1$, so $R_0$ is strictly decreasing and $R_0(T) < 0$ proves $Z_0 = 1$; when $2 < \Lambda < 6$ ($T < \pi/2$), $d_j > 0$ for all $j \ge 2$, so $R_0$ is convex in $x$, and checking $R_0(T) > 0$ and $R_0'(T) < 0$ proves $Z_0 = 0$. On $S^3$, $R_0(r) = \sin(\nu r)/\sin r$, and we normalize the $\ell = 1$ radial solution to be positive near $r = 0$ by setting $R_1(r) = -R_0'(r) = (\cot r\sin(\nu r) - \nu\cos(\nu r))/\sin r$ (opposite in sign to the $R$ written in the proof of Theorem \ref{thm:hemi3}, which leaves $-R'/R$ unchanged). Then $g(r) = \cos r\sin(\nu r) - \nu\sin r\cos(\nu r) = \sin^2 r\,R_1(r)$ satisfies $g'(r) = \Lambda\sin r\sin(\nu r)$, which is positive on $(0,\pi/\nu)$ and negative on $(\pi/\nu, 2\pi/\nu)$; hence checking $\nu T < 2\pi$ and $g(T) > 0$ proves $Z_1 = 0$ and $Z_0 \le 1$, and whenever $\pi < \nu T < 2\pi$ the certificate verifies $-R_0'(T)/R_0(T) < \alpha_*$. Sections D and E enclose $a_3$, $b^*$, and the threshold angles $T_{\mathrm{asymp}}(d,a)$ by strict sign changes of $\kappa_3$ and $\kappa_\infty$ and outward-rounded interval evaluation of the closed forms in Lemma \ref{lem:kappa}. All 24 checks pass with zero failures. $\square$

# Concluding remarks {#sec.conc}

We have established the sharp asymptotic phase diagram of Pólya's upper eigenvalue inequality for the Robin Laplacian on geodesic caps $B_T \subset S^d$ across all dimensions $d \ge 2$ and couplings $\alpha \in \mathbb{R}$. Because every eigenvalue $\lambda_k(\alpha)$ increases strictly with $\alpha$, the admissible region at fixed cap radius $T$ is the exact half-line $\alpha \le \alpha^*(d,T) := \inf_{k \ge 1}\alpha_k(T)$. The geometry of the equator splits this phase diagram into three regimes. Below the hemisphere ($T < \pi/2$), every ray meets the boundary and the critical slopes converge to the Euclidean boundary constant $a_d = \kappa_d^{-1}(0) > 0$. Beyond the hemisphere ($T > \pi/2$), modes trapped in the equatorial band $\{\sin r > \sin T\}$ remain exponentially close to full-sphere clusters and inject the coherent sawtooth $(1-2\delta)(1-s)/(d-1)!$ into the two-term counting law, driving the finite/infinite dichotomy at $T_{\mathrm{asymp}}(d) = \pi - \arcsin((2/3)^{1/(d-1)})$: past $T_{\mathrm{asymp}}(d)$, no attractive coupling, however strong, restores the inequality. At the hemisphere itself ($T = \pi/2$), every mode is coherent, yielding $\alpha^*(2,\pi/2) = 0$ and the sharp positive threshold $\alpha^*(3,\pi/2) = \alpha_1(\pi/2) = 0.186163058418\ldots$ in dimension three, with $\alpha^*(d,\pi/2) > 0$ for all $d \ge 3$.

The main limitations of the present theorems are clear. The critical boundary angle $T = T_{\mathrm{asymp}}(d)$ itself is not settled, and away from the hemisphere we do not have an exact closed-form value for $\alpha^*(d,T)$ (where numerical computations indicate that the admissible radius set $\{T : \alpha \le \alpha^*(d,T)\}$ need not be an interval for fixed negative $\alpha$).

# Code and data {#sec.code}

The code and data are archived at https://github.com/mik-tf/critical-robin-couplings-for-polya-s-inequality-on-geodesic-spherical-caps (DOI: 10.5281/zenodo.25641778).

All source code, certificate transcripts, verification scripts, and figure scripts accompany this paper in the `code/` directory (MIT-licensed):

- `code/cert_robin.c`: standalone zero-libm C99 interval-arithmetic certifier proving all 24 numerical checks in Theorem \ref{thm:hemi3} and Proposition \ref{prop:cert}, including the Lemma \ref{lem:first} hypotheses at every angle of Table 1 except $d = 2$, $T = 90^\circ$ (exact by Theorem \ref{thm:hemi}), and seven built-in sabotage modes (`1` to `7`, all rejected with exit code `1`).
- `code/verify_cert.sh`: reproducible build and audit script compiling `cert_robin.c` with `-std=c99 -Wall -Wextra -mfpmath=sse -msse2 -mno-fma -fno-fast-math -ffp-contract=off -fno-builtin` at both `-O2` and `-O0`, verifying `0` FMA, `0` hardware square-root, `0` x87, and `0` `libm` calls via `objdump` and `ldd`, confirming byte-identical `-O0 == -O2` output, running all seven sabotage checks, and generating `code/SHA256SUMS`.
- Archived certificate outputs (`code/cert_robin.txt` and `code/cert_robin_sabotage.txt`), binary audit log (`code/cert_audit.log`), and SHA-256 digests (`code/SHA256SUMS`).
- `code/verify_mpmath.py`: independent 30-digit `mpmath` cross-check using hypergeometric functions and adaptive quadrature (`0` mismatches).
- `code/check_counting_law.c` and `code/check_counting_law.txt`: floating-point Numerov check of Theorem \ref{thm:counting} up to $M = 400$ (illustrative check, not used in any proof).
- `code/generate_figures.py`: Python script reproducing Figures 1-4 in `figures/`.

To reproduce the full certificate audit from the `code/` directory, run `bash verify_cert.sh` followed by `python3 verify_mpmath.py`.

# Use of AI {#sec.ai .unnumbered}

Claude (Anthropic) and Gemini (Google) were used in December 2026, under the author's direction, for exploratory computation, derivations, code, checks, literature search and drafting.

# References {#sec.refs .unnumbered}

- **[BFK17]** D. Bucur, P. Freitas, and J. Kennedy, *The Robin problem*, in *Shape Optimization and Spectral Theory*, ed. A. Henrot, De Gruyter, Berlin, 2017, pp. 78-119, doi:10.1515/9783110550887-004.
- **[BL26]** M. Baur and S. Larson, *Robin counting functions on cuboids in the critical scaling regime*, arXiv:2609.02297 (2026).
- **[CH26]** D. Chen and G. Huang, *A sharp bound for the second Robin eigenvalue in simply connected space forms*, arXiv:2612.28981 (2026).
- **[Col22]** N. Coleman, *Pólya's eigenvalue conjecture is false for spheres*, arXiv:2209.12671 (2022).
- **[DK10]** D. Daners and J. B. Kennedy, *On the asymptotic behaviour of the eigenvalues of a Robin problem*, Differential Integral Equations **23** (2010), no. 7-8, 659-669, doi:10.57262/die/1356019189.
- **[DLMF24]** F. W. J. Olver, A. B. Olde Daalhuis, D. W. Lozier, B. I. Schneider, R. F. Boisvert, C. W. Clark, B. R. Miller, B. V. Saunders, H. S. Cohl, and M. A. McClain, eds., *NIST Digital Library of Mathematical Functions*, https://dlmf.nist.gov/, Release 1.2.2 (2024).
- **[EMP14]** P. Exner, A. Minakov, and L. Parnovski, *Asymptotic eigenvalue estimates for a Robin problem with a large parameter*, Port. Math. **71** (2014), no. 2, 141-156, doi:10.4171/pm/1945.
- **[FG12]** R. L. Frank and L. Geisinger, *Semi-classical analysis of the Laplace operator with Robin boundary conditions*, Bull. Math. Sci. **2** (2012), no. 2, 281-319, doi:10.1007/s13373-012-0028-5.
- **[FL25]** R. L. Frank and S. Larson, *Riesz means asymptotics for Dirichlet and Neumann Laplacians on Lipschitz domains*, Invent. Math. **241** (2025), no. 3, 999-1079, doi:10.1007/s00222-025-01352-x.
- **[FLPS23]** N. Filonov, M. Levitin, I. Polterovich, and D. A. Sher, *Pólya's conjecture for Euclidean balls*, Invent. Math. **234** (2023), no. 1, 129-169, doi:10.1007/s00222-023-01198-1.
- **[FLPS25]** N. Filonov, M. Levitin, I. Polterovich, and D. A. Sher, *Pólya's conjecture for Dirichlet eigenvalues of annuli*, J. London Math. Soc. **113** (2026), doi:10.1112/jlms.70425 (arXiv:2505.21737).
- **[FLPS26]** N. Filonov, M. Levitin, I. Polterovich, and D. A. Sher, *Pólya's conjecture for higher-dimensional Neumann balls*, arXiv:2607.29305 (2026).
- **[FMS25]** P. Freitas, J. Mao, and I. Salavessa, *Pólya-type inequalities on spheres and hemispheres*, Ann. Inst. Fourier **75** (2025), no. 3, 979-1051, doi:10.5802/aif.3657.
- **[FrL20]** P. Freitas and R. S. Laugesen, *From Steklov to Neumann and beyond, via Robin: the Szegő way*, Canad. J. Math. **72** (2020), no. 4, 1024-1043, doi:10.4153/s0008414x19000154.
- **[FrL21]** P. Freitas and R. S. Laugesen, *From Neumann to Steklov and beyond, via Robin: the Weinberger way*, Amer. J. Math. **143** (2021), no. 3, 969-994, doi:10.1353/ajm.2021.0024.
- **[GK91]** S. W. Graham and G. Kolesnik, *Van der Corput's Method of Exponential Sums*, London Math. Soc. Lecture Note Ser. **126**, Cambridge Univ. Press, 1991, doi:10.1017/CBO9780511661976.
- **[Ivr80]** V. Ya. Ivrii, *Second term of the spectral asymptotic expansion of the Laplace-Beltrami operator on manifolds with boundary*, Funct. Anal. Appl. **14** (1980), no. 2, 98-106, doi:10.1007/bf01086550.
- **[KKR16]** A. Kachmar, P. Keraval, and N. Raymond, *Weyl formulae for the Robin Laplacian in the semiclassical limit*, Confluentes Math. **8** (2016), no. 2, 39-57, doi:10.5802/cml.32.
- **[Li26a]** Y. Li, *Pólya's Conjecture for the Neumann Eigenvalues on Euclidean Balls*, arXiv:2607.25958 (2026).
- **[Li26b]** Y. Li, *Pólya's conjecture for Dirichlet eigenvalues of spherical shells and Aharonov-Bohm annuli*, arXiv:2610.27707 (2026).
- **[LL25]** J. J. Langford and R. S. Laugesen, *Maximizing the second Robin eigenvalue of simply connected curved membranes*, Comput. Methods Funct. Theory **25** (2025), no. 1, 83-117, doi:10.1007/s40315-023-00516-1.
- **[LP08]** M. Levitin and L. Parnovski, *On the principal eigenvalue of a Robin problem with a large parameter*, Math. Nachr. **281** (2008), no. 2, 272-281, doi:10.1002/mana.200510600.
- **[LPV26]** M. Levitin, I. Polterovich, and D. Vinokurov, *Sharp upper bounds for Robin eigenvalues*, arXiv:2612.32111 (2026).
- **[Olv97]** F. W. J. Olver, *Asymptotics and Special Functions*, AKP Classics, A K Peters, Wellesley, MA, 1997 (reprint of the 1974 Academic Press ed.), doi:10.1201/9781439864548.
- **[Per26]** M. Perreault, *The Sharp Pólya Radius for Geodesic Caps: Dirichlet and Neumann on the Two-Sphere, Dirichlet on the Three-Sphere*, v1.0.1, Zenodo (2026), doi:10.5281/zenodo.25571365.
- **[Pol61]** G. Pólya, *On the eigenvalues of vibrating membranes*, Proc. London Math. Soc. (3) **11** (1961), 419-433, doi:10.1112/plms/s3-11.1.419.
- **[Qi10]** F. Qi, *Bounds for the ratio of two gamma functions*, J. Inequal. Appl. **2010** (2010), Art. ID 493058, 84 pp., doi:10.1155/2010/493058.
- **[RW22]** Z. Rudnick and I. Wigman, *On the Robin spectrum for the hemisphere*, Ann. Math. Qué. **46** (2022), no. 1, 121-137, doi:10.1007/s40316-021-00155-9.
- **[SV97]** Yu. Safarov and D. Vassiliev, *The Asymptotic Distribution of Eigenvalues of Partial Differential Operators*, Transl. Math. Monogr. **155**, Amer. Math. Soc., Providence, RI, 1997, doi:10.1090/mmono/155.
- **[Wat59]** G. N. Watson, *A note on gamma functions*, Math. Notes **42** (1959), 7-9, doi:10.1017/s0950184300003207.

