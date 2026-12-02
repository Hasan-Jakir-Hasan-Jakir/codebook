// Combinatorial DP tables mod MOD (prime > n+1
// needed for catalan).
// O(n^2): unsigned Stirling 1st kind |s(i, j)|
// (# perms of i with j cycles).

vvi stirling1(int n) {
  vvi s(n + 1, vi(n + 1, 0));
  s[0][0] = 1;
  for (int i = 1; i <= n; ++i)
    for (int j = 1; j <= i; ++j)
      s[i][j] =
        int((s[i - 1][j - 1] + ll(i - 1) * s[i - 1][j]) % MOD);
  return s;}
// O(n^2): Stirling 2nd kind S(i, j) mod MOD
// (partitions of i labeled into j sets).

vvi stirling2(int n) {
  vvi s(n + 1, vi(n + 1, 0));
  s[0][0] = 1;
  for (int i = 1; i <= n; ++i)
    for (int j = 1; j <= i; ++j)
      s[i][j] =
        int((s[i - 1][j - 1] + ll(j) * s[i - 1][j]) % MOD);
  return s;}
// O(n^2) time, O(n) space: Bell numbers B[0..n]
// (total partitions of i items) via triangle.

vll bell(int n) {
  vll b(n + 1, 0), c(n + 1, 0);
  b[0] = c[0] = 1;
  for (int i = 1; i <= n; ++i) {
    vll nxt(i + 1);
    nxt[0] = c[i - 1];
    for (int j = 1; j <= i; ++j)
      nxt[j] = (nxt[j - 1] + c[j - 1]) % MOD;
    c = move(nxt);
    b[i] = c[0];}
  return b;}
// O(n): Catalan C[0..n] mod prime MOD (> n+1).

vll catalan(int n) {
  vll inv(n + 2, 1), c(n + 1, 1);
  for (int i = 2; i <= n + 1; ++i)
    inv[i] = MOD - MOD / i * inv[MOD % i] % MOD;
  for (int i = 1; i <= n; ++i)
    c[i] = c[i - 1] * (4 * i - 2) % MOD * inv[i + 1] % MOD;
  return c;}
// O(n): derangements D[0..n] (no fixed pts).

vll derangements(int n) {
  vll d(n + 1, 0);
  d[0] = 1;
  for (int i = 2; i <= n; ++i)
    d[i] = ll(i - 1) * (d[i - 1] + d[i - 2]) % MOD;
  return d;}
// O(n sqrt n): partition numbers p(0..n) mod
// MOD via Euler's pentagonal number theorem.

vll partitions(int n) {
  vll p(n + 1, 0);
  p[0] = 1;
  for (int i = 1; i <= n; ++i) {
    for (int k = 1;; ++k) {
      int g1 = k * (3 * k - 1) / 2, g2 = k * (3 * k + 1) / 2;
      if (g1>i)break;
      ll s = (k & 1)?1: - 1;
      p[i] = (p[i] + s * p[i - g1]) % MOD;
      if (g2 <= i)p[i] = (p[i] + s * p[i - g2]) % MOD;}
    if (p[i]<0)p[i] += MOD;}
  return p;}
