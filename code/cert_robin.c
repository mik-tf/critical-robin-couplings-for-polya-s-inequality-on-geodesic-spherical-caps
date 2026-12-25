/* cert_robin.c: zero-libm interval certificates for the Robin Polya thresholds
 * on spherical caps.  MIT licence, 2026, Michael Perreault.
 *
 * Only +,-,*,/ on IEEE-754 doubles in round-to-nearest are used.  A rounded
 * result x differs from the exact one by at most ulp(x)/2, and |x|*2^-52 is
 * at least ulp(x), so [x-|x|*2^-52-TINY, x+|x|*2^-52+TINY] contains it.
 * No fenv, no libm, no sqrt instruction.  Usage: cert_robin [sabotage 0..7]. */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
typedef struct { double lo, hi; } I;
#define E52 2.220446049250313e-16
#define TINY 1e-290
static int sab = 0, fails = 0, checks = 0;
static double ab(double x){ return x<0?-x:x; }
static double dn(double x){ volatile double t=ab(x)*E52; volatile double y=t+TINY; volatile double z=x-y; return z; }
static double up(double x){ volatile double t=ab(x)*E52; volatile double y=t+TINY; volatile double z=x+y; return z; }
static I mk(double a,double b){ I r; if(!(a<=b)){ printf("ABORT bad interval\n"); exit(2);} r.lo=a; r.hi=b; return r; }
static I pt(double a){ return mk(a,a); }
static I add(I a,I b){ volatile double l=a.lo+b.lo,h=a.hi+b.hi; return mk(dn(l),up(h)); }
static I neg(I a){ return mk(-a.hi,-a.lo); }
static I sub(I a,I b){ return add(a,neg(b)); }
static I mul(I a,I b){ volatile double p[4]; double l,h; int i;
  p[0]=a.lo*b.lo; p[1]=a.lo*b.hi; p[2]=a.hi*b.lo; p[3]=a.hi*b.hi; l=h=p[0];
  for(i=1;i<4;i++){ if(p[i]<l)l=p[i]; if(p[i]>h)h=p[i]; } return mk(dn(l),up(h)); }
static I inv(I a){ volatile double l,h; if(a.lo<=0&&a.hi>=0){ printf("ABORT division by zero\n"); exit(2);} l=1.0/a.hi; h=1.0/a.lo; return mk(dn(l),up(h)); }
static I dv(I a,I b){ return mul(a,inv(b)); }
static I sq(I a){ I r=mul(a,a); if(a.lo<=0&&a.hi>=0) r.lo=0; return r; }
static I q(double a,double b){ return dv(pt(a),pt(b)); }        /* exact small integers only */
/* square and cube roots: Newton guess, then endpoints PROVED by interval squaring */
static double rt(double x,int n,int upper){ double r=x>1?x:1; int i; volatile double t; double s;
  if(x==0) return 0;
  for(i=0;i<2000;i++){ t = n==2 ? 0.5*(r+x/r) : (2*r+x/(r*r))/3; if(t>=r) break; r=t; }
  s = upper ? r*(1+8*E52) : r*(1-8*E52);
  { I c = n==2 ? sq(pt(s)) : mul(sq(pt(s)),pt(s));
    if(upper ? !(c.lo>=x) : !(c.hi<=x)){ printf("ABORT root\n"); exit(2);} }
  return s; }
static I rsqrt(I a){ if(a.lo<0){ printf("ABORT sqrt\n"); exit(2);} return mk(rt(a.lo,2,0),rt(a.hi,2,1)); }
static I rcbrt(I a){ if(a.lo<0){ printf("ABORT cbrt\n"); exit(2);} return mk(rt(a.lo,3,0),rt(a.hi,3,1)); }
/* pi: 3.141592653589793 (double below pi) and its successor */
static I PI(void){ return mk(3.141592653589793115997963,3.141592653589793560087173); }
/* arctan: three half-angle steps then the alternating series */
static I atp(double x){ I y=pt(ab(x)),s,z,t; int i,k=0,rec=0;
  if(ab(x)>1){ y=inv(y); rec=1; }
  for(i=0;i<3;i++){ y=dv(y,add(pt(1),rsqrt(add(pt(1),sq(y))))); k++; }
  z=sq(y); t=y; s=y;
  for(i=1;i<40;i++){ t=neg(mul(t,z)); s=add(s,dv(t,pt(2*i+1))); }
  { double m=ab(t.lo)>ab(t.hi)?ab(t.lo):ab(t.hi); s=add(s,mk(-m,m)); }
  for(i=0;i<k;i++) s=add(s,s);
  if(rec) s=sub(mul(PI(),pt(0.5)),s);
  return x<0?neg(s):s; }
