/* Description: Linear sieve for smallest prime factor (spf), Mobius (mu),
 *   Euler totient (phi), their prefix sums (pmu, pphi), Dirichlet zeta/Mobius
 *   transforms (1-indexed a[1..m], m <= n), and harmonic-blocked sum_mu/coprime.
 * Usage: MobiusSieve s(n); s.div_mobius(g); s.mul_mobius(g);
 *   s.sum_mu(a, b, f) computes sum_{d=1}^{min(a,b)} mu[d] * f(a/d, b/d) (min <= n).
 *   s.coprime(a, b) counts pairs 1<=x<=a, 1<=y<=b with gcd(x,y)=1 (min <= n).
 * Time: O(n) init; O(m log log m) zeta/Mobius; O(sqrt(min(a,b))) sum_mu/coprime.
 * Space: O(n) */
struct MobiusSieve {
  int n;
  vi primes, spf, mu, phi, pmu;
  V<ll> pphi;
  explicit MobiusSieve(int n_ = 0)
      : n(n_), spf(n + 1), mu(n + 1), phi(n + 1), pmu(n + 1), pphi(n + 1) {
    if (n >= 1) spf[1] = mu[1] = phi[1] = 1;
    rep(i, 2, n + 1) {
      if (!spf[i]) spf[i] = i, mu[i] = -1, phi[i] = i - 1, primes.push_back(i);
      for (int p : primes) {
        if (p > spf[i] || 1LL * i * p > n) break;
        spf[i * p] = p;
        if (p == spf[i]) { mu[i * p] = 0; phi[i * p] = phi[i] * p; break; }
        mu[i * p] = -mu[i];
        phi[i * p] = phi[i] * (p - 1);
      }
    }
    rep(i, 1, n + 1) pmu[i] = pmu[i - 1] + mu[i], pphi[i] = pphi[i - 1] + phi[i];
  }
  template<class T> void div_zeta(V<T>& a) const {
    int m = sz(a) - 1;
    for (int p : primes) {
      if (p > m) break;
      for (int i = 1; i <= m / p; ++i) a[i * p] += a[i];
    }
  }
  template<class T> void div_mobius(V<T>& a) const {
    int m = sz(a) - 1;
    for (int p : primes) {
      if (p > m) break;
      for (int i = m / p; i >= 1; --i) a[i * p] -= a[i];
    }
  }
  template<class T> void mul_zeta(V<T>& a) const {
    int m = sz(a) - 1;
    for (int p : primes) {
      if (p > m) break;
      for (int i = m / p; i >= 1; --i) a[i] += a[i * p];
    }
  }
  template<class T> void mul_mobius(V<T>& a) const {
    int m = sz(a) - 1;
    for (int p : primes) {
      if (p > m) break;
      for (int i = 1; i <= m / p; ++i) a[i] -= a[i * p];
    }
  }
  template<class F> ll sum_mu(ll a, ll b, F&& f) const {
    ll m = min(a, b), res = 0;
    for (ll l = 1, r; l <= m; l = r + 1) {
      ll x = a / l, y = b / l;
      r = min(a / x, b / y);
      res += ll(pmu[r] - pmu[l - 1]) * f(x, y);
    }
    return res;
  }
  ll coprime(ll a, ll b) const {
    return sum_mu(a, b, [](ll x, ll y) { return x * y; });
  }
};
