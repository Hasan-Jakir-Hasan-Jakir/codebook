struct PST {
  struct Node {
    int l = 0, r = 0;
    i64 sum = 0;
  };
  int lo, hi;
  vector<Node> tr;

  PST(int lo = 0, int hi = 0, int reserve_nodes = 0) : lo(lo), hi(hi) {
    if (reserve_nodes > 0) tr.reserve(reserve_nodes + 1);
    tr.push_back(Node{});
  }

  int clone_node(int u) {
    tr.push_back(tr[u]);
    return static_cast<int>(tr.size()) - 1;
  }

  int build(const v64& a) { return build(lo, hi, a); }

  int add(int prev, int pos, i64 delta) {
    return add(prev, lo, hi, pos, delta);
  }

  i64 query(int root, int ql, int qr) const {
    if (ql >= qr) return 0;
    return query(root, lo, hi, ql, qr);
  }

  // 0-indexed k-th element in (root_r - root_l); returns hi if k is out of range.
  int kth(int root_l, int root_r, i64 k) const {
    if (k < 0 || k >= tr[root_r].sum - tr[root_l].sum) return hi;
    return kth(root_l, root_r, lo, hi, k);
  }

 private:
  int build(int l, int r, const v64& a) {
    int u = static_cast<int>(tr.size());
    tr.push_back(Node{});
    if (r - l == 1) {
      tr[u].sum = a[l - lo];
      return u;
    }
    int m = l + (r - l) / 2;
    int lc = build(l, m, a);
    int rc = build(m, r, a);
    tr[u].l = lc;
    tr[u].r = rc;
    tr[u].sum = tr[lc].sum + tr[rc].sum;
    return u;
  }

  int add(int prev, int l, int r, int pos, i64 delta) {
    int u = clone_node(prev);
    tr[u].sum += delta;
    if (r - l == 1) return u;
    int m = l + (r - l) / 2;
    if (pos < m) {
      int lc = add(tr[u].l, l, m, pos, delta);
      tr[u].l = lc;
    } else {
      int rc = add(tr[u].r, m, r, pos, delta);
      tr[u].r = rc;
    }
    return u;
  }

  i64 query(int u, int l, int r, int ql, int qr) const {
    if (!u || ql >= r || qr <= l) return 0;
    if (ql <= l && r <= qr) return tr[u].sum;
    int m = l + (r - l) / 2;
    return query(tr[u].l, l, m, ql, qr) + query(tr[u].r, m, r, ql, qr);
  }

  int kth(int ul, int ur, int l, int r, i64 k) const {
    if (r - l == 1) return l;
    i64 left_cnt = tr[tr[ur].l].sum - tr[tr[ul].l].sum;
    int m = l + (r - l) / 2;
    if (k < left_cnt) return kth(tr[ul].l, tr[ur].l, l, m, k);
    return kth(tr[ul].r, tr[ur].r, m, r, k - left_cnt);
  }
};