static I iatan(I a){ return mk(atp(a.lo).lo,atp(a.hi).hi); }
/* sine and cosine: Taylor at the midpoint, Lipschitz constant 1 for the radius */
static I tay(double m,int c){ I x=pt(m),z=sq(x),t=c?pt(1):x,s=t; int i; double b;
  if(ab(m)>12){ printf("ABORT trig range\n"); exit(2);}
  for(i=1;i<=45;i++){ double a=c?(2.0*i-1)*(2*i):(2.0*i)*(2*i+1); t=neg(dv(mul(t,z),pt(a))); s=add(s,t); }
  b=ab(t.lo)>ab(t.hi)?ab(t.lo):ab(t.hi); return add(s,mk(-b,b)); }
static I trig(I a,int c){ double m=0.5*(a.lo+a.hi); I d=sub(a,pt(m)); double r=ab(d.lo)>ab(d.hi)?ab(d.lo):ab(d.hi); return add(tay(m,c),mk(-r,r)); }
static I isin(I a){ return trig(a,0); }
static I icos(I a){ return trig(a,1); }
static I itan(I a){ return dv(isin(a),icos(a)); }
static I iexp(I a){ I r[2]; int e,i; for(e=0;e<2;e++){ I x=pt(e?a.hi:a.lo),t=pt(1),s=pt(1); double b;
    if(ab(x.lo)>4){ printf("ABORT exp\n"); exit(2);}
    for(i=1;i<=60;i++){ t=dv(mul(t,x),pt(i)); s=add(s,t);} b=2*(ab(t.lo)>ab(t.hi)?ab(t.lo):ab(t.hi)); r[e]=add(s,mk(-b,b)); }
  return mk(r[0].lo,r[1].hi); }
/* erf(x)=2/sqrt(pi) exp(-x^2) sum 2^n x^(2n+1)/(2n+1)!!, 0<=x<=2 */
static I ierf(I x){ I z,t,s; int i;
  if(x.lo<0||x.hi>2){ printf("ABORT erf range\n"); exit(2);}
  z=mul(pt(2),sq(x)); t=x; s=x;
  for(i=1;i<=80;i++){ t=dv(mul(t,z),pt(2*i+1)); s=add(s,t);}
  s=add(s,mk(0,2*t.hi)); return mul(mul(dv(pt(2),rsqrt(PI())),iexp(neg(sq(x)))),s); }

/* Guaranteed outward-rounded decimal formatting without glibc float rounding.
 * Splits integer floor ip from fractional part f in [0,1) so f * 10^dp < 2^52 is exact. */
static void fmt_out(char *buf, size_t n, double x, int64_t iscale, int dp, int upper) {
  int64_t ip = (int64_t)x, fm;
  while ((double)ip > x) ip--;
  while ((double)(ip + 1) <= x) ip++;
  if (x == (double)ip) {
    fm = 0;
  } else if (upper) {
    double f = up(x - (double)ip);
    double y = up(f * (double)iscale);
    fm = (int64_t)y;
    while ((double)fm < y) fm++;
    if (fm >= iscale) { ip++; fm -= iscale; }
  } else {
    double f = dn(x - (double)ip);
    if (f < 0.0) { ip--; fm = iscale - 1; }
    else {
      double y = dn(f * (double)iscale);
      fm = (int64_t)y;
      while ((double)fm > y) fm--;
      if (fm < 0) { ip--; fm += iscale; }
      if (fm >= iscale) { ip++; fm -= iscale; }
    }
  }
  if (ip < 0) {
    if (fm == 0) snprintf(buf, n, "-%lld.%0*lld", (long long)(-ip), dp, 0LL);
    else snprintf(buf, n, "-%lld.%0*lld", (long long)(-ip - 1), dp, (long long)(iscale - fm));
  } else {
    snprintf(buf, n, "%lld.%0*lld", (long long)ip, dp, (long long)fm);
  }
}
static void out(const char*n,I a){
  char blo[64], bhi[64];
  fmt_out(blo, sizeof(blo), a.lo, 1000000000000000LL, 15, 0);
  fmt_out(bhi, sizeof(bhi), a.hi, 1000000000000000LL, 15, 1);
  printf("%-34s [%s, %s] width %.1e\n",n,blo,bhi,a.hi-a.lo);
}
static void ck(const char*n,int ok){ checks++; if(!ok) fails++; printf("%-58s %s\n",n,ok?"PASS":"FAIL"); }
static I deg(double n){ return dv(mul(PI(),pt(n)),pt(180)); }

