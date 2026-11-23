struct LinearSieve {
  int n = 0;
  vi primes, spf, phi, mu, tau;
  v64 sigma;

  LinearSieve() = default;
  explicit LinearSieve(int n) { init(n); }

  void init(int lim) {
    n = lim;
    primes.clear();
    spf.assign(n + 1, 0);
    phi.assign(n + 1, 0);
    mu.assign(n + 1, 0);
    tau.assign(n + 1, 0);
    sigma.assign(n + 1, 0);
    vi low_cnt(n + 1, 0);
    v64 low_sum(n + 1, 0);
    if (n >= 1) phi[1] = mu[1] = tau[1] = 1, sigma[1] = 1;
    for (int i = 2; i <= n; ++i) {
      if (!spf[i]) {
        spf[i] = i;
        primes.push_back(i);
        phi[i] = i - 1;
        mu[i] = -1;
        tau[i] = 2;
        low_cnt[i] = 1;
        sigma[i] = low_sum[i] = i + 1;
      }
      for (int p : primes) {
        if (i64(i) * p > n) break;
        int ip = i * p;
        spf[ip] = p;
        if (i % p == 0) {
          phi[ip] = phi[i] * p;
          mu[ip] = 0;
          low_cnt[ip] = low_cnt[i] + 1;
          tau[ip] = tau[i] / (low_cnt[i] + 1) * (low_cnt[ip] + 1);
          low_sum[ip] = low_sum[i] * p + 1;
          sigma[ip] = sigma[i] / low_sum[i] * low_sum[ip];
          break;
        }
        phi[ip] = phi[i] * (p - 1);
        mu[ip] = -mu[i];
        low_cnt[ip] = 1;
        tau[ip] = tau[i] * 2;
        low_sum[ip] = 1 + p;
        sigma[ip] = sigma[i] * (1 + p);
      }
    }
  }

  vai2 factorize(int x) const {
    vai2 res;
    while (x > 1) {
      int p = spf[x], c = 0;
      while (x > 1 && spf[x] == p) x /= p, ++c;
      res.push_back({p, c});
    }
    return res;
  }

  // 1-indexed Dirichlet convolution: (f * g)[k] = sum_{d|k} f[d] * g[k/d].
  v64 dirichlet_conv(const v64& f, const v64& g) const {
    int m = static_cast<int>(min(f.size(), g.size())) - 1;
    v64 res(m + 1, 0);
    for (int d = 1; d <= m; ++d) {
      if (f[d] == 0) continue;
      for (int q = 1; d * q <= m; ++q) res[d * q] += f[d] * g[q];
    }
    return res;
  }

  // 1-indexed divisor zeta transform: F[k] = sum_{d|k} f[d] in O(m log log m).
  v64 divisor_zeta(v64 f) const {
    int m = static_cast<int>(f.size()) - 1;
    for (int p : primes) {
      if (p > m) break;
      for (int i = 1; i * p <= m; ++i) f[i * p] += f[i];
    }
    return f;
  }

  // Inverse of divisor_zeta (Mobius transform) in O(m log log m).
  v64 mobius_transform(v64 f) const {
    int m = static_cast<int>(f.size()) - 1;
    for (int p : primes) {
      if (p > m) break;
      for (int i = m / p; i >= 1; --i) f[i * p] -= f[i];
    }
    return f;
  }
};
