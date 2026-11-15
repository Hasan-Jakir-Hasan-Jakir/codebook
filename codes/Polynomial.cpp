struct Poly {
  int n; vector<double> coef;

  Poly(vector<double> const &v)
      : n(size(v)), coef(v) {}

  int degree() const { return n - 1; }

  double operator()(double x) const {
    double ans = 0;
    for (int i = n; i--;) ans = ans * x + coef[i];
    return ans; }

  void diff() {
    if (n == 0) return;
    for (int i = 1; i < n; ++i)
      coef[i - 1] = i * coef[i];
    coef.pop_back();
    --n; }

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
