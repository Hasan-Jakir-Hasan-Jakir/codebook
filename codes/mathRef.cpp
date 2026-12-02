// Numerical integration, Matrix-Tree, & cubic.
// Adaptive Simpson for int_a^b f(x) dx; max
// depth 20 with Richardson error <= 15*eps.

template<class F>
double simpson(F && f, double a, double b, double eps = 1e-9) {
  auto s = [ & ](double l, double r) {
    return(f(l) + 4 * f((l + r) / 2) + f(r)) * (r - l) / 6;};
  auto rec = [ & ](auto & self, double l, double r, double e,
    double w, int d)->double {
    double m = (l + r) / 2, L = s(l, m), R = s(m, r);
    if (!d || abs(L + R - w) <= 15 * e)
      return L + R + (L + R - w) / 15;
    return self(self, l, m, e / 2, L, d - 1) + self(self, m, r,
      e / 2, R, d - 1);};
  return rec(rec, a, b, eps, s(a, b), 20);}
// O(n^3): Kirchhoff's Matrix-Tree Theorem mod
// prime MOD. 0-idx, multiedge ok; 1 if n<=1.

ll matrix_tree(int n, const vpii & edges) {
  if (n <= 1)return 1;
  int m = n - 1;
  vvll a(m, vll(m, 0));
  for (auto[u, v]:edges) {
    if (u == v)continue;
    if (u<m)a[u][u] = (a[u][u] + 1) % MOD;
    if (v<m)a[v][v] = (a[v][v] + 1) % MOD;
    if (u<m && v<m) {
      a[u][v] = (a[u][v] + MOD - 1) % MOD;
      a[v][u] = (a[v][u] + MOD - 1) % MOD;}}
  auto mpw = [](ll x, ll e) {
    ll r = 1;
    for (x %= MOD; e>0; e >>= 1, x = x * x % MOD)
      if (e & 1)r = r * x % MOD;
    return r;};
  ll det = 1;
  for (int i = 0; i<m; ++i) {
    int sel = - 1;
    for (int j = i; j<m; ++j)
      if (a[j][i]) {
        sel = j;
        break;}
    if (sel == - 1)return 0;
    if (sel != i)swap(a[i], a[sel]), det = (MOD - det) % MOD;
    det = det * a[i][i] % MOD;
    ll inv = mpw(a[i][i], MOD - 2);
    for (int j = i + 1; j<m; ++j) {
      if (!a[j][i])continue;
      ll f = a[j][i] * inv % MOD;
      for (int k = i; k<m; ++k)
        a[j][k] = (a[j][k] - f * a[i][k] % MOD + MOD) % MOD;}}
  return det;}
// Sorted distinct real roots (tol 1e-9) of
// a*x^3 + b*x^2 + c*x + d = 0 ({} if a=b=c=0).

vd solve_cubic(double a, double b, double c, double d) {
  if (abs(a)<1e-12) {
    if (abs(b)<1e-12) {
      if (abs(c)<1e-12)return{};
      return{ - d / c};}
    double disc = c * c - 4 * b * d;
    if (disc< - 1e-12)return{};
    if (disc <= 1e-12)return{ - c / (2 * b)};
    double s = sqrt(disc);
    if (b<0)s = - s;
    return{(- c - s) / (2 * b), (- c + s) / (2 * b)};}
  b /= a;
  c /= a;
  d /= a;
  double p = c - b * b / 3,
    q = 2 * b * b * b / 27 - b * c / 3 + d;
  double disc = q * q / 4 + p * p * p / 27, sh = - b / 3;
  vd r;
  if (disc>1e-12) {
    double s = sqrt(disc);
    r.push_back(cbrt(- q * 0.5 + s) + cbrt(- q * 0.5 - s) +
      sh);
  }else if (abs(disc) <= 1e-12) {
    double u = cbrt(- q * 0.5);
    r.push_back(2 * u + sh);
    if (abs(u)>1e-12)r.push_back(- u + sh);
  }else {
    // Three distinct real roots (Vieta trig).
    double rad = sqrt(- p * p * p / 27);
    double th = acos(clamp(- q / (2 * rad), - 1.0, 1.0));
    double m = 2 * sqrt(- p / 3), pi = acos(- 1.0);
    for (int k = 0; k<3; ++k)
      r.push_back(m * cos((th + 2 * pi * k) / 3) + sh);}
  sort(all(r));
  r.erase(unique(all(r), [](double x,
    double y){return abs(x - y)<1e-9;}), r.end());
  return r;}
