struct ImplicitTreap {
  struct Node {
    int l = 0, r = 0, sz = 0;
    uint64_t prio = 0;
    i64 val = 0, sum = 0, add = 0;
    bool rev = false;
  };

  vector<Node> tr;
  int root = 0;
  mt19937_64 rng_prio{
      static_cast<uint64_t>(chrono::steady_clock::now().time_since_epoch().count())};

  ImplicitTreap() { tr.push_back(Node{}); }

  explicit ImplicitTreap(const v64& a) : ImplicitTreap() { build(a); }

  void build(const v64& a) {
    tr.assign(1, Node{});
    root = 0;
    tr.reserve(a.size() + 1);
    for (i64 x : a) root = merge(root, new_node(x));
  }

  int size() const { return tr[root].sz; }

  void insert(int pos, i64 v) {
    int a, b;
    split(root, pos, a, b);
    int nw = new_node(v);
    root = merge(merge(a, nw), b);
  }

  void erase(int pos) {
    int a, b, c;
    split(root, pos, a, b);
    split(b, 1, b, c);
    root = merge(a, c);
  }

  void range_add(int l, int r, i64 v) {
    if (l >= r) return;
    int a, b, c;
    split(root, l, a, b);
    split(b, r - l, b, c);
    apply_add(b, v);
    root = merge(merge(a, b), c);
  }

  void range_reverse(int l, int r) {
    if (l >= r) return;
    int a, b, c;
    split(root, l, a, b);
    split(b, r - l, b, c);
    apply_rev(b);
    root = merge(merge(a, b), c);
  }

  i64 range_sum(int l, int r) {
    if (l >= r) return 0;
    int a, b, c;
    split(root, l, a, b);
    split(b, r - l, b, c);
    i64 res = tr[b].sum;
    root = merge(merge(a, b), c);
    return res;
  }

  i64 get(int pos) {
    int a, b, c;
    split(root, pos, a, b);
    split(b, 1, b, c);
    i64 res = tr[b].val;
    root = merge(merge(a, b), c);
    return res;
  }

 private:
  int new_node(i64 v) {
    tr.push_back(Node{0, 0, 1, rng_prio(), v, v, 0, false});
    return static_cast<int>(tr.size()) - 1;
  }

  void apply_rev(int u) {
    if (!u) return;
    swap(tr[u].l, tr[u].r);
    tr[u].rev ^= 1;
  }

  void apply_add(int u, i64 v) {
    if (!u) return;
    tr[u].val += v;
    tr[u].sum += v * tr[u].sz;
    tr[u].add += v;
  }

  void push(int u) {
    if (!u) return;
    if (tr[u].rev) {
      apply_rev(tr[u].l);
      apply_rev(tr[u].r);
      tr[u].rev = false;
    }
    if (tr[u].add != 0) {
      apply_add(tr[u].l, tr[u].add);
      apply_add(tr[u].r, tr[u].add);
      tr[u].add = 0;
    }
  }

  void pull(int u) {
    if (!u) return;
    tr[u].sz = 1 + tr[tr[u].l].sz + tr[tr[u].r].sz;
    tr[u].sum = tr[u].val + tr[tr[u].l].sum + tr[tr[u].r].sum;
  }

  void split(int u, int k, int& a, int& b) {
    if (!u) {
      a = b = 0;
      return;
    }
    push(u);
    int lsz = tr[tr[u].l].sz;
    if (k <= lsz) {
      split(tr[u].l, k, a, tr[u].l);
      b = u;
    } else {
      split(tr[u].r, k - lsz - 1, tr[u].r, b);
      a = u;
    }
    pull(u);
  }

  int merge(int a, int b) {
    if (!a || !b) return a ? a : b;
    if (tr[a].prio > tr[b].prio) {
      push(a);
      tr[a].r = merge(tr[a].r, b);
      pull(a);
      return a;
    }
    push(b);
    tr[b].l = merge(a, tr[b].l);
    pull(b);
    return b;
  }
};