/* alpha_1 on S^3 plus Lemma 5 verification:
 * R_0(r)=sin(nu r)/sin r, R_1(r)=-R_0'(r)=-w(r)/sin r with w=nu cos(nu r)-cot r sin(nu r).
 * g(r)=cos r sin(nu r)-nu sin r cos(nu r)=-sin r * w(r) satisfies g'(r)=lam sin r sin(nu r).
 * If nu*T < 2*pi and w(T) < 0, then g > 0 on (0,T] (so Z_1=0) and Z_0 <= 1;
 * if pi < nu*T < 2*pi, then Z_0=1 and we verify -R_0'(T)/R_0(T) < -R_1'(T)/R_1(T). */
static I a1d3(I T, int *lem5_ok){ I s=isin(T),c=icos(T),V=dv(sub(mul(pt(2),T),isin(mul(pt(2),T))),mul(pt(6),PI()));
  I lam=inv(sq(rcbrt(V))),nu=rsqrt(add(lam,pt(1))),x=mul(nu,T),S=isin(x),C=icos(x),ct=dv(c,s);
  I w=sub(mul(nu,C),mul(ct,S));
  I wp=add(neg(mul(sq(nu),S)),sub(dv(S,sq(s)),mul(ct,mul(nu,C))));
  I a1=sub(ct,dv(wp,w));
  I p1=PI(), p2=mul(pt(2),p1);
  int ok = (x.hi < p2.lo) && (w.hi < 0);
  if(x.lo > p1.hi){
    I a0 = sub(ct, mul(nu, dv(C, S)));
    ok = ok && (sab==7 ? (a0.lo > a1.hi) : (a0.hi < a1.lo));
  } else {
    ok = ok && (x.hi < p1.lo);
  }
  if(lem5_ok) *lem5_ok = ok;
  return a1; }

/* alpha_1 on S^2 plus Lemma 5 verification:
 * R_1(r)=sin r * F_1(x), x=(1-cos r)/2, lam=1/x, c_{j+1}=c_j x (1-lam/((j+1)(j+2))).
 * For lam<6, c_j has constant sign for j>=1, so F_1(x_T)>0 proves F_1>0 on [0,x_T] (Z_1=0).
 * R_0(r)=F_0(x), d_{j+1}=d_j x (j(j+1)-lam)/(j+1)^2.
 * For 2<lam<6, d_j>0 for j>=2 (F_0 convex), so F_0(x_T)>0 and F_0'(x_T)<0 prove Z_0=0.
 * For lam<2, d_j<0 for j>=1 (F_0 decreasing), so F_0(x_T)<0 proves Z_0=1, and we verify a0<a1. */
