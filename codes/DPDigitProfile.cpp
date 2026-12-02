// Digit DP & broken-profile domino DP.
// Count ints in [0,n] with digit sum == tgt.
// O(digits * tgt * 10) time.

ll digitDP(ll n, int tgt) {
  if (n<0 || tgt<0)return 0;
  string s = to_string(n);
  int len = sz(s);
  vector<vvll>dp(len, vvll(tgt + 1, vll(2, - 1)));
  // !tight cached; started tracks non-zero.
  auto dfs = [ & ](auto & self, int pos, int sum, bool tight,
    bool started)->ll {
    if (sum>tgt)return 0;
    if (pos == len)return sum == tgt;
    ll & res = dp[pos][sum][started];
    if (!tight && res != - 1)return res;
    int lim = tight?s[pos] - '0':9;
    ll ans = 0;
    for (int dig = 0; dig <= lim; ++dig)
      ans += self(self, pos + 1, sum + dig,
        tight && dig == lim, started || dig>0);
    if (!tight)res = ans;
    return ans;};
  return dfs(dfs, 0, 0, 1, 0);}
// Domino tilings of rows x cols mod MOD.
// O(rc 2^min(r,c)) time, O(2^min(r,c)) space.

ll dominoProfile(int rows, int cols) {
  if ((ll(rows) * cols) & 1)return 0;
  if (rows>cols)swap(rows, cols);
  int full = 1<<rows;
  vll dp(full), ndp(full);
  dp[0] = 1;
  for (int j = 0; j<cols; ++j)
    for (int i = 0; i<rows; ++i) {
      fill(all(ndp), 0);
      int bit0 = 1<<i, bit1 = bit0<<1;
      for (int mask = 0; mask<full; ++mask) {
        if (!dp[mask])continue;
        auto add = [ & ](int nmask) {
          if ((ndp[nmask] += dp[mask]) >= MOD)
            ndp[nmask] -= MOD;};
        // Frontier bit set: already covered.
        if (mask & bit0)add(mask ^ bit0);
        else {
          add(mask | bit0);
          if (i + 1<rows && !(mask & bit1))add(mask | bit1);}}
      swap(dp, ndp);}
  return dp[0];}
