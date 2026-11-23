struct LazyTag {
  i64 add = 0;
  bool empty() const { return add == 0; }
  void compose(const LazyTag& o) { add += o.add; }
};

struct LazyInfo {
  i64 sum = 0, mn = INF, mx = -INF;
  int len = 0;

  void apply(const LazyTag& t) {
    if (len == 0) return;
    sum += t.add * len;
    mn += t.add;
    mx += t.add;
  }

  static LazyInfo merge(const LazyInfo& a, const LazyInfo& b) {
    if (a.len == 0) return b;
    if (b.len == 0) return a;
    return {a.sum + b.sum, min(a.mn, b.mn), max(a.mx, b.mx), a.len + b.len};
  }
};

template <class Info = LazyInfo, class Tag = LazyTag>
struct LazySegTree {
  int n = 0;
  vector<Info> tr;
  vector<Tag> lz;

  LazySegTree() = default;
  explicit LazySegTree(int n, const Info& init_leaf = Info{}) {
    build(vector<Info>(n, init_leaf));
  }
  explicit LazySegTree(const vector<Info>& a) { build(a); }

  void build(const vector<Info>& a) {
    n = static_cast<int>(a.size());
    tr.assign(4 * max(1, n), Info{});
    lz.assign(4 * max(1, n), Tag{});
    if (n > 0) build(1, 0, n, a);
  }

  void point_set(int p, const Info& v) {
    if (p >= 0 && p < n) point_set(1, 0, n, p, v);
  }

  void range_apply(int l, int r, const Tag& t) {
    l = max(0, l), r = min(n, r);
    if (l < r) range_apply(1, 0, n, l, r, t);
  }

  Info query(int l, int r) {
    l = max(0, l), r = min(n, r);
    if (l >= r) return Info{};
    return query(1, 0, n, l, r);
  }

  // First index i in [l, r) with pred(leaf[i]) == true, or -1.
  // pred(node_info) must return true whenever any leaf in node satisfies pred.
  template <class Pred>
  int find_first(int l, int r, Pred&& pred) {
    l = max(0, l), r = min(n, r);
    if (l >= r) return -1;
    return find_first(1, 0, n, l, r, pred);
  }

  // Last index i in [l, r) with pred(leaf[i]) == true, or -1.
  template <class Pred>
  int find_last(int l, int r, Pred&& pred) {
    l = max(0, l), r = min(n, r);
    if (l >= r) return -1;
    return find_last(1, 0, n, l, r, pred);
  }

 private:
  void apply_node(int u, const Tag& t) {
    tr[u].apply(t);
    lz[u].compose(t);
  }

  void push(int u) {
    if (lz[u].empty()) return;
    apply_node(u << 1, lz[u]);
    apply_node(u << 1 | 1, lz[u]);
    lz[u] = Tag{};
  }

  void pull(int u) { tr[u] = Info::merge(tr[u << 1], tr[u << 1 | 1]); }

  void build(int u, int l, int r, const vector<Info>& a) {
    if (r - l == 1) {
      tr[u] = a[l];
      return;
    }
    int m = (l + r) >> 1;
    build(u << 1, l, m, a);
    build(u << 1 | 1, m, r, a);
    pull(u);
  }

  void point_set(int u, int l, int r, int p, const Info& v) {
    if (r - l == 1) {
      tr[u] = v;
      lz[u] = Tag{};
      return;
    }
    push(u);
    int m = (l + r) >> 1;
    if (p < m) point_set(u << 1, l, m, p, v);
    else point_set(u << 1 | 1, m, r, p, v);
    pull(u);
  }

  void range_apply(int u, int l, int r, int ql, int qr, const Tag& t) {
    if (ql >= r || qr <= l) return;
    if (ql <= l && r <= qr) {
      apply_node(u, t);
      return;
    }
    push(u);
    int m = (l + r) >> 1;
    range_apply(u << 1, l, m, ql, qr, t);
    range_apply(u << 1 | 1, m, r, ql, qr, t);
    pull(u);
  }

  Info query(int u, int l, int r, int ql, int qr) {
    if (ql >= r || qr <= l) return Info{};
    if (ql <= l && r <= qr) return tr[u];
    push(u);
    int m = (l + r) >> 1;
    return Info::merge(query(u << 1, l, m, ql, qr),
                       query(u << 1 | 1, m, r, ql, qr));
  }

  template <class Pred>
  int find_first(int u, int l, int r, int ql, int qr, Pred& pred) {
    if (ql >= r || qr <= l || !pred(tr[u])) return -1;
    if (r - l == 1) return l;
    push(u);
    int m = (l + r) >> 1;
    int res = find_first(u << 1, l, m, ql, qr, pred);
    if (res != -1) return res;
    return find_first(u << 1 | 1, m, r, ql, qr, pred);
  }

  template <class Pred>
  int find_last(int u, int l, int r, int ql, int qr, Pred& pred) {
    if (ql >= r || qr <= l || !pred(tr[u])) return -1;
    if (r - l == 1) return l;
    push(u);
    int m = (l + r) >> 1;
    int res = find_last(u << 1 | 1, m, r, ql, qr, pred);
    if (res != -1) return res;
    return find_last(u << 1, l, m, ql, qr, pred);
  }
};
