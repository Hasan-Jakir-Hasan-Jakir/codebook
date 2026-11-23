// Requires: modint.cpp
template <int M = MOD>
struct Matrix {
  using Z = ModInt<M>;
  int r = 0, c = 0;
  vector<Z> a;

  Matrix() = default;
  Matrix(int r, int c, Z val = 0) : r(r), c(c), a(r * c, val) {}

  static Matrix eye(int n) {
    Matrix res(n, n, 0);
    for (int i = 0; i < n; ++i) res[i][i] = 1;
    return res;
  }

  Z* operator[](int i) { return a.data() + i * c; }
  const Z* operator[](int i) const { return a.data() + i * c; }

  Matrix operator*(const Matrix& o) const {
    Matrix res(r, o.c, 0);
    for (int i = 0; i < r; ++i) {
      for (int k = 0; k < c; ++k) {
        Z aik = (*this)[i][k];
        if (aik == 0) continue;
        for (int j = 0; j < o.c; ++j) res[i][j] += aik * o[k][j];
      }
    }
    return res;
  }

  Matrix pow(i64 e) const {
    Matrix res = eye(r), base = *this;
    while (e > 0) {
      if (e & 1) res = res * base;
      base = base * base;
      e >>= 1;
    }
    return res;
  }
};

// O(k^2 log n) Kitamasa: a[m] = sum_{i=0}^{k-1} c[i] * a[m - 1 - i] for m >= k.
template <int M = MOD>
ModInt<M> kitamasa(const vector<ModInt<M>>& c, const vector<ModInt<M>>& a,
                   i64 n) {
  using Z = ModInt<M>;
  int k = static_cast<int>(c.size());
  if (k == 0) return 0;
  if (n < k) return a[n];
  if (k == 1) return a[0] * c[0].pow(n);
  auto combine = [&](const vector<Z>& x, const vector<Z>& y) {
    vector<Z> d(2 * k - 1, 0);
    for (int i = 0; i < k; ++i)
      for (int j = 0; j < k; ++j) d[i + j] += x[i] * y[j];
    for (int i = 2 * k - 2; i >= k; --i) {
      if (d[i] == 0) continue;
      for (int j = 0; j < k; ++j) d[i - 1 - j] += d[i] * c[j];
    }
    d.resize(k);
    return d;
  };
  vector<Z> res(k, 0), base(k, 0);
  res[0] = 1;
  base[1] = 1;
  while (n > 0) {
    if (n & 1) res = combine(res, base);
    base = combine(base, base);
    n >>= 1;
  }
  Z ans = 0;
  for (int i = 0; i < k; ++i) ans += res[i] * a[i];
  return ans;
}