static I a1d2(I T, int *lem5_ok){ I c=icos(T),s=isin(T),x=mul(sub(pt(1),c),pt(0.5)),lam=inv(x);
  I t=pt(1),F=pt(1),D=pt(0),t0=pt(1),F0=pt(1),D0=pt(0); int j; double xm=x.hi,b,b2,b0,b02;
  if(!(lam.hi<6.0 && xm<1.0)){ printf("ABORT s2 range\n"); exit(2);}
  for(j=0;j<900;j++){
    t=mul(mul(t,x),sub(pt(1),dv(lam,pt((j+1.0)*(j+2.0))))); F=add(F,t); D=add(D,mul(pt(j+1),t));
    t0=mul(mul(t0,x),dv(sub(pt((double)j*(j+1.0)),lam),pt((j+1.0)*(j+1.0)))); F0=add(F0,t0); D0=add(D0,mul(pt(j+1),t0));
  }
  b=ab(t.lo)>ab(t.hi)?ab(t.lo):ab(t.hi);
  b0=ab(t0.lo)>ab(t0.hi)?ab(t0.lo):ab(t0.hi);
  { I g=dv(pt(1),sub(pt(1),pt(xm))); I g2=sq(g);
    b2=mul(pt(b),add(mul(pt(900),g),g2)).hi; b=mul(pt(b),g).hi;
    b02=mul(pt(b0),add(mul(pt(900),g),g2)).hi; b0=mul(pt(b0),g).hi; }
  F=add(F,mk(-b,b)); D=add(D,mk(-b2,b2));                     /* D = x F_1'(x) */
  F0=add(F0,mk(-b0,b0)); D0=add(D0,mk(-b02,b02));             /* D0 = x F_0'(x) */
  /* u'/u = cot T + F'(x) (sin T)/2 / F = cot T + D sin T/(2 x F) */
  { I a1 = neg(add(dv(c,s),dv(mul(D,s),mul(mul(pt(2),x),F))));
    int ok = (F.lo > 0);
    if(lam.lo > 2.0){
      ok = ok && (F0.lo > 0) && (D0.hi < 0);
    } else if(lam.hi < 2.0){
      I a0 = neg(dv(mul(D0,s),mul(mul(pt(2),x),F0)));
      ok = ok && (F0.hi < 0) && (sab==7 ? (a0.lo > a1.hi) : (a0.hi < a1.lo));
    } else {
      ok = 0;
    }
    if(lem5_ok) *lem5_ok = ok;
    return a1; } }

static I k2(I a){ return sub(sub(rsqrt(add(pt(1),sq(a))),a),pt(sab==4?0.25:0.5)); }
static I k3p(I a){ I at=iatan(a); return sub(pt(0.5),mul(dv(pt(2),PI()),sub(add(at,a),mul(sq(a),iatan(inv(a)))))); }
static I kinf(I b){ return sub(mul(iexp(mul(sq(b),pt(0.5))),sub(pt(1),ierf(dv(b,rsqrt(pt(2)))))),pt(0.5)); }

