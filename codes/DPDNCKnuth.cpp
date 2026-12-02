// D&C DP: k parts min sum of sq; Knuth: merge.
// D&C O(kn log n), Knuth O(n^2); arr[0..n).

ll dncCost(const vll & pref, int l, int r) {
  ll s = pref[r] - pref[l];
  return s * s;}

vll dncDP(int k, const vll & arr) {
  int n = sz(arr);
  vll pref(n + 1);
  for (int i = 0; i<n; ++i)pref[i + 1] = pref[i] + arr[i];
  vll cur(n + 1, INF), nxt(n + 1, INF);
  cur[0] = 0;
  for (int step = 1; step <= k; ++step) {
    fill(all(nxt), INF);
    auto rec = [ & ](auto & self, int l, int r, int lo,
      int hi)->void {
      if (l>r)return;
      int mid = (l + r) / 2, opt = lo;
      ll best = INF;
      for (int j = lo; j <= min(mid - 1, hi); ++j)
        if (cur[j]<INF) {
          ll val = cur[j] + dncCost(pref, j, mid);
          if (val<best)best = val, opt = j;}
      nxt[mid] = best;
      self(self, l, mid - 1, lo, opt);
      self(self, mid + 1, r, opt, hi);};
    rec(rec, step, n, step - 1, n - 1);
    swap(cur, nxt);}
  return cur;}

ll knuthCost(const vll & pref, int l, int r) {
  return pref[r] - pref[l];}

ll knuthDP(const vll & arr) {
  int n = sz(arr);
  if (n <= 1)return 0;
  vll pref(n + 1);
  for (int i = 0; i<n; ++i)pref[i + 1] = pref[i] + arr[i];
  vvll dp(n + 1, vll(n + 1));
  vvi opt(n + 1, vi(n + 1));
  for (int i = 0; i<n; ++i)opt[i][i + 1] = i;
  for (int len = 2; len <= n; ++len)
    for (int l = 0; l + len <= n; ++l) {
      int r = l + len;
      ll & best = dp[l][r];
      best = INF;
      int lo = max(l + 1, opt[l][r - 1]);
      int hi = min(r - 1, opt[l + 1][r]);
      ll base = knuthCost(pref, l, r);
      for (int mid = lo; mid <= hi; ++mid) {
        ll val = dp[l][mid] + dp[mid][r] + base;
        if (val<best)best = val, opt[l][r] = mid;}}
  return dp[0][n];}
