struct FunctionalGraph {
  int n = 0, lg = 0;
  vi nxt, cyc_id, cyc_pos, dist_to_cyc, root_on_cyc;
  vvi cycles, up;
  vv64 sum;
  bool has_w = false;

  FunctionalGraph() = default;
  explicit FunctionalGraph(const vi& nxt, const v64& w = {},
                           i64 max_k = 1LL << 30) {
    build(nxt, w, max_k);
  }

  void build(const vi& nxt_in, const v64& w = {}, i64 max_k = 1LL << 30) {
    nxt = nxt_in;
    n = static_cast<int>(nxt.size());
    has_w = !w.empty();

    vi indeg(n, 0);
    for (int u = 0; u < n; ++u) ++indeg[nxt[u]];
    vi q;
    for (int u = 0; u < n; ++u)
      if (indeg[u] == 0) q.push_back(u);
    for (size_t head = 0; head < q.size(); ++head) {
      int u = q[head];
      if (--indeg[nxt[u]] == 0) q.push_back(nxt[u]);
    }

    cyc_id.assign(n, -1);
    cyc_pos.assign(n, -1);
    dist_to_cyc.assign(n, 0);
    root_on_cyc.assign(n, -1);
    cycles.clear();
    for (int u = 0; u < n; ++u) {
      if (indeg[u] > 0 && cyc_id[u] == -1) {
        int id = static_cast<int>(cycles.size());
        vi cyc;
        for (int v = u; cyc_id[v] == -1; v = nxt[v]) {
          cyc_id[v] = id;
          cyc_pos[v] = static_cast<int>(cyc.size());
          root_on_cyc[v] = v;
          cyc.push_back(v);
        }
        cycles.push_back(move(cyc));
      }
    }
    for (int i = static_cast<int>(q.size()) - 1; i >= 0; --i) {
      int u = q[i];
      dist_to_cyc[u] = dist_to_cyc[nxt[u]] + 1;
      root_on_cyc[u] = root_on_cyc[nxt[u]];
    }

    lg = 1;
    while ((1LL << lg) <= max(1LL, max_k)) ++lg;
    up.assign(lg, nxt);
    if (has_w) {
      sum.assign(lg, w);
      for (int k = 1; k < lg; ++k) {
        for (int u = 0; u < n; ++u) {
          int mid = up[k - 1][u];
          up[k][u] = up[k - 1][mid];
          sum[k][u] = sum[k - 1][u] + sum[k - 1][mid];
        }
      }
    } else {
      sum.clear();
      for (int k = 1; k < lg; ++k)
        for (int u = 0; u < n; ++u) up[k][u] = up[k - 1][up[k - 1][u]];
    }
  }

  int jump(int u, i64 k) const {
    for (int b = 0; k > 0 && b < lg; ++b, k >>= 1)
      if (k & 1) u = up[b][u];
    return u;
  }

  i64 jump_sum(int u, i64 k) const {
    if (!has_w) return 0;
    i64 res = 0;
    for (int b = 0; k > 0 && b < lg; ++b, k >>= 1) {
      if (k & 1) {
        res += sum[b][u];
        u = up[b][u];
      }
    }
    return res;
  }
};