int main(int argc,char**argv){
  I a,b,nu,al,A; int i,n,l,ok,l5; double lo,hi;
  static const int D2[]={60,75,89,91,100,120,135};
  static const int D3[]={60,75,90,100,107,108,120,135};
  if(argc>1) sab=atoi(argv[1]);
  printf("Robin Polya thresholds on spherical caps: interval certificate\n");
  printf("\n[A] hemisphere of S^3: alpha*(3,pi/2)=alpha_1\n");
  nu=rsqrt(add(pt(1),sq(rcbrt(pt(6))))); al=mul(dv(sub(sq(nu),pt(1)),nu),itan(mul(PI(),mul(sub(nu,pt(sab==1?2.001:2)),pt(0.5)))));
  out("nu_1",nu); out("alpha*(3,pi/2)",al);
  ck("alpha*(3,pi/2) in (0.186163058417, 0.186163058420)",al.lo>0.186163058417&&al.hi<0.186163058420);
  b=a1d3(mul(PI(),pt(0.5)),&l5); out("alpha_1 from the cap formula",b); ck("cap formula meets closed form",b.lo<=al.hi&&al.lo<=b.hi&&l5);
  A=dv(mul(pt(4),al),PI()); out("A = 4 alpha*/pi",A);
  /* room(n,l) > shift bound for every sector, 3<=n<=400 */
  { double mn=1e9; int mnn=0,mnl=0; ok=1;
    for(n=3;n<=400;n++) for(l=(n-1)%2;l<=n-1;l+=2){ double N=n; I a0=pt(N*N*N-N+(sab==2?0:3.0*l*(l-1.0)));
      I room=add(sub(sq(rcbrt(a0)),pt(N*N)),pt(1)),g2=sub(pt(N*N),sq(add(pt(l),pt(0.5))));
      I sh=add(dv(mul(A,pt(N)),rsqrt(g2)),dv(mul(sq(A),pt(0.25)),g2)),m=sub(room,sh);
      if(!(m.lo>0)) { ok=0; }
      if(m.lo<mn){ mn=m.lo; mnn=n; mnl=l; } }
    { char bm[64]; fmt_out(bm, sizeof(bm), mn, 1000000000000LL, 12, 0);
      printf("sectors 3<=n<=400: least margin %s at n=%d, l=%d\n",bm,mnn,mnl); }
    ck("room exceeds shift in every sector, 3<=n<=400",ok); }
  /* analytic tail constants used in the proof for all n>=3 */
  b=sub(sq(rcbrt(pt(6))),pt(3)); out("rho_2",b);
  a=add(dv(A,rsqrt(pt(0.75))),dv(mul(sq(A),pt(0.25)),pt(6.75))); out("shift bound, l+1/2<=n/2, n>=3",a); ck("shift bound < rho_2",a.hi<b.lo);
  ck("alpha* < pi/12",al.hi<dv(PI(),pt(12)).lo);

  printf("\n[B] first-eigenvalue bound alpha_1(T) on S^2 (with Lemma 5)\n");
  for(i=0;i<7;i++){ char s[80]; a=a1d2(deg(D2[i]+(sab==3?-3:0)),&l5); sprintf(s,"alpha_1(2, %d deg)",D2[i]); out(s,a);
    sprintf(s,"sign & Lemma 5 for alpha_1(2, %d deg)",D2[i]); ck(s,l5&&(D2[i]<90?a.lo>0:a.hi<0)); }
  printf("\n[C] first-eigenvalue bound alpha_1(T) on S^3 (with Lemma 5)\n");
  for(i=0;i<8;i++){ char s[80]; a=a1d3(deg(D3[i]),&l5); sprintf(s,"alpha_1(3, %d deg)",D3[i]); out(s,a);
    sprintf(s,"sign & Lemma 5 for alpha_1(3, %d deg)",D3[i]); ck(s,l5&&(D3[i]<=107?a.lo>0:a.hi<0)); }

  printf("\n[D] semiclassical critical slopes\n");
  a=k2(pt(0.75)); out("kappa_2(3/4)",a); ck("kappa_2(3/4) encloses 0",a.lo<=0&&a.hi>=0);
  lo=0.5; hi=1; for(i=0;i<60;i++){ double m=0.5*(lo+hi); I k=k3p(pt(m)); if(k.lo>0) lo=m; else if(k.hi<0) hi=m; else break; }
  if(sab==5) lo=hi;
  a=mk(lo,hi); out("a_3 (zero of kappa_3)",a); ck("kappa_3 changes sign strictly across the bracket",k3p(pt(lo)).lo>0&&k3p(pt(hi)).hi<0);
  ck("a_3 in (0.6211, 0.6212)",lo>0.6211&&hi<0.6212);
  lo=0.5; hi=2; for(i=0;i<60;i++){ double m=0.5*(lo+hi); I k=kinf(pt(m)); if(k.lo>0) lo=m; else if(k.hi<0) hi=m; else break; }
  if(sab==6) hi=lo;
  a=mk(lo,hi); out("b* (zero of kappa_inf)",a); ck("kappa_inf changes sign strictly across the bracket",kinf(pt(lo)).lo>0&&kinf(pt(hi)).hi<0);

  printf("\n[E] threshold angles T_asymp(d,a), degrees\n");
  for(i=-4;i<=2;i++){ char s[64]; I aa=q(i,4),S,Tt,kk;
    kk=k2(aa); S=inv(add(pt(1),kk)); /* pi-arcsin S = pi/2+arctan(sqrt(1-S^2)/S) */
    Tt=add(mul(PI(),pt(0.5)),iatan(dv(rsqrt(sub(pt(1),sq(S))),S))); sprintf(s,"T_asymp(2, %.2f)",i*0.25); out(s,dv(mul(pt(180),Tt),PI())); }
  for(i=-4;i<=2;i++){ char s[64]; I aa=q(i,4),S2,Tt,kk;
    if(i>0) kk=k3p(aa); else if(i==0) kk=pt(0.5); else { I m=neg(aa); kk=add(sub(pt(1),k3p(m)),mul(pt(2),sq(aa))); }
    S2=inv(add(pt(1),kk)); Tt=add(mul(PI(),pt(0.5)),iatan(rsqrt(sub(inv(S2),pt(1))))); sprintf(s,"T_asymp(3, %.2f)",i*0.25); out(s,dv(mul(pt(180),Tt),PI())); }
  printf("\nchecks %d, failures %d: %s\n",checks,fails,fails?"REJECTED":"CERTIFIED");
  return fails?1:0; }
