// Requires: modint.cpp
template <int M = MOD>
struct Comb {
  using Z = ModInt<M>;
  vector<Z> fac, ifac, inv;

  explicit Comb(int n = 0) { init(n); }

  void init(int n) {
    fac.assign(n + 1, 1);
    ifac.assign(n + 1, 1);
    inv.assign(n + 1, 0);
    for (int i = 1; i <= n; ++i) fac[i] = fac[i - 1] * i;
    ifac[n] = fac[n].inv();
    for (int i = n - 1; i >= 0; --i) ifac[i] = ifac[i + 1] * (i + 1);
    for (int i = 1; i <= n; ++i) inv[i] = fac[i - 1] * ifac[i];
  }

  Z nCr(int n, int r) const {
    if (r < 0 || r > n) return 0;
    return fac[n] * ifac[r] * ifac[n - r];
  }

  Z nPr(int n, int r) const {
    if (r < 0 || r > n) return 0;
    return fac[n] * ifac[n - r];
  }

  // Choose k items with replacement from n types.
  Z stars_bars(int n, int k) const {
    if (n == 0 && k == 0) return 1;
    if (n <= 0 || k < 0) return 0;
    return nCr(n + k - 1, k);
  }
};

struct Lucas {
  int p = 2;
  v64 fac, ifac;

  explicit Lucas(int p) : p(p), fac(p, 1), ifac(p, 1) {
    for (int i = 1; i < p; ++i) fac[i] = fac[i - 1] * i % p;
    i64 a = fac[p - 1], e = p - 2, r = 1;
    while (e > 0) {
      if (e & 1) r = r * a % p;
      a = a * a % p;
      e >>= 1;
    }
    ifac[p - 1] = r;
    for (int i = p - 2; i >= 0; --i) ifac[i] = ifac[i + 1] * (i + 1) % p;
  }

  i64 small_ncr(int n, int r) const {
    if (r < 0 || r > n) return 0;
    return fac[n] * ifac[r] % p * ifac[n - r] % p;
  }

  i64 nCr(i64 n, i64 r) const {
    if (r < 0 || r > n) return 0;
    i64 res = 1;
    while (n > 0 || r > 0) {
      int ni = static_cast<int>(n % p), ri = static_cast<int>(r % p);
      if (ri > ni) return 0;
      res = res * small_ncr(ni, ri) % p;
      n /= p;
      r /= p;
    }
    return res;
  }
};
