// Returns {odd, even}: odd[i] = max radius >= 1 around i;
// even[i] = max radius >= 0 around gap between i - 1 and i.
inline pair<vi, vi> manacher(const string& s) {
  int n = static_cast<int>(s.size());
  vi odd(n, 0), even(n, 0);
  for (int i = 0, l = 0, r = -1; i < n; ++i) {
    int k = (i > r) ? 1 : min(odd[l + r - i], r - i + 1);
    while (i - k >= 0 && i + k < n && s[i - k] == s[i + k]) ++k;
    odd[i] = k--;
    if (i + k > r) l = i - k, r = i + k;
  }
  for (int i = 0, l = 0, r = -1; i < n; ++i) {
    int k = (i > r) ? 0 : min(even[l + r - i + 1], r - i + 1);
    while (i - k - 1 >= 0 && i + k < n && s[i - k - 1] == s[i + k]) ++k;
    even[i] = k--;
    if (i + k > r) l = i - k - 1, r = i + k;
  }
  return {odd, even};
}

// Checks whether s[l..r) is a palindrome.
inline bool is_pal(const vi& odd, const vi& even, int l, int r) {
  if (l >= r) return true;
  int len = r - l, c = (l + r) >> 1;
  return (len & 1) ? (odd[c] >= (len + 1) / 2) : (even[c] >= len / 2);
}
