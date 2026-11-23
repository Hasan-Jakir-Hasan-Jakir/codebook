// Works with Dinic (or any MaxFlow exposing g[u], add_edge, max_flow, min_cut_side).
template <class MaxFlow>
struct LRFlow {
  int n, S, T;
  MaxFlow mf;
  v64 bal;
  bool bad = false;

  explicit LRFlow(int n) : n(n), S(n), T(n + 1), mf(n + 2), bal(n, 0) {}

  void add_edge(int u, int v, i64 lo, i64 hi) {
    if (lo > hi) {
      bad = true;
      return;
    }
    bal[u] -= lo;
    bal[v] += lo;
    if (hi > lo) mf.add_edge(u, v, hi - lo);
  }

  bool feasible_circulation() {
    if (bad) return false;
    i64 sum_pos = 0;
    for (int i = 0; i < n; ++i) {
      if (bal[i] > 0) {
        sum_pos += bal[i];
        mf.add_edge(S, i, bal[i]);
      } else if (bal[i] < 0) {
        mf.add_edge(i, T, -bal[i]);
      }
    }
    return mf.max_flow(S, T) == sum_pos;
  }

  // Returns -1 if infeasible.
  i64 max_flow(int s, int t) {
    int ts_idx = mf.add_edge(t, s, INF);
    if (!feasible_circulation()) return -1;
    int rev_idx = mf.g[t][ts_idx].rev;
    i64 base_flow = mf.g[s][rev_idx].cap;
    mf.g[t][ts_idx].cap = 0;
    mf.g[s][rev_idx].cap = 0;
    return base_flow + mf.max_flow(s, t);
  }

  // Returns -1 if infeasible.
  i64 min_flow(int s, int t) {
    int ts_idx = mf.add_edge(t, s, INF);
    if (!feasible_circulation()) return -1;
    int rev_idx = mf.g[t][ts_idx].rev;
    i64 base_flow = mf.g[s][rev_idx].cap;
    mf.g[t][ts_idx].cap = 0;
    mf.g[s][rev_idx].cap = 0;
    return base_flow - mf.max_flow(t, s);
  }
};

// deps: {u, v} means picking u requires picking v. Returns {max_weight, chosen}.
template <class MaxFlow>
inline pair<i64, vi> max_weight_closure(const v64& w, const vai2& deps) {
  int n = static_cast<int>(w.size());
  int S = n, T = n + 1;
  MaxFlow mf(n + 2);
  i64 pos_sum = 0;
  for (int i = 0; i < n; ++i) {
    if (w[i] > 0) {
      pos_sum += w[i];
      mf.add_edge(S, i, w[i]);
    } else if (w[i] < 0) {
      mf.add_edge(i, T, -w[i]);
    }
  }
  for (auto [u, v] : deps) mf.add_edge(u, v, INF);
  i64 ans = pos_sum - mf.max_flow(S, T);
  auto vis = mf.min_cut_side(S);
  vi chosen;
  for (int i = 0; i < n; ++i)
    if (vis[i]) chosen.push_back(i);
  return {ans, chosen};
}
