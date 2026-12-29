/* Description: Iterative Euler tour (0-indexed) flattening a
 * tree or forest so each subtree of u maps to the half-open
 * interval [tin[u], tout[u]) with order[tin[u]] == u.
 * Usage:
 *  EulerTour et(adj, root); // visits all comps (root first)
 *  // Subtree of u: [et.tin[u], et.tout[u]), size tout - tin
 *  // Build segtree/BIT with arr[et.tin[u]] = val[u].
 *  // et.isAnc(u, v): true iff u is an ancestor of v.
 * Time: O(N). Space: O(N). */
struct EulerTour {
  int n;
  vi tin, tout, order, depth, par;
  EulerTour(const V<vi> &g = {}, int root = 0)
      : n(sz(g)), tin(n, -1), tout(n), depth(n), par(n, -1) {
    order.reserve(n);
    auto dfs = [&](int r) {
      vi st = {r};
      while (!st.empty()) {
        int u = st.back();
        st.pop_back();
        if (u < 0) { tout[~u] = sz(order); continue; }
        if (tin[u] != -1) continue;
        tin[u] = sz(order);
        order.push_back(u);
        st.push_back(~u);
        for (int i = sz(g[u]); i--;) {
          int v = g[u][i];
          if (v != par[u] && tin[v] == -1) {
            par[v] = u, depth[v] = depth[u] + 1;
            st.push_back(v);
          }
        }
      }
    };
    if (0 <= root && root < n) dfs(root);
    rep(i, 0, n) if (tin[i] == -1) dfs(i);
  }
  bool isAnc(int u, int v) const {
    return tin[u] <= tin[v] && tout[v] <= tout[u];
  }
  int subSize(int u) const { return tout[u] - tin[u]; }
};
