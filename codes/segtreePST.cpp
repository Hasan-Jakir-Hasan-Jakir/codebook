// Persistent segtree on [0, n), root 0 = empty.
// Range sum and static range k-th smallest.
struct PST {
  struct Node {int chL = 0, chR = 0; ll sum = 0;};
  int n;
  vector<Node>tree;

  PST(int n = 0):n(n), tree(1) {}

  int clone(int u) {
    tree.push_back(tree[u]);
    return sz(tree) - 1;}

  int add(int prevRt, int pos, ll delta) {
    return add(prevRt, 0, n, pos, delta);}

  ll qry(int rt, int ql, int qr)const {
    return ql<qr?qry(rt, 0, n, ql, qr):0;}

  int kth(int rtL, int rtR, ll k)const {
    if (k<0 || k >= tree[rtR].sum - tree[rtL].sum)return n;
    return kth(rtL, rtR, 0, n, k);}

  int add(int prevRt, int l, int r, int pos, ll delta) {
    int u = clone(prevRt);
    tree[u].sum += delta;
    if (r - l == 1)return u;
    int mid = l + (r - l) / 2;
    if (pos<mid) {
      int chL = add(tree[u].chL, l, mid, pos, delta);
      tree[u].chL = chL;
    }else {
      int chR = add(tree[u].chR, mid, r, pos, delta);
      tree[u].chR = chR;}
    return u;}

  ll qry(int u, int l, int r, int ql, int qr)const {
    if (!u || ql >= r || qr <= l)return 0;
    if (ql <= l && r <= qr)return tree[u].sum;
    int mid = l + (r - l) / 2;
    return qry(tree[u].chL, l, mid, ql, qr) + qry(tree[u].chR,
      mid, r, ql, qr);}

  int kth(int uL, int uR, int l, int r, ll k)const {
    if (r - l == 1)return l;
    ll cnt = tree[tree[uR].chL].sum - tree[tree[uL].chL].sum;
    int mid = l + (r - l) / 2;
    if (k<cnt)
      return kth(tree[uL].chL, tree[uR].chL, l, mid, k);
    return kth(tree[uL].chR, tree[uR].chR, mid, r, k - cnt);}};
