"""Figures for the Robin caps paper.  Floating point; illustrations only, no proof uses them."""
import os
import sys
import numpy as np
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
from math import comb
from scipy.integrate import quad
from scipy.optimize import brentq

OUT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "figures")
C = ["#1b4f8a", "#c1531b", "#2f7d4f", "#7a4a9e"]
plt.rcParams.update({"font.family": "serif", "mathtext.fontset": "cm", "font.size": 11, "axes.spines.top": False,
                     "axes.spines.right": False, "legend.frameon": False, "axes.grid": True, "grid.color": "#e6e6e6",
                     "grid.linewidth": 0.6, "axes.axisbelow": True})
V = lambda d, T: (1 - np.cos(T)) / 2 if d == 2 else (2 * T - np.sin(2 * T)) / (6 * np.pi)


def alpha_k(d, T, ks, h=0.012):
    """Critical couplings alpha_k(T): regular solution of P_tt = Q P (RK4), zeros by sign changes, all sectors at once."""
    ks = np.asarray(ks, float)
    M = (ks / V(d, T)) ** (1 / d)
    nu = np.sqrt(M * M + ((d - 1) / 2) ** 2)
    lmax = int(1.5 * M.max()) + 8
    ell = np.arange(lmax + 1)
    L = ell + (d - 2) / 2
    mult = np.array([1 if l == 0 else (2 if d == 2 else comb(l + d - 1, d - 1) - (comb(l + d - 3, d - 1) if l > 1 else 0)) for l in ell])
    N, Lg = np.meshgrid(nu, L, indexing="ij")
    t1 = np.log(np.tan(T / 2))
    t0 = np.log(1e-3 / nu.max())
    n = int((t1 - t0) / min(h, 0.3 / lmax)) + 1
    dt = (t1 - t0) / n
    P = np.ones_like(Lg); D = Lg.copy(); Z = np.zeros(Lg.shape, int); t = t0
    q = lambda t: Lg ** 2 - (N ** 2 - .25) / np.cosh(t) ** 2
    Qa = q(t)
    for i in range(n):
        Qm = q(t + dt / 2); Qb = q(t + dt)
        k1, l1 = D, Qa * P
        k2, l2 = D + dt / 2 * l1, Qm * (P + dt / 2 * k1)
        k3, l3 = D + dt / 2 * l2, Qm * (P + dt / 2 * k2)
        k4, l4 = D + dt * l3, Qb * (P + dt * k3)
        new = P + dt / 6 * (k1 + 2 * k2 + 2 * k3 + k4); D = D + dt / 6 * (l1 + 2 * l2 + 2 * l3 + l4)
        Z += (new > 0) != (P > 0); P = new; Qa = Qb; t += dt
        if i % 200 == 199:
            m = np.abs(P) + np.abs(D); P = P / m; D = D / m
    al = -(D / P) / np.sin(T) + (d - 2) / 2 / np.tan(T)
    res = np.empty(len(ks))
    for i, k in enumerate(ks):
        need = k + 1 - (Z[i] * mult).sum()
        if need <= 0:
            res[i] = np.inf; continue
        o = np.argsort(-al[i]); res[i] = al[i][o][np.searchsorted(np.cumsum(mult[o]), need - 1e-9)]
    return res, M


def kappa(d, a):
    if d == 2:
        return np.sqrt(1 + a * a) - a - .5
    if d == 3:
        g = lambda a: .5 - 2 / np.pi * (np.arctan(a) + a - a * a * (np.pi / 2 - np.arctan(a)))
        return g(a) if a >= 0 else 1 - g(-a) + 2 * a * a
    v = .5 - 2 * (d - 1) / np.pi * quad(lambda x: x ** (d - 2) * np.arctan(a / np.sqrt(1 - x * x)), 0, 1, limit=200)[0]
    return v + (2 * ((1 + a * a) ** ((d - 1) / 2) - 1) if a < 0 else 0)


def save(fig, name):
    for ext in ("png", "pdf"):
        fig.savefig(os.path.join(OUT, f"{name}.{ext}"), dpi=200, bbox_inches="tight", metadata={"CreationDate": None} if ext == "pdf" else None)
    plt.close(fig)


def fig1():
    fig, ax = plt.subplots(figsize=(7, 4.2))
    for d, col, K, top in ((2, C[0], 300, 137), (3, C[1], 300, 124)):
        D = np.concatenate([np.arange(62, 90, 2.), np.arange(90, top + .1, .5)])
        res = [alpha_k(d, np.radians(x), np.arange(1, K + 1))[0] for x in D]
        ax.plot(D, [r.min() for r in res], color=col, lw=2, label=rf"$\min_{{k\leq {K}}}\alpha_k(T)$, $d={d}$")
        ax.plot(D, [r[0] for r in res], color=col, lw=1, ls="--", label=rf"$\alpha_1(T)$, $d={d}$")
        Ta = 180 - np.degrees(np.arcsin((2 / 3) ** (1 / (d - 1))))
        ax.axvline(Ta, color=col, lw=1, ls=":")
        ax.text(Ta + .7, .42, rf"$T_{{\rm asymp}}({d})$", color=col, rotation=90, va="top", fontsize=10)
    ax.axhline(0, color="#444", lw=.8); ax.axvline(90, color="#999", lw=.8)
    ax.set_ylim(-2, .45); ax.set_xlim(62, 146)
    ax.set_xlabel("cap radius $T$ (degrees)"); ax.set_ylabel(r"Robin parameter $\alpha$")
    ax.legend(loc="lower left", fontsize=10); save(fig, "fig1-critical-coupling")


