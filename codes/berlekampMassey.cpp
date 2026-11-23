// Requires: modint.cpp
// Shortest recurrence c: s[i] = sum_{j=0}^{L-1} c[j] * s[i - 1 - j] for i >= L.
template <int M = MOD>
vector<ModInt<M>> berlekamp_massey(const vector<ModInt<M>>& s) {
  using Z = ModInt<M>;
  int n = static_cast<int>(s.size()), L = 0, m = 0;
  vector<Z> C(n, 0), B(n, 0);
  C[0] = B[0] = 1;
  Z b = 1;
  for (int i = 0; i < n; ++i) {
    ++m;
    Z d = s[i];
    for (int j = 1; j <= L; ++j) d += C[j] * s[i - j];
    if (d == 0) continue;
    vector<Z> T = C;
    Z coef = d * b.inv();
    for (int j = m; j < n; ++j) C[j] -= coef * B[j - m];
    if (2 * L <= i) {
      L = i + 1 - L;
      B = move(T);
      b = d;
      m = 0;
    }
  }
  vector<Z> c(L);
  for (int i = 0; i < L; ++i) c[i] = -C[i + 1];
  return c;
}

template <int M = MOD>
ModInt<M> linear_rec_kth(const vector<ModInt<M>>& s, i64 k) {
  using Z = ModInt<M>;
  if (k < static_cast<i64>(s.size())) return s[k];
  auto c = berlekamp_massey(s);
  int L = static_cast<int>(c.size());
  if (L == 0) return 0;
  if (L == 1) return s[0] * c[0].pow(k);
  auto combine = [&](const vector<Z>& x, const vector<Z>& y) {
    vector<Z> d(2 * L - 1, 0);
    for (int i = 0; i < L; ++i)
      for (int j = 0; j < L; ++j) d[i + j] += x[i] * y[j];
    for (int i = 2 * L - 2; i >= L; --i) {
      if (d[i] == 0) continue;
      for (int j = 0; j < L; ++j) d[i - 1 - j] += d[i] * c[j];
    }
    d.resize(L);
    return d;
  };
  vector<Z> res(L, 0), base(L, 0);
  res[0] = 1;
  base[1] = 1;
  while (k > 0) {
    if (k & 1) res = combine(res, base);
    base = combine(base, base);
    k >>= 1;
  }
  Z ans = 0;
  for (int i = 0; i < L; ++i) ans += res[i] * s[i];
  return ans;
}
