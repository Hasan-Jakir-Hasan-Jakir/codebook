// Digit DP skeleton: count integers in [0, n] with digit sum == target_sum.
inline i64 digit_dp_count(i64 n, int target_sum) {
  if (n < 0 || target_sum < 0) return 0;
  string s = to_string(n);
  int m = static_cast<int>(s.size());
  vector<vv64> memo(m, vv64(target_sum + 1, v64(2, -1)));
  auto dfs = [&](auto& self, int pos, int sum, bool tight, bool started) -> i64 {
    if (sum > target_sum) return 0;
    if (pos == m) return sum == target_sum ? 1 : 0;
    if (!tight && memo[pos][sum][started] != -1) return memo[pos][sum][started];
    int lim = tight ? (s[pos] - '0') : 9;
    i64 res = 0;
    for (int d = 0; d <= lim; ++d) {
      bool nstarted = started || (d != 0);
      res += self(self, pos + 1, sum + d, tight && (d == lim), nstarted);
    }
    if (!tight) memo[pos][sum][started] = res;
    return res;
  };
  return dfs(dfs, 0, 0, true, false);
}

// Broken profile DP: number of domino tilings of a rows x cols grid mod MOD.
inline i64 broken_profile_domino(int rows, int cols) {
  if (rows <= 0 || cols <= 0) return 1;
  if ((i64(rows) * cols) & 1) return 0;
  if (rows > cols) swap(rows, cols);
  int full = 1 << rows;
  v64 dp(full, 0), ndp(full, 0);
  dp[0] = 1;
  for (int c = 0; c < cols; ++c) {
    for (int r = 0; r < rows; ++r) {
      fill(all(ndp), 0);
      int cur_bit = 1 << r, nxt_bit = 1 << (r + 1);
      for (int mask = 0; mask < full; ++mask) {
        if (!dp[mask]) continue;
        if (mask & cur_bit) {
          ndp[mask ^ cur_bit] = (ndp[mask ^ cur_bit] + dp[mask]) % MOD;
        } else {
          ndp[mask | cur_bit] = (ndp[mask | cur_bit] + dp[mask]) % MOD;
          if (r + 1 < rows && !(mask & nxt_bit))
            ndp[mask | nxt_bit] = (ndp[mask | nxt_bit] + dp[mask]) % MOD;
        }
      }
      swap(dp, ndp);
    }
  }
  return dp[0];
}