def fig2():
    fig, axs = plt.subplots(1, 2, figsize=(7.6, 3.5), sharey=True)
    for ax, D, ttl in ((axs[0], 100, "(a) $T=100^\\circ<T_{\\rm asymp}$"), (axs[1], 150, "(b) $T=150^\\circ>T_{\\rm asymp}$")):
        T = np.radians(D); s = np.sin(T); r, M = alpha_k(2, T, np.arange(1, 1201))
        y = r / M; e = 1 / s - 1; inv = lambda v: (1 - (v + .5) ** 2) / (2 * (v + .5))
        ax.plot(M, np.minimum(y, 1.95), ".", ms=2.3, color=C[0])
        if e < .5:
            ax.axhline(inv(-e), color=C[2], lw=1.6, label=rf"$\limsup = {inv(-e):.2f}$")
            ax.axhline(inv(e), color=C[1], lw=1.6, label=rf"$\liminf = {inv(e):.2f}$")
            ax.legend(loc="lower right", fontsize=10.5, frameon=True, facecolor="white", edgecolor="none", framealpha=0.95)
        else:
            ax.axhline(inv(e), color=C[1], lw=1.6, label=rf"$\liminf = {inv(e):.4f}$")
            ax.legend(loc="lower right", fontsize=10.5, frameon=True, facecolor="white", edgecolor="none", framealpha=0.95)
            ax.text(0.5, 2.08, r"$\limsup = +\infty$ (clipped at $1.95$)",
                    transform=ax.get_yaxis_transform(), color=C[2], fontsize=10.5, ha="center", va="bottom")
        ax.axhline(0, color="#444", lw=.8)
        ax.set_title(ttl, fontsize=11.5)
        ax.set_xlabel(r"$M_k=(k/V)^{1/2}$", fontsize=11.5)
        ax.tick_params(labelsize=10.5)
        ax.set_ylim(-1.1, 2.42)
    axs[0].set_ylabel(r"slope $\alpha_k(T)/M_k$", fontsize=11.5)
    fig.tight_layout(w_pad=1.0); save(fig, "fig2-critical-slope")


def fig3():
    fig, ax = plt.subplots(figsize=(7, 4.2))
    for d, col in zip((2, 3, 5, 10), C):
        ad = brentq(lambda a: kappa(d, a), .01, 1)
        a = np.append(np.linspace(-1.5, ad, 160)[:-1], ad)
        T = [180 - np.degrees(np.arcsin((1 + max(kappa(d, x), 0)) ** (-1 / (d - 1)))) for x in a]
        ax.plot(a, T, color=col, lw=2); ax.text(-1.53, T[0] + {5: 1.2, 10: -1.2}.get(d, 0), f"$d={d}$", color=col, ha="right", va="center"); ax.plot([ad], [90], "o", color=col, ms=5)
    ax.axhline(90, color="#999", lw=.8); ax.axvline(0, color="#444", lw=.8)
    ax.set_xlim(-1.85, .95); ax.set_ylim(86, 172)
    ax.set_xlabel(r"semiclassical Robin slope $a=\alpha/\sqrt{\Lambda}$"); ax.set_ylabel(r"$T_{\rm asymp}(d,a)$ (degrees)")
    save(fig, "fig3-semiclassical-threshold")


def fig4():
    fig, ax = plt.subplots(figsize=(7, 3.8))
    r, _ = alpha_k(3, np.pi / 2, np.arange(1, 601))
    k = np.arange(1, 601); ax.plot(k, r, ".", ms=3, color=C[0])
    ax.axhline(r[0], color=C[1], lw=1.5); ax.text(600, r[0] - .02, r"$\alpha_1=\alpha^*(3,\pi/2)=0.18616\ldots$", color=C[1], va="top", ha="right")
    ax.axhline(np.pi / 12, color=C[2], lw=1.2, ls="--"); ax.text(600, np.pi / 12 + .012, r"$\pi/12$", color=C[2], va="bottom", ha="right")
    ax.set_ylim(.05, 1.2); ax.set_xlabel("index $k$"); ax.set_ylabel(r"$\alpha_k(\pi/2)$, $d=3$"); save(fig, "fig4-hemisphere")
    print("hemisphere d=3 min", r.min(), r.argmin() + 1)


if __name__ == "__main__":
    for D, d in ((114, 3), (116, 3), (120, 2)):
        r, _ = alpha_k(d, np.radians(D), np.arange(1, 301)); print(d, D, r.min(), r.argmin() + 1)
    for name in sys.argv[1:] or ("fig4", "fig3", "fig2", "fig1"):
        globals()[name]()
