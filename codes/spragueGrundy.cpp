// Impartial games: mex, Nim, DAG, Hackenbush
// O(n) mex/Nim, O(V+E) DAG, O(V) Hackenbush
// 0-idx; Misere Nim: all<=1?!x:x!=0

int mex(const vi & vals) {
  int n = sz(vals), ans = 0;
  vi seen(n + 1);
  for (int x:vals)if (0 <= x && x <= n)seen[x] = 1;
  while (seen[ans])++ans;
  return ans;}

ll nimSum(const vll & piles) {
  ll ans = 0;
  for (ll x:piles)ans ^= x;
  return ans;}
// 0-idx staircase Nim (i->i-1, 0 sink).

ll stairNim(const vll & piles) {
  ll ans = 0;
  for (int i = 1; i<sz(piles); i += 2)ans ^= piles[i];
  return ans;}

vi grundyDag(const vvi & adj) {
  int n = sz(adj);
  vi grundy(n, - 1);
  auto dfs = [ & ](auto & self, int u)->int {
    if (grundy[u] >= 0)return grundy[u];
    vi reach;
    for (int v:adj[u])reach.push_back(self(self, v));
    return grundy[u] = mex(reach);};
  for (int u = 0; u<n; ++u)if (grundy[u]<0)dfs(dfs, u);
  return grundy;}
// Colon principle: tree rooted at root.

int hackenbush(const vvi & adj, int root = 0) {
  auto dfs = [ & ](auto & self, int u, int par)->int {
    int ans = 0;
    for (int v:adj[u])if (v != par)ans ^= self(self, v, u) + 1;
    return ans;};
  return dfs(dfs, root, - 1);}
