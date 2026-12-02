// Dynamic min Li Chao tree on [lo,hi].
// Line/qry O(log d), seg O(log^2 d).
// Empty returns INF; d=hi-lo+1.
struct LiChao {
  struct Line {
    ll m = 0, b = 0;
    bool used = 0;

    ll eval(ll x)const {return m * x + b;}};
  struct Node {Line line; int left = 0, right = 0;};
  ll lo, hi;
  vector<Node>tree = {{}, {}};

  LiChao(ll lo, ll hi):lo(lo), hi(hi) {}
  // Max: flip < to > and INF to -INF.

  static bool better(ll a, ll b) {return a<b;}

  void addLine(ll m, ll b) {addLine(1, lo, hi, {m, b, 1});}

  void addSeg(ll m, ll b, ll ql, ll qr) {
    ql = max(ql, lo), qr = min(qr, hi);
    if (ql <= qr)addSeg(1, lo, hi, ql, qr, {m, b, 1});}

  ll qry(ll x)const {return qry(1, lo, hi, x);}
  private:

  int child(int u, bool right) {
    if (int v = right?tree[u].right:tree[u].left)return v;
    tree.push_back({});
    return(right?tree[u].right:tree[u].left) = sz(tree) - 1;}

  void addLine(int u, ll l, ll r, Line cand) {
    if (!tree[u].line.used) {
      tree[u].line = cand;
      return;}
    ll mid = l + (r - l) / 2;
    bool winL = better(cand.eval(l), tree[u].line.eval(l));
    bool winM = better(cand.eval(mid), tree[u].line.eval(mid));
    // Keep mid winner; push loser where wins
    if (winM)swap(tree[u].line, cand);
    if (l == r)return;
    if (winL != winM)addLine(child(u, 0), l, mid, cand);
    else addLine(child(u, 1), mid + 1, r, cand);}

  void addSeg(int u, ll l, ll r, ll ql, ll qr, Line cand) {
    if (ql <= l && r <= qr) {
      addLine(u, l, r, cand);
      return;}
    ll mid = l + (r - l) / 2;
    if (ql <= mid)addSeg(child(u, 0), l, mid, ql, qr, cand);
    if (qr>mid)addSeg(child(u, 1), mid + 1, r, ql, qr, cand);}

  ll qry(int u, ll l, ll r, ll x)const {
    ll best = tree[u].line.used?tree[u].line.eval(x):INF;
    if (l == r)return best;
    ll mid = l + (r - l) / 2;
    int v = x <= mid?tree[u].left:tree[u].right;
    if (!v)return best;
    ll sub = x <= mid?qry(v, l, mid, x):qry(v, mid + 1, r, x);
    return better(sub, best)?sub:best;}};
