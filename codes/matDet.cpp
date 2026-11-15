// Determinant of v mod MOD via Gaussian elimination
// TS:n^3, n^2; req: MOD prime, 0-idx v n*n, n >= 1
using vi = vector<int>;
using vvi = vector<vi>;
int modPow(i64 b, i64 e);

i64 matDet(vvi v) {
  int n = size(v);
  for (auto &w : v)
    for (int &i : w)
      if ((i %= MOD) < 0) i += MOD;
  i64 ans = 1;
  for (int i = 0; i < n; ++i) {
    int j = i;
    while (j < n && v[j][i] == 0) ++j;
    if (j == n) return 0;
    if (j != i) {
      swap(v[i], v[j]);
      ans = MOD - ans; }
    ans = ans * v[i][i] % MOD;
    i64 inv = modPow(v[i][i], MOD - 2);
    for (int r = i + 1; r < n; ++r) {
      if (v[r][i] == 0) continue;
      i64 f = v[r][i] * inv % MOD;
      for (int c = i + 1; c < n; ++c) {
        v[r][c] = (v[r][c] - f * v[i][c]) % MOD;
        if (v[r][c] < 0) v[r][c] += MOD; }}}
  return ans; }
