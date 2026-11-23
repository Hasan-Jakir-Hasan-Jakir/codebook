struct SuffixArray {
  int n = 0;
  vi sa, rk, lcp;  // lcp[i] = LCP(s[sa[i]..], s[sa[i+1]..]) for 0 <= i < n-1

  SuffixArray() = default;
  explicit SuffixArray(const string& s) { build(s); }

  void build(const string& s) {
    n = static_cast<int>(s.size());
    if (n == 0) {
      sa.clear();
      rk.clear();
      lcp.clear();
      return;
    }
    int m = n + 1, alpha = max(257, m);
    vi str(m);
    for (int i = 0; i < n; ++i) str[i] = static_cast<unsigned char>(s[i]) + 1;
    str[n] = 0;

    vi p(m), c(m), cnt(alpha, 0), pn(m), cn(m);
    for (int i = 0; i < m; ++i) ++cnt[str[i]];
    for (int i = 1; i < 257; ++i) cnt[i] += cnt[i - 1];
    for (int i = m - 1; i >= 0; --i) p[--cnt[str[i]]] = i;
    c[p[0]] = 0;
    int classes = 1;
    for (int i = 1; i < m; ++i) {
      if (str[p[i]] != str[p[i - 1]]) ++classes;
      c[p[i]] = classes - 1;
    }

    for (int h = 0; (1 << h) < m && classes < m; ++h) {
      int shift = 1 << h;
      for (int i = 0; i < m; ++i) {
        pn[i] = p[i] - shift;
        if (pn[i] < 0) pn[i] += m;
      }
      fill(cnt.begin(), cnt.begin() + classes, 0);
      for (int i = 0; i < m; ++i) ++cnt[c[pn[i]]];
      for (int i = 1; i < classes; ++i) cnt[i] += cnt[i - 1];
      for (int i = m - 1; i >= 0; --i) p[--cnt[c[pn[i]]]] = pn[i];
      cn[p[0]] = 0;
      classes = 1;
      for (int i = 1; i < m; ++i) {
        ai2 cur{c[p[i]], c[(p[i] + shift) % m]};
        ai2 prv{c[p[i - 1]], c[(p[i - 1] + shift) % m]};
        if (cur != prv) ++classes;
        cn[p[i]] = classes - 1;
      }
      swap(c, cn);
    }

    sa.assign(p.begin() + 1, p.end());
    rk.assign(n, 0);
    for (int i = 0; i < n; ++i) rk[sa[i]] = i;

    lcp.assign(max(0, n - 1), 0);
    for (int i = 0, k = 0; i < n; ++i) {
      if (rk[i] == n - 1) {
        k = 0;
        continue;
      }
      int j = sa[rk[i] + 1];
      while (i + k < n && j + k < n && s[i + k] == s[j + k]) ++k;
      lcp[rk[i]] = k;
      if (k > 0) --k;
    }
  }
};
