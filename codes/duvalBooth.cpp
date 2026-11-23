inline vs duval_lyndon(const string& s) {
  int n = static_cast<int>(s.size());
  vs fact;
  int i = 0;
  while (i < n) {
    int j = i + 1, k = i;
    while (j < n && s[k] <= s[j]) {
      if (s[k] < s[j]) k = i;
      else ++k;
      ++j;
    }
    while (i <= k) {
      fact.push_back(s.substr(i, j - k));
      i += j - k;
    }
  }
  return fact;
}

inline int min_cyclic_shift(const string& s) {
  int n = static_cast<int>(s.size());
  if (n == 0) return 0;
  string ss = s + s;
  vi f(2 * n, -1);
  int k = 0;
  for (int j = 1; j < 2 * n; ++j) {
    char sj = ss[j];
    int i = f[j - k - 1];
    while (i != -1 && sj != ss[k + i + 1]) {
      if (sj < ss[k + i + 1]) k = j - i - 1;
      i = f[i];
    }
    if (sj != ss[k + i + 1]) {
      if (sj < ss[k]) k = j;
      f[j - k] = -1;
    } else {
      f[j - k] = i + 1;
    }
  }
  return k;
}
