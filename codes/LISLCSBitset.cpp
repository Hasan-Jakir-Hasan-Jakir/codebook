// Strictly inc LIS & bit-parallel LCS length.
// lisIdx O(n log n), lcsBitset O(|a||b|/64).
// Non-decreasing: swap lower_bound -> upper_.

vi lisIdx(const vll & arr) {
  int n = sz(arr);
  vll tails;
  vi tailIdx, prv(n, - 1);
  for (int i = 0; i<n; ++i) {
    int pos = lower_bound(all(tails), arr[i]) - begin(tails);
    if (pos == sz(tails)) {
      tails.push_back(arr[i]);
      tailIdx.push_back(i);
    }else tails[pos] = arr[i], tailIdx[pos] = i;
    if (pos>0)prv[i] = tailIdx[pos - 1];}
  vi res;
  int cur = sz(tailIdx)?tailIdx.back(): - 1;
  for (int i = cur; i >= 0; i = prv[i])res.push_back(i);
  reverse(all(res));
  return res;}
// Hyyro bit-parallel LCS; O(min(|a|,|b|)) mem.

int lcsBitset(const string & a, const string & b) {
  if (sz(a)<sz(b))return lcsBitset(b, a);
  int m = sz(b), words = (m + 63) / 64;
  if (!m)return 0;
  vector<vector<ull>>pos(256, vector<ull>(words));
  for (int j = 0; j<m; ++j)
    pos[uint8_t(b[j])][j>>6] |= 1ULL<<(j & 63);
  vector<ull>dp(words);
  for (char c:a) {
    auto & mask = pos[uint8_t(c)];
    // dp'=x&(x^(x-((dp<<1)|1))).
    ull carry = 1, borrow = 0;
    for (int k = 0; k<words; ++k) {
      ull x = dp[k] | mask[k];
      ull shifted = (dp[k]<<1) | carry;
      carry = dp[k]>>63;
      ull diff = x - shifted;
      ull nextBw = (x<shifted) | (diff<borrow);
      diff -= borrow, borrow = nextBw;
      dp[k] = x & (x ^ diff);}}
  int ans = 0;
  for (ull word:dp)ans += __builtin_popcountll(word);
  return ans;}
