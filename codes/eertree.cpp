// Palindromic tree (Eertree) on 'a'..'z'.
// Time O(n), Space O(n*ALPHA); <= n+2 nodes.
// Roots: 0 (len=-1, odd) and 1 (len=0, even).
struct Eertree {
  static constexpr int ALPHA = 26;
  struct Node {
    int len = 0, link = 0;
    ll cnt = 0;
    int nxt[ALPHA]{};};
  vector<Node>tree;
  string s;
  int last = 1;

  Eertree(const string & str = "") {
    init();
    for (char ch:str)extend(ch);}

  void init() {
    tree.assign(2, {});
    tree[0].len = - 1;
    s.clear();
    last = 1;}
  // Longest pal suffix extendable by s.back().

  int getLink(int u)const {
    int pos = sz(s) - 1;
    while (pos - tree[u].len - 1<0 ||
      s[pos - tree[u].len - 1] != s[pos])
      u = tree[u].link;
    return u;}
  // Appends ch; true if new distinct pal added.

  bool extend(char ch) {
    s.push_back(ch);
    int c = ch - 'a', cur = getLink(last);
    bool isNew = !tree[cur].nxt[c];
    if (isNew) {
      int u = sz(tree);
      tree.emplace_back();
      tree[u].len = tree[cur].len + 2;
      tree[u].link =
        tree[u].len == 1?1:
        tree[getLink(tree[cur].link)].nxt[c];
      tree[cur].nxt[c] = u;}
    last = tree[cur].nxt[c];
    ++tree[last].cnt;
    return isNew;}

  int distinct()const {return sz(tree) - 2;}
  // Propagates cnt to links (call once).

  void calcOcc() {
    for (int i = sz(tree) - 1; i >= 2; --i)
      tree[tree[i].link].cnt += tree[i].cnt;}};
