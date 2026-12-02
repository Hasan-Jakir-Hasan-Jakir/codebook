// Linear sieve, divisor zeta/Mobius.
// O(n) sieve & mem, O(log x) factor.
// zeta/mobius: 1-idx, m<=n after init(n).
struct Sieve {
  int n = 0;
  vi primes, spf, phi, mu, tau;
  vll sigma;

  Sieve(int m = 0) {
    if (m)init(m);}

  void init(int lim) {
    n = lim;
    primes.clear();
    spf = phi = mu = tau = vi(n + 1, 0);
    sigma.assign(n + 1, 0);
    vi minExp(n + 1, 0);
    vll minSum(n + 1, 0);
    if (n >= 1)phi[1] = mu[1] = tau[1] = sigma[1] = 1;
    for (int i = 2; i <= n; ++i) {
      if (!spf[i]) {
        spf[i] = i;
        primes.push_back(i);
        phi[i] = i - 1;
        mu[i] = - 1;
        tau[i] = 2;
        minExp[i] = 1;
        sigma[i] = minSum[i] = i + 1;}
      for (int p:primes) {
        if (ll(i) * p>n)break;
        int ip = i * p;
        spf[ip] = p;
        if (i % p == 0) {
          phi[ip] = phi[i] * p;
          mu[ip] = 0;
          minExp[ip] = minExp[i] + 1;
          tau[ip] =
            tau[i] / (minExp[i] + 1) * (minExp[ip] + 1);
          minSum[ip] = minSum[i] * p + 1;
          sigma[ip] = sigma[i] / minSum[i] * minSum[ip];
          break;}
        phi[ip] = phi[i] * (p - 1);
        mu[ip] = - mu[i];
        minExp[ip] = 1;
        tau[ip] = tau[i] * 2;
        minSum[ip] = 1 + p;
        sigma[ip] = sigma[i] * (1 + p);}}}

  vpii factor(int x)const {
    vpii res;
    while (x>1) {
      int p = spf[x], cnt = 0;
      while (spf[x] == p)x /= p, ++cnt;
      res.push_back({p, cnt});}
    return res;}

  vll zeta(vll f)const {
    int m = sz(f) - 1;
    for (int p:primes) {
      if (p>m)break;
      for (int i = 1; i * p <= m; ++i)f[i * p] += f[i];}
    return f;}

  vll mobius(vll f)const {
    int m = sz(f) - 1;
    for (int p:primes) {
      if (p>m)break;
      for (int i = m / p; i >= 1; --i)f[i * p] -= f[i];}
    return f;}};
// 1-indexed (f*g)[k]=sum_{d|k}f[d]g[k/d].

vll dirConv(const vll & f, const vll & g) {
  int m = min(sz(f), sz(g)) - 1;
  vll res(m + 1, 0);
  for (int d = 1; d <= m; ++d)
    if (f[d])
      for (int q = 1; d * q <= m; ++q)
        res[d * q] += f[d] * g[q];
  return res;}
