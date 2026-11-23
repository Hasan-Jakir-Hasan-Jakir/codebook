// Sum_{i=0}^{n-1} floor((a*i + b) / m), requires n >= 0, m > 0.
inline i64 floor_sum(i64 n, i64 m, i64 a, i64 b) {
  using i128 = __int128_t;
  i128 ans = 0;
  i128 nn = n, mm = m, aa = a, bb = b;
  while (nn > 0) {
    if (aa < 0 || aa >= mm) {
      i128 q = aa >= 0 ? aa / mm : -((-aa + mm - 1) / mm);
      ans += nn * (nn - 1) / 2 * q;
      aa -= q * mm;
    }
    if (bb < 0 || bb >= mm) {
      i128 q = bb >= 0 ? bb / mm : -((-bb + mm - 1) / mm);
      ans += nn * q;
      bb -= q * mm;
    }
    i128 y_max = aa * nn + bb;
    if (y_max < mm) break;
    nn = y_max / mm;
    bb = y_max % mm;
    swap(mm, aa);
  }
  return static_cast<i64>(ans);
}

// O(N) Lagrange interpolation given y[i] = P(i) for i in [0, n), prime mod > n.
inline i64 lagrange_consecutive(const v64& y, i64 x, i64 mod = MOD) {
  int n = static_cast<int>(y.size());
  if (n == 0) return 0;
  i64 xm = (x % mod + mod) % mod;
  if (x >= 0 && x < n) return (y[x] % mod + mod) % mod;
  auto mpw = [&](i64 a, i64 e) {
    i64 r = 1 % mod;
    a %= mod;
    while (e > 0) {
      if (e & 1) r = r * a % mod;
      a = a * a % mod;
      e >>= 1;
    }
    return r;
  };
  v64 fac(n, 1), ifac(n, 1), pref(n, 1), suff(n, 1);
  for (int i = 1; i < n; ++i) fac[i] = fac[i - 1] * i % mod;
  ifac[n - 1] = mpw(fac[n - 1], mod - 2);
  for (int i = n - 2; i >= 0; --i) ifac[i] = ifac[i + 1] * (i + 1) % mod;
  for (int i = 1; i < n; ++i)
    pref[i] = pref[i - 1] * ((xm - (i - 1) + mod) % mod) % mod;
  for (int i = n - 2; i >= 0; --i)
    suff[i] = suff[i + 1] * ((xm - (i + 1) + mod) % mod) % mod;
  i64 ans = 0;
  for (int i = 0; i < n; ++i) {
    i64 yi = (y[i] % mod + mod) % mod;
    i64 term = yi * pref[i] % mod * suff[i] % mod * ifac[i] % mod *
               ifac[n - 1 - i] % mod;
    if ((n - 1 - i) & 1) ans = (ans - term + mod) % mod;
    else ans = (ans + term) % mod;
  }
  return ans;
}
