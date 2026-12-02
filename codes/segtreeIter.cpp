// Bottom-up iterative segtree (point upd, sum).
// O(N) build, O(log N) upd/qry; O(N) space.
// 0-indexed [l, r); edit ID & merge to adapt.
struct Seg {
  static constexpr ll ID = 0;

  static ll merge(ll a, ll b) {return a + b;}
  int n = 0;
  vll tree;

  Seg() {}

  Seg(const vll & a):n(sz(a)), tree(2 * n, ID) {
    for (int i = 0; i<n; ++i)tree[n + i] = a[i];
    for (int i = n - 1; i>0; --i)
      tree[i] = merge(tree[2 * i], tree[2 * i + 1]);}

  void upd(int i, ll v) {
    for (tree[i += n] = v; i /= 2;)
      tree[i] = merge(tree[2 * i], tree[2 * i + 1]);}

  ll qry(int l, int r)const {
    ll resL = ID, resR = ID;
    for (l += n, r += n; l<r; l /= 2, r /= 2) {
      if (l % 2)resL = merge(resL, tree[l++]);
      if (r % 2)resR = merge(tree[--r], resR);}
    return merge(resL, resR);}};
