template <class F>
double adaptive_simpson(F&& f, double a, double b, double eps = 1e-9) {
  auto simp = [&](double l, double r) {
    double m = 0.5 * (l + r);
    return (f(l) + 4.0 * f(m) + f(r)) * (r - l) / 6.0;
  };
  auto rec = [&](auto& self, double l, double r, double e, double whole,
                 int dep) -> double {
    double m = 0.5 * (l + r);
    double left = simp(l, m), right = simp(m, r);
    if (dep <= 0 || abs(left + right - whole) <= 15.0 * e)
      return left + right + (left + right - whole) / 15.0;
    return self(self, l, m, e * 0.5, left, dep - 1) +
           self(self, m, r, e * 0.5, right, dep - 1);
  };
  return rec(rec, a, b, eps, simp(a, b), 20);
}

// Kirchhoff's Matrix-Tree Theorem: spanning tree count mod MOD.
inline i64 count_spanning_trees(int n, const vai2& edges) {
  if (n <= 1) return 1;
  vv64 lap(n - 1, v64(n - 1, 0));
  for (auto [u, v] : edges) {
    if (u == v) continue;
    if (u < n - 1) lap[u][u] = (lap[u][u] + 1) % MOD;
    if (v < n - 1) lap[v][v] = (lap[v][v] + 1) % MOD;
    if (u < n - 1 && v < n - 1) {
      lap[u][v] = (lap[u][v] + MOD - 1) % MOD;
      lap[v][u] = (lap[v][u] + MOD - 1) % MOD;
    }
  }
  auto mpw = [](i64 x, i64 e) {
    i64 r = 1;
    for (x %= MOD; e > 0; e >>= 1) {
      if (e & 1) r = r * x % MOD;
      x = x * x % MOD;
    }
    return r;
  };
  int m = n - 1;
  i64 det = 1;
  for (int i = 0; i < m; ++i) {
    int sel = -1;
    for (int j = i; j < m; ++j) {
      if (lap[j][i]) {
        sel = j;
        break;
      }
    }
    if (sel == -1) return 0;
    if (sel != i) {
      swap(lap[i], lap[sel]);
      det = (MOD - det) % MOD;
    }
    det = det * lap[i][i] % MOD;
    i64 inv = mpw(lap[i][i], MOD - 2);
    for (int j = i + 1; j < m; ++j) {
      if (!lap[j][i]) continue;
      i64 f = lap[j][i] * inv % MOD;
      for (int k = i; k < m; ++k)
        lap[j][k] = (lap[j][k] - f * lap[i][k] % MOD + MOD) % MOD;
    }
  }
  return det;
}

// Sorted distinct real roots of a*x^3 + b*x^2 + c*x + d = 0.
inline vd solve_cubic(double a, double b, double c, double d) {
  if (abs(a) < 1e-12) {
    if (abs(b) < 1e-12) {
      if (abs(c) < 1e-12) return {};
      return {-d / c};
    }
    double disc = c * c - 4.0 * b * d;
    if (disc < -1e-12) return {};
    if (disc <= 1e-12) return {-c / (2.0 * b)};
    double s = sqrt(disc);
    vd r{(-c - s) / (2.0 * b), (-c + s) / (2.0 * b)};
    sort(all(r));
    return r;
  }
  b /= a, c /= a, d /= a;
  double p = c - b * b / 3.0;
  double q = 2.0 * b * b * b / 27.0 - b * c / 3.0 + d;
  double disc = q * q / 4.0 + p * p * p / 27.0;
  double shift = -b / 3.0;
  vd roots;
  if (disc > 1e-12) {
    double s = sqrt(disc);
    roots.push_back(cbrt(-q * 0.5 + s) + cbrt(-q * 0.5 - s) + shift);
  } else if (abs(disc) <= 1e-12) {
    double u = cbrt(-q * 0.5);
    roots.push_back(2.0 * u + shift);
    if (abs(u) > 1e-12) roots.push_back(-u + shift);
  } else {
    double r = sqrt(-p * p * p / 27.0);
    double theta = acos(clamp(-q / (2.0 * r), -1.0, 1.0));
    double m = 2.0 * sqrt(-p / 3.0);
    double pi_val = acos(-1.0);
    for (int k = 0; k < 3; ++k)
      roots.push_back(m * cos((theta + 2.0 * pi_val * k) / 3.0) + shift);
  }
  sort(all(roots));
  roots.erase(unique(all(roots),
                     [](double x, double y) { return abs(x - y) < 1e-9; }),
              roots.end());
  return roots;
}
