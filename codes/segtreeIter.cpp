struct AddOp {
  template <class T>
  T operator()(const T& a, const T& b) const {
    return a + b;
  }
};

template <class T = i64, class Merge = AddOp>
struct SegTree {
  int n = 0;
  T id{};
  Merge merge{};
  vector<T> t;

  SegTree() = default;
  explicit SegTree(int n, T id = T{}, Merge merge = Merge{})
      : n(n), id(id), merge(merge), t(2 * n, id) {}
  explicit SegTree(const vector<T>& a, T id = T{}, Merge merge = Merge{})
      : n(static_cast<int>(a.size())), id(id), merge(merge), t(2 * n, id) {
    for (int i = 0; i < n; ++i) t[n + i] = a[i];
    for (int i = n - 1; i > 0; --i) t[i] = merge(t[i << 1], t[i << 1 | 1]);
  }

  void set(int p, const T& v) {
    for (t[p += n] = v; p > 1; p >>= 1) {
      int c = p >> 1;
      t[c] = merge(t[c << 1], t[c << 1 | 1]);
    }
  }

  T get(int p) const { return t[p + n]; }

  // Query [l, r).
  T query(int l, int r) const {
    T rl = id, rr = id;
    for (l += n, r += n; l < r; l >>= 1, r >>= 1) {
      if (l & 1) rl = merge(rl, t[l++]);
      if (r & 1) rr = merge(t[--r], rr);
    }
    return merge(rl, rr);
  }
};
