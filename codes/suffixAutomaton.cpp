template <int ALPHA = 26, char BASE = 'a'>
struct SAM {
  struct State {
    int len = 0, link = -1;
    int next[ALPHA];
    i64 occ = 0;
    State() { fill(next, next + ALPHA, -1); }
  };

  vector<State> st;
  int last = 0, max_len = 0;

  SAM() : st(1) {}
  explicit SAM(const string& s) : SAM() {
    st.reserve(2 * s.size() + 2);
    for (char ch : s) extend(ch);
  }

  void extend(char ch) {
    int c = ch - BASE;
    int cur = static_cast<int>(st.size());
    st.emplace_back();
    st[cur].len = st[last].len + 1;
    st[cur].occ = 1;
    max_len = max(max_len, st[cur].len);
    int p = last;
    while (p != -1 && st[p].next[c] == -1) {
      st[p].next[c] = cur;
      p = st[p].link;
    }
    if (p == -1) {
      st[cur].link = 0;
    } else {
      int q = st[p].next[c];
      if (st[p].len + 1 == st[q].len) {
        st[cur].link = q;
      } else {
        int clone = static_cast<int>(st.size());
        st.push_back(st[q]);
        st[clone].len = st[p].len + 1;
        st[clone].occ = 0;
        while (p != -1 && st[p].next[c] == q) {
          st[p].next[c] = clone;
          p = st[p].link;
        }
        st[q].link = st[cur].link = clone;
      }
    }
    last = cur;
  }

  i64 distinct_substrings() const {
    i64 ans = 0;
    for (size_t i = 1; i < st.size(); ++i)
      ans += st[i].len - st[st[i].link].len;
    return ans;
  }

  void calc_occurrences() {
    vi cnt(max_len + 1, 0);
    for (const auto& x : st) ++cnt[x.len];
    for (int i = 1; i <= max_len; ++i) cnt[i] += cnt[i - 1];
    vi ord(st.size());
    for (int i = static_cast<int>(st.size()) - 1; i >= 0; --i)
      ord[--cnt[st[i].len]] = i;
    for (int i = static_cast<int>(st.size()) - 1; i >= 1; --i) {
      int u = ord[i];
      if (st[u].link != -1) st[st[u].link].occ += st[u].occ;
    }
  }

  i64 count_occ(const string& pat) const {
    int u = 0;
    for (char ch : pat) {
      u = st[u].next[ch - BASE];
      if (u == -1) return 0;
    }
    return st[u].occ;
  }

  string lcs(const string& t) const {
    int v = 0, l = 0, best = 0, best_pos = 0;
    for (int i = 0; i < static_cast<int>(t.size()); ++i) {
      int c = t[i] - BASE;
      while (v != 0 && st[v].next[c] == -1) {
        v = st[v].link;
        l = st[v].len;
      }
      if (st[v].next[c] != -1) {
        v = st[v].next[c];
        ++l;
      }
      if (l > best) {
        best = l;
        best_pos = i;
      }
    }
    return best ? t.substr(best_pos - best + 1, best) : "";
  }
};
