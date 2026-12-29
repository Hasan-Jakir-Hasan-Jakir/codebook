/* Description: Decomposes a 0-indexed functional graph
 * (out-degree 1) into directed cycles and rooted in-trees,
 * with binary-lifting k-th successor and distance queries.
 * Usage:
 *  FunctionalGraph fg(to); // 0 <= to[u] < n (self-loops ok)
 *  // fg.cyc[id]: cycle vertices in directed order.
 *  // fg.cid[u]: component/cycle id; fg.root[u]: cycle entry.
 *  // fg.depth[u]: steps to cycle (0 iff on cycle).
 *  // fg.pos[u]: index in cyc[cid[u]] if on cycle, else -1.
 *  // fg.tree[u]: in-tree children of u (no cycle nodes).
 *  // fg.kth(u, k): k-th successor of u (k >= 0, fits in ll).
 *  // fg.dist(u, v): min steps u -> v, or -1 if unreachable.
 * Time: O(N log N) build, O(log N) query.
 * Space: O(N log N). */
struct FunctionalGraph {
  int n, lg;
  vi cid, pos, depth, root;
  V<vi> cyc, tree, up;
  FunctionalGraph(const vi &to = {})
      : n(sz(to)), lg(bit_width(unsigned(n))), cid(n, -1),
        pos(n, -1), depth(n), root(n), tree(n),
        up(lg, vi(n)) {
    if (!n) return;
    up[0] = to;
    rep(b, 1, lg) rep(i, 0, n)
      up[b][i] = up[b - 1][up[b - 1][i]];
    vi indeg(n), q;
    q.reserve(n);
    for (int v : to) ++indeg[v];
    rep(i, 0, n) if (!indeg[i]) q.push_back(i);
    rep(i, 0, sz(q)) {
      int u = q[i];
      if (!--indeg[to[u]]) q.push_back(to[u]);
    }
    rep(i, 0, n) if (indeg[i] && cid[i] == -1) {
      int id = sz(cyc), u = i;
      cyc.emplace_back();
      while (cid[u] == -1) {
        cid[u] = id, pos[u] = sz(cyc[id]), root[u] = u;
        cyc[id].push_back(u);
        u = to[u];
      }
    }
    for (int i = sz(q); i--;) {
      int u = q[i], p = to[u];
      cid[u] = cid[p], root[u] = root[p];
      depth[u] = depth[p] + 1;
      tree[p].push_back(u);
    }
  }
  bool onCycle(int u) const { return depth[u] == 0; }
  int kth(int u, ll k) const {
    if (k < depth[u]) {
      for (int b = 0; k; k >>= 1, ++b)
        if (k & 1) u = up[b][u];
      return u;
    }
    const vi &c = cyc[cid[u]];
    return c[(pos[root[u]] + (k - depth[u]) % sz(c)) % sz(c)];
  }
  int dist(int u, int v) const {
    if (cid[u] != cid[v]) return -1;
    if (depth[v]) {
      int d = depth[u] - depth[v];
      return d >= 0 && kth(u, d) == v ? d : -1;
    }
    int len = sz(cyc[cid[u]]);
    return depth[u] + (pos[v] - pos[root[u]] + len) % len;
  }
};
