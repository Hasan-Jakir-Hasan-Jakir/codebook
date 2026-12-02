// Min-cost assignment (Hungarian), 0-indexed.
// O(n^2 m) time, O(n+m) space; needs n <= m.
// Neg costs ok; returns {min_cost, row_col}.

pair<ll, vi>hungarian(const vvll & cost) {
  int n = sz(cost), m = sz(cost[0]);
  vll potR(n + 1), potC(m + 1);
  vi matchC(m + 1), prvC(m + 1);
  for (int i = 1; i <= n; ++i) {
    matchC[0] = i;
    int col = 0;
    vll slack(m + 1, INF);
    vi used(m + 1);
    do {
      used[col] = 1;
      int row = matchC[col], nxtC = 0;
      ll delta = INF;
      for (int j = 1; j <= m; ++j) {
        if (used[j])continue;
        ll cur = cost[row - 1][j - 1] - potR[row] - potC[j];
        if (cur<slack[j])slack[j] = cur, prvC[j] = col;
        if (slack[j]<delta)delta = slack[j], nxtC = j;}
      // Shift potentials; delta >= 0.
      for (int j = 0; j <= m; ++j)
        if (used[j])potR[matchC[j]] += delta, potC[j] -= delta;
        else slack[j] -= delta;
      col = nxtC;}while (matchC[col]);
    do {
      int prv = prvC[col];
      matchC[col] = matchC[prv], col = prv;}while (col);}
  vi ans(n);
  for (int j = 1; j <= m; ++j)
    if (matchC[j])ans[matchC[j] - 1] = j - 1;
  // -potC[0] tracks total min assignment cost.
  return{ - potC[0], ans};}
