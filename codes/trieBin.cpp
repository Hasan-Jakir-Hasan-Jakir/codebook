template <int BITS = 30>
struct BinTrie {
  struct Node {
    int ch[2]{0, 0};
    int cnt = 0;
  };
  vector<Node> tr;

  BinTrie() { tr.assign(1, Node{}); }

  void insert(i64 x) {
    int u = 0;
    ++tr[u].cnt;
    for (int b = BITS - 1; b >= 0; --b) {
      int bit = static_cast<int>((x >> b) & 1);
      if (!tr[u].ch[bit]) {
        int nxt = static_cast<int>(tr.size());
        tr.push_back(Node{});
        tr[u].ch[bit] = nxt;
      }
      u = tr[u].ch[bit];
      ++tr[u].cnt;
    }
  }

  bool erase(i64 x) {
    int u = 0;
    for (int b = BITS - 1; b >= 0; --b) {
      int bit = static_cast<int>((x >> b) & 1);
      u = tr[u].ch[bit];
      if (!u || tr[u].cnt == 0) return false;
    }
    u = 0;
    --tr[u].cnt;
    for (int b = BITS - 1; b >= 0; --b) {
      int bit = static_cast<int>((x >> b) & 1);
      u = tr[u].ch[bit];
      --tr[u].cnt;
    }
    return true;
  }

  // Returns -1 if empty.
  i64 max_xor(i64 x) const {
    if (tr[0].cnt == 0) return -1;
    int u = 0;
    i64 ans = 0;
    for (int b = BITS - 1; b >= 0; --b) {
      int want = static_cast<int>(((x >> b) & 1) ^ 1);
      if (tr[u].ch[want] && tr[tr[u].ch[want]].cnt > 0) {
        ans |= i64(1) << b;
        u = tr[u].ch[want];
      } else {
        u = tr[u].ch[want ^ 1];
      }
    }
    return ans;
  }

  // Returns -1 if empty.
  i64 min_xor(i64 x) const {
    if (tr[0].cnt == 0) return -1;
    int u = 0;
    i64 ans = 0;
    for (int b = BITS - 1; b >= 0; --b) {
      int want = static_cast<int>((x >> b) & 1);
      if (tr[u].ch[want] && tr[tr[u].ch[want]].cnt > 0) {
        u = tr[u].ch[want];
      } else {
        ans |= i64(1) << b;
        u = tr[u].ch[want ^ 1];
      }
    }
    return ans;
  }

  // Number of stored elements y such that (y ^ x) < k.
  int count_xor_less(i64 x, i64 k) const {
    if (k <= 0 || tr[0].cnt == 0) return 0;
    if (k >= (i64(1) << BITS)) return tr[0].cnt;
    int u = 0, ans = 0;
    for (int b = BITS - 1; b >= 0 && u >= 0; --b) {
      int bx = static_cast<int>((x >> b) & 1);
      int bk = static_cast<int>((k >> b) & 1);
      if (bk) {
        if (tr[u].ch[bx]) ans += tr[tr[u].ch[bx]].cnt;
        u = tr[u].ch[bx ^ 1];
      } else {
        u = tr[u].ch[bx];
      }
      if (u == 0) break;
    }
    return ans;
  }
};
