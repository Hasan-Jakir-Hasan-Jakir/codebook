// Duval Lyndon factorization & min shift.
// Time: O(n), Space: O(n); 0-indexed.
// Non-increasing Lyndon words w1 >= w2 >= ...

vs duval(const string & s) {
  vs res;
  for (int i = 0, n = sz(s); i<n;) {
    int j = i + 1, k = i;
    for (; j<n && s[k] <= s[j]; ++j)k = s[k]<s[j]?i:k + 1;
    for (; i <= k; i += j - k)
      res.push_back(s.substr(i, j - k));}
  return res;}
// 0-idx start of lexicographically min shift.

int minShift(string s) {
  int ans = 0, n = sz(s);
  s += s;
  for (int cand = 0; cand<n; ++cand)
    for (int k = 0; k<n; ++k) {
      if (ans + k == cand || s[ans + k]<s[cand + k]) {
        cand += max(0, k - 1);
        break;}
      if (s[ans + k]>s[cand + k]) {
        ans = cand;
        break;}}
  return ans;}
