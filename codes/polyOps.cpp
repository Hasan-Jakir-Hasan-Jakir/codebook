// Requires: NTT.cpp
using Poly = vector<NttMint>;

inline void poly_trim(Poly& a) {
  while (!a.empty() && a.back() == 0) a.pop_back();
}

inline Poly poly_add(Poly a, const Poly& b) {
  if (a.size() < b.size()) a.resize(b.size(), 0);
  for (size_t i = 0; i < b.size(); ++i) a[i] += b[i];
  return a;
}

inline Poly poly_sub(Poly a, const Poly& b) {
  if (a.size() < b.size()) a.resize(b.size(), 0);
  for (size_t i = 0; i < b.size(); ++i) a[i] -= b[i];
  return a;
}

inline Poly poly_deriv(const Poly& a) {
  if (a.size() <= 1) return {};
  Poly res(a.size() - 1);
  for (size_t i = 1; i < a.size(); ++i) res[i - 1] = a[i] * static_cast<i64>(i);
  return res;
}

inline Poly poly_integ(const Poly& a) {
  Poly res(a.size() + 1, 0);
  for (size_t i = 0; i < a.size(); ++i)
    res[i + 1] = a[i] * NttMint(static_cast<i64>(i + 1)).inv();
  return res;
}

inline Poly poly_inv(const Poly& a, int n) {
  Poly b{a[0].inv()};
  for (int m = 1; m < n; m <<= 1) {
    int lim = min(static_cast<int>(a.size()), m << 1);
    Poly a_cut(a.begin(), a.begin() + lim);
    Poly ab = poly_mul(a_cut, b);
    ab.resize(m << 1, 0);
    for (auto& x : ab) x = -x;
    ab[0] += 2;
    b = poly_mul(b, ab);
    b.resize(m << 1);
  }
  b.resize(n);
  return b;
}

inline Poly poly_log(const Poly& a, int n) {
  Poly da = poly_deriv(Poly(a.begin(), a.begin() + min<int>(a.size(), n)));
  Poly prod = poly_mul(da, poly_inv(a, n));
  prod.resize(max(0, n - 1));
  Poly res = poly_integ(prod);
  res.resize(n);
  return res;
}

inline Poly poly_exp(const Poly& a, int n) {
  Poly b{1};
  for (int m = 1; m < n; m <<= 1) {
    int k = m << 1;
    Poly lnb = poly_log(b, k);
    Poly diff(k, 0);
    diff[0] = 1;
    for (int i = 0; i < k; ++i) {
      diff[i] -= lnb[i];
      if (i < static_cast<int>(a.size())) diff[i] += a[i];
    }
    b = poly_mul(b, diff);
    b.resize(k);
  }
  b.resize(n);
  return b;
}

inline int poly_sqrt_mod(int a) {
  NttMint ma(a);
  if (ma == 0) return 0;
  if (ma.pow((NTT_MOD - 1) / 2) != 1) return -1;
  i64 q = NTT_MOD - 1;
  int s = 0;
  while ((q & 1) == 0) q >>= 1, ++s;
  NttMint z = 2;
  while (z.pow((NTT_MOD - 1) / 2) != NTT_MOD - 1) z += 1;
  int m = s;
  NttMint c = z.pow(q), t = ma.pow(q), r = ma.pow((q + 1) / 2);
  while (t != 1) {
    int i = 1;
    NttMint tt = t * t;
    while (tt != 1) tt *= tt, ++i;
    NttMint b = c.pow(i64(1) << (m - i - 1));
    m = i;
    c = b * b;
    t *= c;
    r *= b;
  }
  return r.val();
}

// Returns {} if no square root exists mod x^n.
inline Poly poly_sqrt(const Poly& a, int n) {
  int k = 0;
  while (k < static_cast<int>(a.size()) && a[k] == 0) ++k;
  if (k == static_cast<int>(a.size()) || k >= n) return Poly(n, 0);
  if (k & 1) return {};
  int s0 = poly_sqrt_mod(a[k].val());
  if (s0 == -1) return {};
  Poly a0(a.begin() + k, a.end());
  int target = n - k / 2;
  Poly b{NttMint(s0)};
  NttMint inv2 = NttMint(2).inv();
  for (int m = 1; m < target; m <<= 1) {
    int lim = min(static_cast<int>(a0.size()), m << 1);
    Poly ac(a0.begin(), a0.begin() + lim);
    Poly q = poly_mul(ac, poly_inv(b, m << 1));
    q.resize(m << 1);
    b.resize(m << 1);
    for (int i = 0; i < (m << 1); ++i) b[i] = (b[i] + q[i]) * inv2;
  }
  b.resize(target);
  Poly res(k / 2, 0);
  res.insert(res.end(), all(b));
  res.resize(n);
  return res;
}

inline pair<Poly, Poly> poly_divmod(Poly a, Poly b) {
  poly_trim(a);
  poly_trim(b);
  if (a.size() < b.size()) return {{}, a};
  int da = static_cast<int>(a.size()), db = static_cast<int>(b.size());
  int dq = da - db + 1;
  Poly ra = a, rb = b;
  reverse(all(ra));
  reverse(all(rb));
  ra.resize(dq);
  Poly q = poly_mul(ra, poly_inv(rb, dq));
  q.resize(dq);
  reverse(all(q));
  Poly r = poly_sub(move(a), poly_mul(b, q));
  poly_trim(q);
  poly_trim(r);
  return {q, r};
}
