inline vi prefix_function(const string& s) {
  int n = static_cast<int>(s.size());
  vi pi(n, 0);
  for (int i = 1; i < n; ++i) {
    int j = pi[i - 1];
    while (j > 0 && s[i] != s[j]) j = pi[j - 1];
    if (s[i] == s[j]) ++j;
    pi[i] = j;
  }
  return pi;
}

inline vi kmp_search(const string& text, const string& pat) {
  if (pat.empty()) return {};
  vi pi = prefix_function(pat), res;
  int j = 0, m = static_cast<int>(pat.size());
  for (int i = 0; i < static_cast<int>(text.size()); ++i) {
    while (j > 0 && text[i] != pat[j]) j = pi[j - 1];
    if (text[i] == pat[j]) ++j;
    if (j == m) {
      res.push_back(i - m + 1);
      j = pi[j - 1];
    }
  }
  return res;
}

inline vvi kmp_automaton(const string& s, int alpha = 26, char base = 'a') {
  int n = static_cast<int>(s.size());
  vi pi = prefix_function(s);
  vvi aut(n + 1, vi(alpha, 0));
  for (int i = 0; i <= n; ++i) {
    for (int c = 0; c < alpha; ++c) {
      if (i > 0 && (i == n || base + c != s[i])) aut[i][c] = aut[pi[i - 1]][c];
      else aut[i][c] = i + (i < n && base + c == s[i]);
    }
  }
  return aut;
}

// z[0] = 0, z[i] = LCP(s, s[i..]).
inline vi z_function(const string& s) {
  int n = static_cast<int>(s.size());
  vi z(n, 0);
  for (int i = 1, l = 0, r = 0; i < n; ++i) {
    if (i <= r) z[i] = min(r - i + 1, z[i - l]);
    while (i + z[i] < n && s[z[i]] == s[i + z[i]]) ++z[i];
    if (i + z[i] - 1 > r) l = i, r = i + z[i] - 1;
  }
  return z;
}
