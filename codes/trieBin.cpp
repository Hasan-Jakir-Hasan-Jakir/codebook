// Binary trie multiset for x in [0, 2^BITS).
// Ops O(BITS) time, O(n*BITS) space (root=0).
struct BinTrie {
  // 60 for 64-bit.
  static constexpr int BITS = 30;
  struct Node {int child[2]{}, cnt = 0;};
  vector<Node>trie{1};
  // delta=1 inserts, -1 erases (x exists).

  void add(ll x, int delta = 1) {
    int u = 0;
    trie[u].cnt += delta;
    for (int b = BITS - 1; b >= 0; --b) {
      int bit = (x>>b) & 1;
      if (!trie[u].child[bit]) {
        trie[u].child[bit] = sz(trie);
        trie.push_back({});}
      u = trie[u].child[bit];
      trie[u].cnt += delta;}}
  // Max (y ^ x), -1 if empty.
  // Min: prefer same bit.

  ll maxXor(ll x)const {
    if (!trie[0].cnt)return - 1;
    int u = 0;
    ll ans = 0;
    for (int b = BITS - 1; b >= 0; --b) {
      int bit = (x>>b) & 1, v = trie[u].child[bit ^ 1];
      if (v && trie[v].cnt>0) {
        ans |= 1LL<<b;
        u = v;
      }else u = trie[u].child[bit];}
    return ans;}
  // Count of stored y with (y ^ x) < k.

  int cntLess(ll x, ll k)const {
    if (k <= 0 || !trie[0].cnt)return 0;
    if (k >= (1LL<<BITS))return trie[0].cnt;
    int u = 0, ans = 0;
    for (int b = BITS - 1; b >= 0; --b) {
      int bx = (x>>b) & 1, bk = (k>>b) & 1;
      if (bk) {
        int v = trie[u].child[bx];
        if (v)ans += trie[v].cnt;
        u = trie[u].child[bx ^ 1];
      }else u = trie[u].child[bx];
      if (!u)break;}
    return ans;}};
