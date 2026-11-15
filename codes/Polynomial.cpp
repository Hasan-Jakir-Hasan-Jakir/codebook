// Poly: P(x) = sum coef[i]*x^i, 0-idx coef[0..n)
// TS:n, n; req: deg = n - 1 (-1 when empty)
struct Poly {
  int n; vector<double> coef;

  // Construct Poly from v[0..n) low-to-high degree
  // TS:n, n; req: none
  Poly(vector<double> const &v)
      : n(size(v)), coef(v) {}

  // Return polynomial degree (-1 if empty)
  // TS:1, 1; req: none
  int degree() const { return n - 1; }

  // Evaluate P(x) via Horner's method (0 if empty)
  // TS:n, 1; req: none
  double operator()(double x) const {
    double ans = 0;
    for (int i = n; i--;) ans = ans * x + coef[i];
    return ans; }

  // Replace P(x) in-place with derivative P'(x)
  // TS:n, 1; req: no-op if n == 0
  void diff() {
    if (n == 0) return;
    for (int i = 1; i < n; ++i)
      coef[i - 1] = i * coef[i];
    coef.pop_back();
    --n; }

  // Divide P by (x - a): sets P = Q, returns P(a)
  // TS:n, 1; req: returns 0 if n == 0
  double synDiv(double a) {
    if (n == 0) return 0;
    double rem = 0;
    for (int i = n; i--;) {
      double t = coef[i];
      coef[i] = rem;
      rem = rem * a + t; }
    coef.pop_back();
    --n;
    return rem; }};
