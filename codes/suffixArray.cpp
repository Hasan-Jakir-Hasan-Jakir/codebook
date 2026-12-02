// Suffix array (doubling) + Kasai LCP.
// O(n log n) time; arbitrary bytes; 0-idx.
// rk[sa[i]]=i, lcp[i]=LCP(sa[i],sa[i+1]).
struct SuffixArray {
  int n = 0;
  vi sa, rk, lcp;

  SuffixArray(const string & s = "") {build(s);}

  void build(const string & s) {
    n = sz(s);
    if (!n) {
      sa = rk = lcp = {};
      return;}
    int m = n + 1, alp = max(257, m), numCls = 1;
    vi str(m), sa0(m), cls(m);
    vi cnt(alp), tmpSa(m), ncls(m);
    for (int i = 0; i<n; ++i)str[i] = (unsigned char)s[i] + 1;
    for (int i = 0; i<m; ++i)++cnt[str[i]];
    for (int i = 1; i<257; ++i)cnt[i] += cnt[i - 1];
    for (int i = m - 1; i >= 0; --i)sa0[--cnt[str[i]]] = i;
    cls[sa0[0]] = 0;
    for (int i = 1; i<m; ++i) {
      if (str[sa0[i]] != str[sa0[i - 1]])++numCls;
      cls[sa0[i]] = numCls - 1;}
    for (int len = 1; len<m && numCls<m; len <<= 1) {
      for (int i = 0; i<m; ++i)
        if ((tmpSa[i] = sa0[i] - len)<0)tmpSa[i] += m;
      fill_n(begin(cnt), numCls, 0);
      for (int i = 0; i<m; ++i)++cnt[cls[tmpSa[i]]];
      for (int i = 1; i<numCls; ++i)cnt[i] += cnt[i - 1];
      for (int i = m - 1; i >= 0; --i)
        sa0[--cnt[cls[tmpSa[i]]]] = tmpSa[i];
      ncls[sa0[0]] = 0;
      numCls = 1;
      for (int i = 1; i<m; ++i) {
        if (cls[sa0[i]] != cls[sa0[i - 1]] ||
          cls[(sa0[i] + len) % m] !=
          cls[(sa0[i - 1] + len) % m])
          ++numCls;
        ncls[sa0[i]] = numCls - 1;}
      swap(cls, ncls);}
    sa.assign(sa0.begin() + 1, sa0.end());
    rk.assign(n, 0);
    for (int i = 0; i<n; ++i)rk[sa[i]] = i;
    lcp.assign(n - 1, 0);
    for (int i = 0, cur = 0; i<n; ++i) {
      if (rk[i] == n - 1) {
        cur = 0;
        continue;}
      int nxt = sa[rk[i] + 1];
      while (i + cur<n && nxt + cur<n &&
        s[i + cur] == s[nxt + cur])
        ++cur;
      lcp[rk[i]] = cur;
      if (cur)--cur;}}};
