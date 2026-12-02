// KMP prefix fn, search, automaton & Z-fn.
// O(n) time/space, O(n*26) aut; lowercase a-z.
// pi[i]: max border; aut['a'+c] next state.

vi prefixFn(const string & s) {
  int n = sz(s);
  vi pi(n);
  for (int i = 1; i<n; ++i) {
    int j = pi[i - 1];
    while (j && s[i] != s[j])j = pi[j - 1];
    pi[i] = j + (s[i] == s[j]);}
  return pi;}
// 0-idx starts of pat in text ({} if empty).

vi kmp(const string & text, const string & pat) {
  if (pat.empty())return{};
  vi pi = prefixFn(pat), res;
  for (int i = 0, j = 0; i<sz(text); ++i) {
    while (j && text[i] != pat[j])j = pi[j - 1];
    if (text[i] == pat[j])++j;
    if (j == sz(pat))res.push_back(i - j + 1), j = pi[j - 1];}
  return res;}
// aut[i][c]: next state from i on 'a'+c.

vvi kmpAut(const string & s) {
  int n = sz(s);
  vi pi = prefixFn(s);
  vvi aut(n + 1, vi(26));
  for (int i = 0; i <= n; ++i)
    for (int c = 0; c<26; ++c)
      if (i && (i == n || 'a' + c != s[i]))
        aut[i][c] = aut[pi[i - 1]][c];
      else aut[i][c] = i + (i<n && 'a' + c == s[i]);
  return aut;}
// z[0]=0, z[i]=LCP(s, s[i..]).

vi zFn(const string & s) {
  int n = sz(s);
  vi z(n);
  for (int i = 1, l = 0, r = 0; i<n; ++i) {
    if (i <= r)z[i] = min(r - i + 1, z[i - l]);
    while (i + z[i]<n && s[z[i]] == s[i + z[i]])++z[i];
    if (i + z[i] - 1>r)l = i, r = i + z[i] - 1;}
  return z;}
