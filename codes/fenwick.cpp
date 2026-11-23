struct BIT {
  int n = 0;
  v64 t;

  explicit BIT(int n = 0) : n(n), t(n + 1, 0) {}

  explicit BIT(const v64& a) : n(static_cast<int>(a.size())), t(n + 1, 0) {
    for (int i = 1; i <= n; ++i) {
      t[i] += a[i - 1];
      int p = i + (i & -i);
      if (p <= n) t[p] += t[i];
    }
  }

  void add(int i, i64 v) {
    for (++i; i <= n; i += i & -i) t[i] += v;
  }

  // Sum on [0, r).
  i64 sum(int r) const {
    i64 s = 0;
    for (; r > 0; r -= r & -r) s += t[r];
    return s;
  }

  // Sum on [l, r).
  i64 sum(int l, int r) const { return sum(r) - sum(l); }

  // Smallest index i in [0, n) with sum(i + 1) >= k, or n if none (requires non-negative values).
  int lower_bound(i64 k) const {
    if (k <= 0) return 0;
    int pos = 0, pw = 1;
    while ((pw << 1) <= n) pw <<= 1;
    for (; pw > 0; pw >>= 1) {
      if (pos + pw <= n && t[pos + pw] < k) {
        pos += pw;
        k -= t[pos];
      }
    }
    return pos;
  }
};

struct RangeBIT {
  int n = 0;
  BIT b1, b2;

  explicit RangeBIT(int n = 0) : n(n), b1(n + 1), b2(n + 1) {}

  // Add v to [l, r).
  void add(int l, int r, i64 v) {
    l = max(0, l), r = min(n, r);
    if (l >= r) return;
    b1.add(l, v);
    b1.add(r, -v);
    b2.add(l, v * l);
    b2.add(r, -v * r);
  }

  // Sum on [0, r).
  i64 sum(int r) const { return b1.sum(r) * r - b2.sum(r); }

  // Sum on [l, r).
  i64 sum(int l, int r) const {
    l = max(0, l), r = min(n, r);
    return l < r ? sum(r) - sum(l) : 0;
  }
};
