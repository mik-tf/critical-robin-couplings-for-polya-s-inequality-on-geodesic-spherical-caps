/* Independent floating-point check of the counting law (Theorem 2 of the paper).
 * NOT a certificate: ordinary doubles, libm, a Numerov integrator with fixed step.
 *
 * For each sector l the regular solution w of
 *     w'' + (nu^2 - (L^2 - 1/4)/sin^2 r) w = 0,   L = l + (d-2)/2,
 * is integrated to r = T, its zeros are counted, and one more eigenvalue is
 * added when R'(T)/R(T) <= -alpha, with alpha = a sqrt(Lambda).  The output is
 * the least and largest value of (N - W)/Lambda^{(d-1)/2} over 24 values of nu
 * in a unit interval, against the predicted liminf and limsup.  d = 2 or 3.
 *
 * Build: gcc -std=c99 -O2 -o check_counting_law check_counting_law.c -lm
 * Usage: ./check_counting_law d T_in_degrees a
 */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#define PI 3.14159265358979323846

static double T;
static int d;

static double scaled_excess(double nu, double a)
{
    double c = (d - 1) / 2.0, Lam = nu * nu - c * c, alpha = a * sqrt(Lam);
    double total = 0, V;
    for (int l = 0; l < 1.6 * nu + 3; l++) {
        double L = l + (d - 2) / 2.0, mu = L * L - 0.25;
        double mult = d == 2 ? (l ? 2 : 1) : 2 * l + 1;
        int n = (int)(T * nu / 0.04);
        double h = T / n, hh = h * h / 12;
        int i0 = (int)(0.25 * asin(fmin(1, L / nu)) / h);
        if (i0 < 1) i0 = 1;
        double w0 = pow(i0 / (i0 + 1.0), L + 0.5), w1 = 1, w2 = 0;
        long zeros = 0;
#define Q(i) (nu * nu - mu / (sin((i) * h) * sin((i) * h)))
        double q0 = Q(i0), q1 = Q(i0 + 1), q2;
        for (int i = i0 + 1; i <= n; i++) {
            q2 = Q(i + 1);
            w2 = (2 * w1 * (1 - 5 * hh * q1) - w0 * (1 + hh * q0)) / (1 + hh * q2);
            if (i == n) break;
            if ((w1 < 0) != (w2 < 0)) zeros++;
            w0 = w1; w1 = w2; q0 = q1; q1 = q2;
            if (fabs(w1) > 1e100) { w0 *= 1e-100; w1 *= 1e-100; }
        }
        double dw = (w2 - w0) / (2 * h) / (1 - h * h * q1 / 6);
        double logder = dw / w1 - c / tan(T);
        total += mult * (zeros + (logder <= -alpha));
    }
    V = d == 2 ? (1 - cos(T)) / 2 : (2 * T - sin(2 * T)) / (6 * PI);
    return (total - V * pow(Lam, d / 2.0)) / pow(Lam, (d - 1) / 2.0);
}

static double kappa(double a)
{
    double k;
    if (d == 2) return sqrt(1 + a * a) - a - 0.5;
    if (a == 0) return 0.5;
    double b = fabs(a);
    k = 0.5 - 2 / PI * (atan(b) + b - b * b * atan(1 / b));
    return a > 0 ? k : 1 - k + 2 * b * b;
}

int main(int argc, char **argv)
{
    if (argc != 4) return 2;
    d = atoi(argv[1]);
    T = atof(argv[2]) * PI / 180;
    double a = atof(argv[3]), s = pow(sin(T), d - 1), f = d == 2 ? 1 : 2;
    double gap = T > PI / 2 ? 1 - s : 0;
    printf("d=%d T=%s a=%s  predicted liminf %.4f limsup %.4f\n", d, argv[2], argv[3],
           (s * kappa(a) - gap) / f, (s * kappa(a) + gap) / f);
    for (int M = 100; M <= 400; M *= 2) {
        double lo = 9e9, hi = -9e9;
        for (int i = 1; i <= 24; i++) {
            double x = scaled_excess(M + (i - 0.5) / 24, a);
            if (x < lo) lo = x;
            if (x > hi) hi = x;
        }
        printf("   nu in (%d,%d): min %.4f max %.4f\n", M, M + 1, lo, hi);
    }
    return 0;
}
