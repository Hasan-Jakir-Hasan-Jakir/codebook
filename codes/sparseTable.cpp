struct MinOp {
  template <class T>
  T operator()(const T& a, const T& b) const {
    return min(a, b);
  }
};

template <class T, class Op = MinOp>
struct SparseTable {
  int n = 0;
  vector<vector<T>> st;
  Op op{};

  SparseTable() = default;
  explicit SparseTable(const vector<T>& a, Op op = Op{}) : op(op) { init(a); }

  void init(const vector<T>& a) {
    n = static_cast<int>(a.size());
    if (n == 0) {
      st.clear();
      return;
    }
    int lg = 32 - __builtin_clz(n);
    st.assign(lg, a);
    for (int k = 1; k < lg; ++k) {
      int len = 1 << (k - 1);
      for (int i = 0; i + (1 << k) <= n; ++i)
        st[k][i] = op(st[k - 1][i], st[k - 1][i + len]);
    }
  }

  // Query [l, r), requires 0 <= l < r <= n.
  T query(int l, int r) const {
    int k = 31 - __builtin_clz(r - l);
    return op(st[k][l], st[k][r - (1 << k)]);
  }
};
