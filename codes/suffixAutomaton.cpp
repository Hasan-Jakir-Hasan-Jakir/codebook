// Suffix Automaton (SAM) on 'a'..'z'.
// Time O(n*ALPHA); <= 2n+2 states.
// Call calcOcc() before count().
struct SAM {
  static constexpr int ALPHA = 26;
  struct State {
    int len = 0, link = - 1;
    array<int, ALPHA>nxt;
    ll occ = 0;

    State() {nxt.fill(- 1);}};
  vector<State>states{1};
  int last = 0, maxLen = 0;

  SAM(const string & s = "") {
    for (char c:s)extend(c);}

  void extend(char c) {
    int ch = c - 'a', cur = sz(states);
    states.emplace_back();
    states[cur].len = states[last].len + 1;
    states[cur].occ = 1;
    maxLen = max(maxLen, states[cur].len);
    int u = last;
    while (u != - 1 && states[u].nxt[ch] == - 1)
      states[u].nxt[ch] = cur, u = states[u].link;
    if (u == - 1)states[cur].link = 0;
    else {
      int v = states[u].nxt[ch];
      if (states[u].len + 1 == states[v].len)
        states[cur].link = v;
      else {
        int clone = sz(states);
        states.push_back(states[v]);
        states[clone].len = states[u].len + 1;
        states[clone].occ = 0;
        while (u != - 1 && states[u].nxt[ch] == v)
          states[u].nxt[ch] = clone, u = states[u].link;
        states[v].link = states[cur].link = clone;}}
    last = cur;}
  // Distinct non-empty substrings.

  ll distinct()const {
    ll ans = 0;
    for (int i = 1; i<sz(states); ++i) {
      int link = states[i].link;
      ans += states[i].len - states[link].len;}
    return ans;}
  // Topo-sort endpos counts in O(n).

  void calcOcc() {
    vi cnt(maxLen + 1), ord(sz(states));
    for (auto & state:states)++cnt[state.len];
    for (int i = 1; i <= maxLen; ++i)cnt[i] += cnt[i - 1];
    for (int i = sz(states) - 1; i >= 0; --i)
      ord[--cnt[states[i].len]] = i;
    for (int i = sz(states) - 1; i >= 1; --i) {
      int u = ord[i], link = states[u].link;
      states[link].occ += states[u].occ;}}
  // Matches of pat (needs calcOcc).

  ll count(const string & pat)const {
    int u = 0;
    for (char c:pat) {
      u = states[u].nxt[c - 'a'];
      if (u == - 1)return 0;}
    return states[u].occ;}
  // Longest common substring in O(|str|).

  string lcs(const string & str)const {
    int u = 0, curLen = 0, best = 0, pos = 0;
    for (int i = 0; i<sz(str); ++i) {
      int ch = str[i] - 'a';
      while (u && states[u].nxt[ch] == - 1)
        u = states[u].link, curLen = states[u].len;
      if (states[u].nxt[ch] != - 1)
        u = states[u].nxt[ch], ++curLen;
      if (curLen>best)best = curLen, pos = i;}
    if (!best)return"";
    return str.substr(pos - best + 1, best);}};
