/* Description: Iterative rerooting DP (prefix/suffix, no inverse)
 * & randomized 64-bit rooted/unrooted tree isomorphism hashing (1-2
 * centroids). Works on trees/forests (0-indexed).
 * Usage: reroot(g, id, mrg, add_e, add_v) -> V<T> for every root;
 *  g is V<vi> (e=v) or V<V<pair<int,W>>> (e={v,w}).
 *  TreeIso::{centroids,rooted_hash,unrooted_hash}(g, r).
 * Time: O(N). Space: O(N). */
template<class T, class G, class M, class AE, class AV>
V<T> reroot(const G& g, T id, M mrg, AE add_e, AV add_v) {
  int n = sz(g), q = 0;
  if (!n) return {};
  auto to = [](const auto& e) -> int {
    if constexpr (is_integral_v<decay_t<decltype(e)>>) return e;
    else return e.first;
  };
  vi p(n, -2), pe(n, -1), ord; ord.reserve(n);
  rep(s, 0, n) if (p[s] == -2) {
    p[s] = -1; ord.push_back(s);
    for (; q < sz(ord); ++q) rep(i, 0, sz(g[ord[q]])) {
      int u = ord[q], v = to(g[u][i]);
      if (v == p[u]) pe[u] = i;
      else if (p[v] == -2) p[v] = u, ord.push_back(v);
    }
  }
  V<T> dn(n, id), up(n, id), ans(n, id), val, pre;
  for (int j = n - 1; j >= 0; --j) {
    int u = ord[j]; T acc = id;
    rep(i, 0, sz(g[u])) if (i != pe[u])
      acc = mrg(acc, add_e(dn[to(g[u][i])], u, g[u][i]));
    dn[u] = add_v(acc, u);
  }
  for (int u : ord) {
    int k = sz(g[u]); val.assign(k, id); pre.assign(k + 1, id);
    rep(i, 0, k) {
      val[i] = i == pe[u] ? up[u] : add_e(dn[to(g[u][i])], u, g[u][i]);
      pre[i + 1] = mrg(pre[i], val[i]);
    }
    ans[u] = add_v(pre[k], u);
    T suf = id;
    for (int i = k - 1; i >= 0; suf = mrg(val[i--], suf))
      if (i != pe[u]) { int v = to(g[u][i]);
        up[v] = add_e(add_v(mrg(pre[i], suf), u), v, g[v][pe[v]]); }
  }
  return ans;
}
struct TreeIso {
  static uint64_t splitmix(uint64_t x) {
    x += 0x9e3779b97f4a7c15ULL;
    x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
    x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
    return x ^ (x >> 31);
  }
  static uint64_t key(int k) {
    static const uint64_t r = (uint64_t)chrono::steady_clock::now()
      .time_since_epoch().count() ^ (uintptr_t)&r;
    return splitmix(r + k);
  }
  static pair<vi, vi> bfs(const V<vi>& g, int r) {
    vi p(sz(g), -2), ord = {r}; p[r] = -1;
    rep(q, 0, sz(ord)) for (int v : g[ord[q]])
      if (p[v] == -2) p[v] = ord[q], ord.push_back(v);
    return {ord, p};
  }
  static vi centroids(const V<vi>& g, int r = 0) {
    if (g.empty()) return {};
    auto [ord, p] = bfs(g, r);
    int m = sz(ord); vi sub(sz(g)), cs;
    for (int i = m - 1; i >= 0; --i) {
      int u = ord[i], mx = 0; sub[u] = 1;
      for (int v : g[u]) if (v != p[u])
        sub[u] += sub[v], mx = max(mx, sub[v]);
      if (max(mx, m - sub[u]) <= m / 2) cs.push_back(u);
    }
    return cs;
  }
  static uint64_t rooted_hash(const V<vi>& g, int r = 0) {
    if (g.empty()) return 0;
    auto [ord, p] = bfs(g, r);
    static const uint64_t s0 = key(0), s1 = key(1);
    V<uint64_t> h(sz(g), s0);
    for (int i = sz(ord) - 1; i >= 0; --i)
      for (int v : g[ord[i]]) if (v != p[ord[i]])
        h[ord[i]] += splitmix(h[v] ^ s1);
    return h[r];
  }
  static uint64_t unrooted_hash(const V<vi>& g, int r = 0) {
    if (g.empty()) return 0;
    static const uint64_t s2 = key(2), s3 = key(3);
    auto cs = centroids(g, r); uint64_t h = s2 ^ sz(cs);
    for (int c : cs) h += splitmix(rooted_hash(g, c) ^ s3);
    return splitmix(h);
  }
};
