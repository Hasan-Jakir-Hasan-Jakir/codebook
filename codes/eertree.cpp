template <int ALPHA = 26, char BASE = 'a'>
struct Eertree {
  struct Node {
    int len = 0, link = 0;
    i64 cnt = 0;
    int next[ALPHA]{};
  };

  vector<Node> tr;
  string s;
  int last = 0;

  Eertree() { init(); }
  explicit Eertree(const string& str) {
    init();
    for (char ch : str) extend(ch);
  }

  void init() {
    tr.assign(2, Node{});
    tr[0].len = -1;
    tr[0].link = 0;
    tr[1].len = 0;
    tr[1].link = 0;
    s.clear();
    last = 1;
  }

  int get_link(int u) const {
    int pos = static_cast<int>(s.size()) - 1;
    while (pos - tr[u].len - 1 < 0 || s[pos - tr[u].len - 1] != s[pos])
      u = tr[u].link;
    return u;
  }

  bool extend(char ch) {
    s.push_back(ch);
    int c = ch - BASE;
    int cur = get_link(last);
    bool created = false;
    if (!tr[cur].next[c]) {
      created = true;
      int nw = static_cast<int>(tr.size());
      tr.push_back(Node{});
      tr[nw].len = tr[cur].len + 2;
      tr[nw].link =
          (tr[nw].len == 1) ? 1 : tr[get_link(tr[cur].link)].next[c];
      tr[cur].next[c] = nw;
    }
    last = tr[cur].next[c];
    ++tr[last].cnt;
    return created;
  }

  int distinct_palindromes() const { return static_cast<int>(tr.size()) - 2; }

  void calc_frequencies() {
    for (int i = static_cast<int>(tr.size()) - 1; i >= 2; --i)
      tr[tr[i].link].cnt += tr[i].cnt;
  }
};
