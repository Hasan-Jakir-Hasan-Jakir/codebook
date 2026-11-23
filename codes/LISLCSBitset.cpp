// O(N log N) LIS indices (strictly increasing if strict=true, else non-decreasing).
inline vi lis_indices(const v64& a, bool strict = true) {
  int n = static_cast<int>(a.size());
  v64 tails;
  vi tail_id, prev_id(n, -1);
  for (int i = 0; i < n; ++i) {
    auto it = strict ? lower_bound(all(tails), a[i])
                     : upper_bound(all(tails), a[i]);
    int pos = static_cast<int>(it - tails.begin());
    if (pos == static_cast<int>(tails.size())) {
      tails.push_back(a[i]);
      tail_id.push_back(i);
    } else {
      tails[pos] = a[i];
      tail_id[pos] = i;
    }
    if (pos > 0) prev_id[i] = tail_id[pos - 1];
  }
  vi res;
  for (int i = tail_id.empty() ? -1 : tail_id.back(); i != -1; i = prev_id[i])
    res.push_back(i);
  reverse(all(res));
  return res;
}

// O(|a||b| / 64) bitset LCS length.
inline int bitset_lcs(const string& a, const string& b) {
  const string* s1 = &a;
  const string* s2 = &b;
  if (s1->size() < s2->size()) swap(s1, s2);
  int m = static_cast<int>(s2->size());
  if (m == 0) return 0;
  int W = (m + 63) / 64;
  vector<vector<uint64_t>> pos(256, vector<uint64_t>(W, 0));
  for (int j = 0; j < m; ++j)
    pos[static_cast<unsigned char>((*s2)[j])][j >> 6] |= uint64_t(1) << (j & 63);
  vector<uint64_t> dp(W, 0);
  for (char ch : *s1) {
    const auto& p = pos[static_cast<unsigned char>(ch)];
    uint64_t carry = 1, borrow = 0;
    for (int w = 0; w < W; ++w) {
      uint64_t x = dp[w] | p[w];
      uint64_t shifted = (dp[w] << 1) | carry;
      carry = dp[w] >> 63;
      uint64_t t1 = x - shifted;
      uint64_t b1 = x < shifted ? 1 : 0;
      uint64_t t2 = t1 - borrow;
      uint64_t b2 = t1 < borrow ? 1 : 0;
      borrow = b1 | b2;
      dp[w] = x & (x ^ t2);
    }
  }
  int ans = 0;
  for (uint64_t v : dp) ans += __builtin_popcountll(v);
  return ans;
}
