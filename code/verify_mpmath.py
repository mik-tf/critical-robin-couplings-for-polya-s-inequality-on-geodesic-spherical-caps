"""Independent check (mpmath, 30 digits) of cert_robin.c and of the formulas in the paper.

Nothing here is used in a proof.  Different routes on purpose: Legendre/hypergeometric
functions and quadrature instead of the closed forms.  Runs in under a minute."""
from mpmath import (mp, mpf, pi, sqrt, sin, cos, tan, atan, hyp2f1, diff, findroot, quad,
                    erfc, exp, cot, gamma, asin, degrees, inf)
mp.dps = 30
bad = 0


def ck(name, x, y, tol=mpf(10) ** -11):
    global bad
    ok = abs(x - y) < tol
    bad += not ok
    print(f"{name:52s} {mp.nstr(x, 16):>22s} {mp.nstr(y, 16):>22s} {'ok' if ok else 'BAD'}")


def V(d, T):
    return (1 - cos(T)) / 2 if d == 2 else (2 * T - sin(2 * T)) / (6 * pi)


def alpha_sector(d, l, lam, T):
    """Robin parameter for which the regular sector-l solution at energy lam fits."""
    c = mpf(d - 1) / 2
    nu = sqrt(lam + c * c)
    f = lambda r: sin(r) ** l * hyp2f1(l + c - nu, l + c + nu, l + c + mpf(1) / 2, sin(r / 2) ** 2)
    return -diff(f, T) / f(T)


def kappa(d, a):
    a = mpf(a)
    v = mpf(1) / 2 - 2 * (d - 1) / pi * quad(lambda x: x ** (d - 2) * atan(a / sqrt(1 - x * x)), [0, .5, .9, .99, 1])
    return v + (2 * ((1 + a * a) ** (mpf(d - 1) / 2) - 1) if a < 0 else 0)


T0 = pi / 2
nu = sqrt(1 + mpf(6) ** (mpf(2) / 3))
closed = (nu ** 2 - 1) / nu * tan(pi * nu / 2)
ck("alpha*(3,pi/2) closed form vs hypergeometric", closed, alpha_sector(3, 1, V(3, T0) ** (-mpf(2) / 3), T0))
for D in (60, 120):
    T = mpf(D) * pi / 180
    want = {(2, 60): "0.153636236401", (2, 120): "-0.266984451641", (3, 60): "0.404784714999", (3, 120): "-0.253601912539"}
    for d in (2, 3):
        ck(f"alpha_1({d},{D} deg) vs certificate", alpha_sector(d, 1, V(d, T) ** (-mpf(2) / d), T), mpf(want[d, D]), mpf(10) ** -11)
for a in (-1.5, -0.7, 0.3, 2):
    a = mpf(str(a))
    ck(f"kappa_2({a}) quadrature vs closed", kappa(2, a), sqrt(1 + a * a) - a - mpf(1) / 2, mpf(10) ** -8)
k3 = lambda a: mpf(1) / 2 - 2 / pi * (atan(a) + a - a * a * atan(1 / a))
for a in (0.3, 2):
    a = mpf(str(a))
    ck(f"kappa_3({a}) quadrature vs closed", kappa(3, a), k3(a), mpf(10) ** -8)
    ck(f"kappa_3(-{a}) quadrature vs reflection", kappa(3, -a), 1 - k3(a) + 2 * a * a, mpf(10) ** -8)
a3 = findroot(k3, 0.62)
bs = findroot(lambda b: exp(b * b / 2) * erfc(b / sqrt(2)) - mpf(1) / 2, 1)
print("a_3 =", a3, "\nb*  =", bs)
for D, b in ((400, 1), (400, -1)):
    a = mpf(b) / sqrt(D)
    print(f"d={D} b={b}: kappa_d(b/sqrt d) = {mp.nstr(kappa(D, a), 8)}, limit {mp.nstr(exp(mpf(b) ** 2 / 2) * erfc(b / sqrt(2)) - mpf(1) / 2, 8)}")
print("T_asymp(2,0), T_asymp(3,0) =", mp.nstr(180 - degrees(asin(mpf(2) / 3)), 15), mp.nstr(180 - degrees(asin(sqrt(mpf(2) / 3))), 15))
print("ALL OK" if not bad else f"{bad} MISMATCHES")
raise SystemExit(bool(bad))
