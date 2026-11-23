struct TarjanSCC {
  int n = 0, timer = 0, comps = 0;
  vi tin, low, comp, st;
  vector<bool> in_st;

  TarjanSCC() = default;
  explicit TarjanSCC(const vvi& adj) { build(adj); }

  void build(const vvi& adj) {
    n = static_cast<int>(adj.size());
    timer = comps = 0;
    tin.assign(n, -1);
    low.assign(n, 0);
    comp.assign(n, -1);
    in_st.assign(n, false);
    st.clear();
    auto dfs = [&](auto& self, int u) -> void {
      tin[u] = low[u] = timer++;
      st.push_back(u);
      in_st[u] = true;
      for (int v : adj[u]) {
        if (tin[v] == -1) {
          self(self, v);
          low[u] = min(low[u], low[v]);
        } else if (in_st[v]) {
          low[u] = min(low[u], tin[v]);
        }
      }
      if (low[u] == tin[u]) {
        while (true) {
          int v = st.back();
          st.pop_back();
          in_st[v] = false;
          comp[v] = comps;
          if (v == u) break;
        }
        ++comps;
      }
    };
    for (int i = 0; i < n; ++i)
      if (tin[i] == -1) dfs(dfs, i);
    for (int& c : comp) c = comps - 1 - c;
  }

  vvi condensed_dag(const vvi& adj) const {
    vvi dag(comps);
    for (int u = 0; u < n; ++u)
      for (int v : adj[u])
        if (comp[u] != comp[v]) dag[comp[u]].push_back(comp[v]);
    for (auto& g : dag) {
      sort(all(g));
      g.erase(unique(all(g)), g.end());
    }
    return dag;
  }
};
