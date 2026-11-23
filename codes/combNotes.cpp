// Unsigned Stirling numbers of the 1st kind |s(i, j)| mod MOD.
inline vvi stirling1(int n) {
  vvi s(n + 1, vi(n + 1, 0));
  s[0][0] = 1;
  for (int i = 1; i <= n; ++i)
    for (int j = 1; j <= i; ++j)
      s[i][j] = static_cast<int>((s[i - 1][j - 1] + i64(i - 1) * s[i - 1][j]) % MOD);
  return s;
}

// Stirling numbers of the 2nd kind S(i, j) mod MOD.
inline vvi stirling2(int n) {
  vvi s(n + 1, vi(n + 1, 0));
  s[0][0] = 1;
  for (int i = 1; i <= n; ++i)
    for (int j = 1; j <= i; ++j)
      s[i][j] = static_cast<int>((s[i - 1][j - 1] + i64(j) * s[i - 1][j]) % MOD);
  return s;
}

inline v64 bell_numbers(int n) {
  v64 b(n + 1, 0), cur(n + 1, 0);
  b[0] = cur[0] = 1;
  for (int i = 1; i <= n; ++i) {
    v64 nxt(i + 1);
    nxt[0] = cur[i - 1];
    for (int j = 1; j <= i; ++j) nxt[j] = (nxt[j - 1] + cur[j - 1]) % MOD;
    cur = move(nxt);
    b[i] = cur[0];
  }
  return b;
}

inline v64 catalan_numbers(int n) {
  v64 inv(n + 2, 1), c(n + 1, 1);
  for (int i = 2; i <= n + 1; ++i)
    inv[i] = MOD - (MOD / i) * inv[MOD % i] % MOD;
  for (int i = 1; i <= n; ++i)
    c[i] = c[i - 1] * (4 * i - 2) % MOD * inv[i + 1] % MOD;
  return c;
}

inline v64 derangements(int n) {
  v64 d(n + 1, 0);
  d[0] = 1;
  if (n >= 1) d[1] = 0;
  for (int i = 2; i <= n; ++i)
    d[i] = i64(i - 1) * (d[i - 1] + d[i - 2]) % MOD;
  return d;
}

// O(n sqrt n) partition numbers p(0..n) mod MOD via pentagonal number theorem.
inline v64 partition_numbers(int n) {
  v64 p(n + 1, 0);
  p[0] = 1;
  for (int i = 1; i <= n; ++i) {
    for (int k = 1;; ++k) {
      int g1 = k * (3 * k - 1) / 2;
      int g2 = k * (3 * k + 1) / 2;
      if (g1 > i) break;
      i64 sgn = (k & 1) ? 1 : -1;
      p[i] = (p[i] + sgn * p[i - g1]) % MOD;
      if (g2 <= i) p[i] = (p[i] + sgn * p[i - g2]) % MOD;
    }
    if (p[i] < 0) p[i] += MOD;
  }
  return p;
}
