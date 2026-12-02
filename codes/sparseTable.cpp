// Static range min query (Sparse Table).
// Build O(N log N) time/mem, query O(1).
// 0-indexed [l, r); requires 0 <= l < r <= n.
struct RMQ {
  vvll tab;
  vi lg;
  // Hook: associative idempotent merge.

  static ll merge(ll a, ll b) {return min(a, b);}

  RMQ() {}

  RMQ(const vll & a) {
    int n = sz(a);
    if (!n)return;
    lg.assign(n + 1, 0);
    for (int i = 2; i <= n; ++i)lg[i] = lg[i / 2] + 1;
    tab.assign(lg[n] + 1, a);
    for (int k = 1; k <= lg[n]; ++k)
      for (int i = 0, half = 1<<(k - 1);
        i + 2 * half <= n; ++i)
        tab[k][i] = merge(tab[k - 1][i],
          tab[k - 1][i + half]);}
  // Overlaps two 2^k blocks covering [l, r).

  ll qry(int l, int r)const {
    int k = lg[r - l];
    return merge(tab[k][l], tab[k][r - (1<<k)]);}};
