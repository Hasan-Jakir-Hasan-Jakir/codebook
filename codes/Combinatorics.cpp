/* Description: Precomputed factorials and inverse factorials mod prime p
 *   (2 <= p <= 3e9): nCr, nPr, Catalan, stars-and-bars, and Lucas theorem.
 *   Requires template.cpp and ModPow.cpp (uses modpow when p == mod).
 * Usage: Comb c(lim); // default p = mod; use Comb c(p - 1, p) for Lucas.
 *   nCr(a,b), nPr(a,b): a <= c.n; catalan(a): 2*a <= c.n; inv(x): 1 <= x <= c.n;
 *   stars_bars(a,k): x_1+..+x_k=a (x_i>=0), a+k-1 <= c.n;
 *   stars_bars_pos(a,k): x_i>=1; lucas(a,b): requires lim >= p - 1.
 * Time: O(lim + log p) init; O(1) queries; O(log_p b) Lucas.
 * Space: O(lim) */
struct Comb {
  int n;
  ll p;
  V<ll> fact, invf;
  explicit Comb(int lim = 0, ll p_ = mod)
      : n(int(min<ll>(max(0, lim), p_ - 1))), p(p_), fact(n + 1, 1), invf(n + 1, 1) {
    rep(i, 1, n + 1) fact[i] = fact[i - 1] * i % p;
    invf[n] = powm(fact[n], p - 2);
    for (int i = n; i >= 1; --i) invf[i - 1] = invf[i] * i % p;
  }
  ll powm(ll b, ll e) const {
    b %= p;
    if (p == mod) return modpow(b, e);
    ll a = 1;
    for (; e > 0; b = b * b % p, e >>= 1) if (e & 1) a = a * b % p;
    return a;
  }
  ll inv(int x) const { return fact[x - 1] * invf[x] % p; }
  ll nCr(int a, int b) const {
    if (b < 0 || b > a) return 0;
    return fact[a] * invf[b] % p * invf[a - b] % p;
  }
  ll nPr(int a, int b) const {
    if (b < 0 || b > a) return 0;
    return fact[a] * invf[a - b] % p;
  }
  ll catalan(int a) const {
    if (a <= 0) return a == 0;
    return fact[2 * a] * invf[a] % p * invf[a + 1] % p;
  }
  ll stars_bars(int a, int k) const {
    if (a < 0 || k <= 0) return a == 0 && k == 0;
    return nCr(a + k - 1, k - 1);
  }
  ll stars_bars_pos(int a, int k) const {
    if (a < k || k < 0) return 0;
    return stars_bars(a - k, k);
  }
  ll lucas(ll a, ll b) const {
    if (b < 0 || b > a) return 0;
    ll res = 1;
    for (; b; a /= p, b /= p) {
      res = res * nCr(int(a % p), int(b % p)) % p;
      if (!res) return 0;
    }
    return res;
  }
};
