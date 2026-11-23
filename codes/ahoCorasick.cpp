template <int ALPHA = 26, char BASE = 'a'>
struct AhoCorasick {
  struct Node {
    int next[ALPHA];
    int link = 0, exit_link = 0, cnt = 0;
    vi out;
    Node() { fill(next, next + ALPHA, -1); }
  };

  vector<Node> tr;
  vi bfs_ord;
  int num_pats = 0;

  AhoCorasick() : tr(1) {}

  int add(const string& s, int id = -1) {
    if (id == -1) id = num_pats++;
    else num_pats = max(num_pats, id + 1);
    int u = 0;
    for (char ch : s) {
      int c = ch - BASE;
      if (tr[u].next[c] == -1) {
        int nxt = static_cast<int>(tr.size());
        tr.emplace_back();
        tr[u].next[c] = nxt;
      }
      u = tr[u].next[c];
    }
    ++tr[u].cnt;
    tr[u].out.push_back(id);
    return u;
  }

  void build() {
    bfs_ord.clear();
    vi q;
    for (int c = 0; c < ALPHA; ++c) {
      if (tr[0].next[c] != -1) q.push_back(tr[0].next[c]);
      else tr[0].next[c] = 0;
    }
    for (size_t head = 0; head < q.size(); ++head) {
      int u = q[head];
      bfs_ord.push_back(u);
      int fl = tr[u].link;
      tr[u].exit_link = tr[fl].cnt > 0 ? fl : tr[fl].exit_link;
      for (int c = 0; c < ALPHA; ++c) {
        int& v = tr[u].next[c];
        if (v != -1) {
          tr[v].link = tr[fl].next[c];
          q.push_back(v);
        } else {
          v = tr[fl].next[c];
        }
      }
    }
  }

  int step(int u, char ch) const { return tr[u].next[ch - BASE]; }

  // Invokes on_match(text_end_idx, pattern_id) for every match in text.
  template <class F>
  void walk(const string& text, F&& on_match) const {
    int u = 0;
    for (int i = 0; i < static_cast<int>(text.size()); ++i) {
      u = step(u, text[i]);
      for (int v = tr[u].cnt > 0 ? u : tr[u].exit_link; v > 0;
           v = tr[v].exit_link) {
        for (int id : tr[v].out) on_match(i, id);
      }
    }
  }

  // O(|text| + |states|) total occurrences for each pattern id.
  v64 count_matches(const string& text) const {
    v64 vis(tr.size(), 0);
    int u = 0;
    for (char ch : text) {
      u = step(u, ch);
      ++vis[u];
    }
    for (int i = static_cast<int>(bfs_ord.size()) - 1; i >= 0; --i) {
      int x = bfs_ord[i];
      vis[tr[x].link] += vis[x];
    }
    v64 ans(num_pats, 0);
    for (size_t x = 1; x < tr.size(); ++x)
      for (int id : tr[x].out) ans[id] += vis[x];
    return ans;
  }
};
