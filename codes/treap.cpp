// Implicit treap on 0-indexed sequence [l, r).
// Expected O(log n) ops, O(n log n) build.
// Node 0 = null; erased nodes are not freed.
struct Treap {
  struct Node {
    int l = 0, r = 0, sz = 0;
    ull prio = 0;
    ll val = 0, sum = 0, add = 0;
    bool rev = 0;};
  vector<Node>tree = {{}};
  int root = 0;
  mt19937_64 rng{ull(
    chrono::steady_clock::now().time_since_epoch().count())};

  Treap(const vll & vals = {}) {build(vals);}

  void build(const vll & vals) {
    tree.assign(1, {});
    root = 0;
    for (ll x:vals)root = merge(root, newNode(x));}

  int size()const {return tree[root].sz;}

  int newNode(ll x) {
    tree.push_back({0, 0, 1, rng(), x, x, 0, 0});
    return sz(tree) - 1;}

  void pushRev(int u) {
    if (!u)return;
    swap(tree[u].l, tree[u].r);
    tree[u].rev ^= 1;}

  void pushAdd(int u, ll x) {
    if (!u)return;
    tree[u].val += x;
    tree[u].sum += x * tree[u].sz;
    tree[u].add += x;}

  void push(int u) {
    auto & cur = tree[u];
    if (cur.rev) {
      pushRev(cur.l);
      pushRev(cur.r);
      cur.rev = 0;}
    if (cur.add) {
      pushAdd(cur.l, cur.add);
      pushAdd(cur.r, cur.add);
      cur.add = 0;}}

  void pull(int u) {
    auto & cur = tree[u];
    cur.sz = 1 + tree[cur.l].sz + tree[cur.r].sz;
    cur.sum = cur.val + tree[cur.l].sum + tree[cur.r].sum;}
  // Splits u into first k (a) and rest (b).

  void split(int u, int k, int & a, int & b) {
    if (!u) {
      a = b = 0;
      return;}
    push(u);
    int leftSz = tree[tree[u].l].sz;
    if (k <= leftSz) {
      split(tree[u].l, k, a, tree[u].l);
      b = u;
    }else {
      split(tree[u].r, k - leftSz - 1, tree[u].r, b);
      a = u;}
    pull(u);}
  // Concatenates a then b (max-heap on prio).

  int merge(int a, int b) {
    if (!a || !b)return a?a:b;
    if (tree[a].prio>tree[b].prio) {
      push(a);
      tree[a].r = merge(tree[a].r, b);
      pull(a);
      return a;}
    push(b);
    tree[b].l = merge(a, tree[b].l);
    pull(b);
    return b;}

  void insert(int pos, ll x) {
    int a, b;
    split(root, pos, a, b);
    root = merge(merge(a, newNode(x)), b);}

  void erase(int pos) {
    int a, mid, b;
    split(root, pos, a, mid);
    split(mid, 1, mid, b);
    root = merge(a, b);}

  void add(int l, int r, ll x) {
    if (l >= r)return;
    int a, mid, b;
    split(root, l, a, mid);
    split(mid, r - l, mid, b);
    pushAdd(mid, x);
    root = merge(merge(a, mid), b);}

  void rev(int l, int r) {
    if (l >= r)return;
    int a, mid, b;
    split(root, l, a, mid);
    split(mid, r - l, mid, b);
    pushRev(mid);
    root = merge(merge(a, mid), b);}

  ll sum(int l, int r) {
    if (l >= r)return 0;
    int a, mid, b;
    split(root, l, a, mid);
    split(mid, r - l, mid, b);
    ll res = tree[mid].sum;
    root = merge(merge(a, mid), b);
    return res;}

  ll get(int pos) {return sum(pos, pos + 1);}};
