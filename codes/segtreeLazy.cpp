// Lazy segtree (range add, range sum).
// Build O(n), ops O(log n), space 2*n-1.
// 0-indexed [l, r); edit merge/apply to adapt.
struct Lazy {
  int n = 0;
  vll tree, lazy;

  Lazy(const vll & arr):n(sz(arr)), tree(max(0, 2 * n - 1), 0),
    lazy(max(0, 2 * n - 1), 0) {
    if (n)build(0, 0, n, arr);}

  void upd(int l, int r, ll v) {
    if (l<r)upd(0, 0, n, l, r, v);}

  ll qry(int l, int r) {return l<r?qry(0, 0, n, l, r):0;}
  private:

  static ll merge(ll a, ll b) {return a + b;}

  void apply(int u, int l, int r, ll val) {
    tree[u] += val * (r - l);
    lazy[u] += val;}

  void push(int u, int l, int r) {
    int m = (l + r)>>1, rc = u + ((r - l) & ~1);
    apply(u + 1, l, m, lazy[u]);
    apply(rc, m, r, lazy[u]);
    lazy[u] = 0;}

  void build(int u, int l, int r, const vll & arr) {
    if (r - l == 1) {
      tree[u] = arr[l];
      return;}
    int m = (l + r)>>1, rc = u + ((r - l) & ~1);
    build(u + 1, l, m, arr);
    build(rc, m, r, arr);
    tree[u] = merge(tree[u + 1], tree[rc]);}

  void upd(int u, int l, int r, int x, int y, ll v) {
    if (x >= r || y <= l)return;
    if (x <= l && r <= y) {
      apply(u, l, r, v);
      return;}
    if (lazy[u])push(u, l, r);
    int m = (l + r)>>1, rc = u + ((r - l) & ~1);
    upd(u + 1, l, m, x, y, v);
    upd(rc, m, r, x, y, v);
    tree[u] = merge(tree[u + 1], tree[rc]);}

  ll qry(int u, int l, int r, int x, int y) {
    if (x >= r || y <= l)return 0;
    if (x <= l && r <= y)return tree[u];
    if (lazy[u])push(u, l, r);
    int m = (l + r)>>1, rc = u + ((r - l) & ~1);
    return merge(qry(u + 1, l, m, x, y),
      qry(rc, m, r, x, y));}};
