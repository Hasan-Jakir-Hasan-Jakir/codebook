/* Description: Digit DP on [0, s] (tight & leading zero) and
 *   Broken-Profile (bitmask grid) DP.
 *   digit_dp: step(x,d,z) -> next state in [0,S) or -1 to
 *   prune (z=1: all leading 0s). ok(x,z) accepts final state.
 *   m>0 adds mod m (m<=max(T)); m=0 adds exact.
 *   broken_profile: col-major r x c; bit i = row i frontier.
 *   domino_tilings: 1x2 tilings (g: non-'.' cells blocked).
 * Usage: [L,R]: digit_dp(R,...) - digit_dp(dec_str(L),...);
 *   V<ll> dp(1<<r); dp[0]=1; broken_profile(r, c, dp, trans);
 * Time/Space: digit O(|s|*S*10)/O(S); prof O(r*c*2^r)/O(2^r)*/
string dec_str(string s) {
  int i = sz(s) - 1;
  while (i >= 0 && s[i] == '0') s[i--] = '9';
  if (i < 0) return "";
  s[i]--;
  while (sz(s) > 1 && s[0] == '0') s.erase(s.begin());
  return s;
}
template<class T> void dp_add(T& a, T b, ll m) {
  if constexpr (is_integral_v<T>) if (m) {
    T d = T(m) - b; a = a >= d ? a - d : a + b; return;
  }
  a += b;
}
template<class T = ll, class F, class G>
T digit_dp(const string& s, int S, int s0, F step, G ok,
           ll m = 0) {
  if (s.empty() || m == 1) return T{};
  V<T> dp(S * 4), ndp(S * 4); dp[s0 * 4 + 3] = T{1};
  for (char c : s) {
    fill(all(ndp), T{});
    rep(x, 0, S) rep(t, 0, 2) rep(z, 0, 2) {
      T v = dp[x * 4 + t * 2 + z]; if (v == T{}) continue;
      int lim = t ? c - '0' : 9, nx;
      rep(d, 0, lim + 1) if ((nx = step(x, d, z)) >= 0)
        dp_add(ndp[nx * 4 + (t && d == lim) * 2 + (z && !d)],
               v, m);
    }
    dp.swap(ndp);
  }
  T ans{}; rep(x, 0, S) rep(t, 0, 2) rep(z, 0, 2)
    if (ok(x, z)) dp_add(ans, dp[x * 4 + t * 2 + z], m);
  return ans;
}
template<class T = ll, class F>
V<T> broken_profile(int r, int c, V<T> dp, F trans,
                    T id = T{}) {
  V<T> ndp(1 << r);
  rep(j, 0, c) rep(i, 0, r) {
    fill(all(ndp), id);
    rep(k, 0, 1 << r)
      if (dp[k] != id) trans(i, j, k, dp[k], ndp);
    dp.swap(ndp);
  }
  return dp;
}
ll domino_tilings(int r, int c, ll m = MOD,
                  const V<string>& g = {}) {
  if (m == 1 || (g.empty() && (1LL * r * c & 1))) return 0;
  if (!r || !c) return 1;
  if (g.empty() && r > c) swap(r, c);
  V<ll> init(1 << r); init[0] = 1;
  return broken_profile<ll>(r, c, init,
    [&](int i, int j, int k, ll v, V<ll>& ndp) {
      int occ = (k >> i) & 1;
      if (!g.empty() && g[i][j] != '.') {
        if (!occ) dp_add(ndp[k], v, m);
      } else if (occ) dp_add(ndp[k ^ (1 << i)], v, m);
      else { dp_add(ndp[k | (1 << i)], v, m);
        if (i + 1 < r && !((k >> (i + 1)) & 1) &&
            (g.empty() || g[i + 1][j] == '.'))
          dp_add(ndp[k | (1 << (i + 1))], v, m);
      }
    })[0];
}