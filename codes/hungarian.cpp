// 0-indexed O(n^2 m) Hungarian algorithm (requires n <= m).
// Returns {min_cost, col_for_row}.
inline pair<i64, vi> hungarian(const vv64& a) {
  int n = static_cast<int>(a.size());
  if (n == 0) return {0, {}};
  int m = static_cast<int>(a[0].size());
  v64 u(n + 1, 0), v(m + 1, 0);
  vi p(m + 1, 0), way(m + 1, 0);
  for (int i = 1; i <= n; ++i) {
    p[0] = i;
    int j0 = 0;
    v64 minv(m + 1, INF);
    vector<bool> used(m + 1, false);
    do {
      used[j0] = true;
      int i0 = p[j0], j1 = 0;
      i64 delta = INF;
      for (int j = 1; j <= m; ++j) {
        if (used[j]) continue;
        i64 cur = a[i0 - 1][j - 1] - u[i0] - v[j];
        if (cur < minv[j]) {
          minv[j] = cur;
          way[j] = j0;
        }
        if (minv[j] < delta) {
          delta = minv[j];
          j1 = j;
        }
      }
      for (int j = 0; j <= m; ++j) {
        if (used[j]) {
          u[p[j]] += delta;
          v[j] -= delta;
        } else {
          minv[j] -= delta;
        }
      }
      j0 = j1;
    } while (p[j0] != 0);
    do {
      int j1 = way[j0];
      p[j0] = p[j1];
      j0 = j1;
    } while (j0);
  }
  vi ans(n);
  for (int j = 1; j <= m; ++j)
    if (p[j]) ans[p[j] - 1] = j - 1;
  return {-v[0], ans};
}
