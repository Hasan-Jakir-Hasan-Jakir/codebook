struct GraphBCC {
  int n = 0, two_ecc_cnt = 0;
  vi is_bridge, is_art, ecc_id;
  vai2 bridges;
  vvi bcc_verts, block_cut_tree;

  GraphBCC() = default;
  GraphBCC(int n, const vai2& edges) { build(n, edges); }

  void build(int n_verts, const vai2& edges) {
    n = n_verts;
    int m = static_cast<int>(edges.size());
    vector<vai2> adj(n);
    for (int i = 0; i < m; ++i) {
      auto [u, v] = edges[i];
      if (u == v) continue;
      adj[u].push_back({v, i});
      adj[v].push_back({u, i});
    }
    is_bridge.assign(m, 0);
    is_art.assign(n, 0);
    bridges.clear();
    bcc_verts.clear();

    vi tin(n, -1), low(n, 0), vst;
    int timer = 0;
    auto dfs = [&](auto& self, int u, int peid) -> void {
      tin[u] = low[u] = timer++;
      vst.push_back(u);
      int ch = 0;
      for (auto [v, eid] : adj[u]) {
        if (eid == peid) continue;
        if (tin[v] != -1) {
          low[u] = min(low[u], tin[v]);
        } else {
          ++ch;
          self(self, v, eid);
          low[u] = min(low[u], low[v]);
          if (low[v] > tin[u]) {
            is_bridge[eid] = 1;
            bridges.push_back(edges[eid]);
          }
          if (low[v] >= tin[u]) {
            if (peid != -1) is_art[u] = 1;
            vi blk{u};
            while (true) {
              int w = vst.back();
              vst.pop_back();
              blk.push_back(w);
              if (w == v) break;
            }
            bcc_verts.push_back(move(blk));
          }
        }
      }
      if (peid == -1 && ch > 1) is_art[u] = 1;
      if (peid == -1 && ch == 0) {
        vst.pop_back();
        bcc_verts.push_back({u});
      }
    };
    for (int i = 0; i < n; ++i) {
      if (tin[i] == -1) {
        vst.clear();
        dfs(dfs, i, -1);
      }
    }

    ecc_id.assign(n, -1);
    two_ecc_cnt = 0;
    vi q;
    for (int i = 0; i < n; ++i) {
      if (ecc_id[i] != -1) continue;
      ecc_id[i] = two_ecc_cnt;
      q.assign(1, i);
      for (size_t head = 0; head < q.size(); ++head) {
        int u = q[head];
        for (auto [v, eid] : adj[u]) {
          if (!is_bridge[eid] && ecc_id[v] == -1) {
            ecc_id[v] = two_ecc_cnt;
            q.push_back(v);
          }
        }
      }
      ++two_ecc_cnt;
    }

    int nb = static_cast<int>(bcc_verts.size());
    block_cut_tree.assign(n + nb, {});
    for (int b = 0; b < nb; ++b) {
      for (int u : bcc_verts[b]) {
        block_cut_tree[u].push_back(n + b);
        block_cut_tree[n + b].push_back(u);
      }
    }
  }
};
