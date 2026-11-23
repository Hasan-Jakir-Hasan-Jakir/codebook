template <bool MIN_QUERY = true>
struct LiChao {
  struct Line {
    i64 m = 0, b = 0;
    bool has = false;
    i64 eval(i64 x) const { return m * x + b; }
  };
  struct Node {
    Line ln;
    int l = 0, r = 0;
  };

  i64 lo, hi;
  vector<Node> tr;

  LiChao(i64 lo, i64 hi, int reserve_nodes = 0) : lo(lo), hi(hi) {
    if (reserve_nodes > 0) tr.reserve(reserve_nodes + 1);
    tr.push_back(Node{});
  }

  static bool better(i64 a, i64 b) { return MIN_QUERY ? (a < b) : (a > b); }

  void add_line(i64 m, i64 b) {
    if (tr.size() == 1) tr.push_back(Node{});
    add_line(1, lo, hi, Line{m, b, true});
  }

  // Adds segment y = m*x + b on [ql, qr] inclusive.
  void add_segment(i64 m, i64 b, i64 ql, i64 qr) {
    ql = max(ql, lo), qr = min(qr, hi);
    if (ql > qr) return;
    if (tr.size() == 1) tr.push_back(Node{});
    add_seg(1, lo, hi, ql, qr, Line{m, b, true});
  }

  i64 query(i64 x) const {
    if (tr.size() <= 1) return MIN_QUERY ? INF : -INF;
    return query(1, lo, hi, x);
  }

 private:
  int new_node() {
    tr.push_back(Node{});
    return static_cast<int>(tr.size()) - 1;
  }

  void add_line(int u, i64 l, i64 r, Line nw) {
    if (!tr[u].ln.has) {
      tr[u].ln = nw;
      return;
    }
    i64 m = l + ((r - l) >> 1);
    bool lef = better(nw.eval(l), tr[u].ln.eval(l));
    bool mid = better(nw.eval(m), tr[u].ln.eval(m));
    if (mid) swap(tr[u].ln, nw);
    if (l == r) return;
    if (lef != mid) {
      if (!tr[u].l) {
        int c = new_node();
        tr[u].l = c;
      }
      add_line(tr[u].l, l, m, nw);
    } else {
      if (!tr[u].r) {
        int c = new_node();
        tr[u].r = c;
      }
      add_line(tr[u].r, m + 1, r, nw);
    }
  }

  void add_seg(int u, i64 l, i64 r, i64 ql, i64 qr, Line nw) {
    if (ql <= l && r <= qr) {
      add_line(u, l, r, nw);
      return;
    }
    i64 m = l + ((r - l) >> 1);
    if (ql <= m) {
      if (!tr[u].l) {
        int c = new_node();
        tr[u].l = c;
      }
      add_seg(tr[u].l, l, m, ql, qr, nw);
    }
    if (qr > m) {
      if (!tr[u].r) {
        int c = new_node();
        tr[u].r = c;
      }
      add_seg(tr[u].r, m + 1, r, ql, qr, nw);
    }
  }

  i64 query(int u, i64 l, i64 r, i64 x) const {
    i64 res = tr[u].ln.has ? tr[u].ln.eval(x) : (MIN_QUERY ? INF : -INF);
    if (l == r) return res;
    i64 m = l + ((r - l) >> 1);
    i64 sub = (x <= m)
                  ? (tr[u].l ? query(tr[u].l, l, m, x) : (MIN_QUERY ? INF : -INF))
                  : (tr[u].r ? query(tr[u].r, m + 1, r, x)
                             : (MIN_QUERY ? INF : -INF));
    return better(sub, res) ? sub : res;
  }
};
