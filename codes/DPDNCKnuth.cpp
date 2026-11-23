// O(k n log n) Divide & Conquer DP: split [0, n) into k non-empty parts.
// Requires cost(l, r) for [l, r) to satisfy quadrangle inequality.
template <class Cost>
v64 dnc_dp(int k, int n, Cost&& cost) {
  v64 cur(n + 1, INF), nxt(n + 1, INF);
  cur[0] = 0;
  for (int step = 1; step <= k; ++step) {
    fill(all(nxt), INF);
    auto dnc = [&](auto& self, int l, int r, int optl, int optr) -> void {
      if (l > r) return;
      int mid = (l + r) >> 1;
      pair<i64, int> best{INF, optl};
      for (int j = optl; j <= min(mid - 1, optr); ++j) {
        if (cur[j] >= INF) continue;
        i64 v = cur[j] + cost(j, mid);
        if (v < best.first) best = {v, j};
      }
      nxt[mid] = best.first;
      int opt = best.second;
      self(self, l, mid - 1, optl, opt);
      self(self, mid + 1, r, opt, optr);
    };
    if (step <= n) dnc(dnc, step, n, step - 1, n - 1);
    swap(cur, nxt);
  }
  return cur;
}

// O(n^2) Knuth Optimization on [0, n): dp[l][r] = min_{l<m<r}(dp[l][m]+dp[m][r]) + cost(l, r).
template <class Cost>
pair<i64, vvi> knuth_dp(int n, Cost&& cost) {
  if (n <= 0) return {0, {}};
  vv64 dp(n + 1, v64(n + 1, 0));
  vvi opt(n + 1, vi(n + 1, 0));
  for (int i = 0; i < n; ++i) opt[i][i + 1] = i;
  for (int len = 2; len <= n; ++len) {
    for (int l = 0; l + len <= n; ++l) {
      int r = l + len;
      dp[l][r] = INF;
      int lo = max(l + 1, opt[l][r - 1]);
      int hi = min(r - 1, opt[l + 1][r]);
      i64 c = cost(l, r);
      for (int m = lo; m <= hi; ++m) {
        i64 v = dp[l][m] + dp[m][r] + c;
        if (v < dp[l][r]) {
          dp[l][r] = v;
          opt[l][r] = m;
        }
      }
    }
  }
  return {dp[0][n], opt};
}
