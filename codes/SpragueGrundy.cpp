/* Description: Impartial game helpers (Sprague-Grundy theorem).
 *   mex(a): smallest non-negative integer absent from a.
 *   grundy_dp(n, trans): Grundy values g[0..n-1] for i=0..n-1;
 *     trans(i, g, add) calls add(val) for each reachable state's
 *     Grundy value (e.g. g[i-s], or g[a]^g[b] when splitting).
 *   grundy_dag(g): iterative Grundy values on 0-indexed DAG g
 *     (no recursion; sinks get 0).
 *   nim_sum(a) / nim_win(a): XOR-sum / normal-play 1st-player win
 *     (winning move: pick i with (a[i]^s) < a[i], set to a[i]^s).
 *   misere_nim_win(a): 1st-player win in Misere Nim (last loses)
 *     for Nim heaps a[i] >= 0 (NOT general Grundy values!).
 *   Requires template.cpp.
 * Usage:
 *   auto g = grundy_dp(n, [&](int i, const vi& dp, auto add) {
 *     for (int s : moves) if (i >= s) add(dp[i - s]); });
 * Time: mex O(|a|); grundy_dp/dag O(V + E); nim* O(n).
 * Space: mex O(|a|); grundy_dp O(V + max deg); grundy_dag O(V);
 *   nim* O(1). */
int mex(const vi& a) {
  int n = sz(a), x = 0;
  V<char> seen(n + 1);
  for (int v : a) if (0 <= v && v < n) seen[v] = 1;
  while (seen[x]) ++x;
  return x;
}
template<class F> vi grundy_dp(int n, F&& trans) {
  vi g(n), cur, seen(1, -1);
  auto add = [&](int v) { cur.push_back(v); };
  rep(i, 0, n) {
    cur.clear();
    trans(i, as_const(g), add);
    int k = sz(cur), x = 0;
    if (sz(seen) <= k) seen.resize(max(k + 1, sz(seen) * 2), -1);
    for (int v : cur) if (0 <= v && v < k) seen[v] = i;
    while (seen[x] == i) ++x;
    g[i] = x;
  }
  return g;
}
vi grundy_dag(const V<vi>& g) {
  int n = sz(g), md = 0;
  vi in(n), ord, sg(n, -1);
  ord.reserve(n);
  rep(u, 0, n) {
    md = max(md, sz(g[u]));
    for (int v : g[u]) ++in[v];
  }
  rep(u, 0, n) if (!in[u]) ord.push_back(u);
  rep(i, 0, sz(ord))
    for (int v : g[ord[i]]) if (!--in[v]) ord.push_back(v);
  vi seen(md + 1, -1);
  for (int i = sz(ord) - 1; i >= 0; --i) {
    int u = ord[i], k = sz(g[u]), x = 0;
    for (int v : g[u]) if (0 <= sg[v] && sg[v] < k) seen[sg[v]] = u;
    while (seen[x] == u) ++x;
    sg[u] = x;
  }
  return sg;
}
template<class T> T nim_sum(const V<T>& a) {
  T x = 0;
  for (T v : a) x ^= v;
  return x;
}
template<class T> bool nim_win(const V<T>& a) {
  return nim_sum(a) != 0;
}
template<class T> bool misere_nim_win(const V<T>& a) {
  T x = 0;
  bool big = false;
  for (T v : a) { x ^= v; big |= (v > 1); }
  return big ? x != 0 : x == 0;
}
