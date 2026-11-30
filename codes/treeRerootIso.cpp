// Tree diameter, centers, reroot DP & hash.
// Connected 0-indexed tree (n>=1); O(n) each.
tuple<int,int,int,vi>treeDiam(const vvi&adj){
  int n=sz(adj);
  auto bfs=[&](int src)->pair<int,vi>{
    vi par(n,-1),que{src};
    for(int i=0;i<sz(que);++i)
      for(int v:adj[que[i]])
        if(v!=src&&par[v]==-1)
          par[v]=que[i],que.push_back(v);
    return{que.back(),par};};
  int u=bfs(0).first;
  auto[v,par]=bfs(u);
  vi path;
  for(int cur=v;cur!=-1;cur=par[cur])
    path.push_back(cur);
  reverse(all(path));
  return{sz(path)-1,u,v,path};}

// 1 or 2 diameter midpoints in O(n).
vi treeCenters(const vvi&adj){
  vi path=get<3>(treeDiam(adj));
  int m=sz(path);
  if(m&1)return{path[m/2]};
  return{path[m/2-1],path[m/2]};}

// Prefix/suffix reroot DP in O(n) (no inv).
// merge(a,b): assoc w/ id; lift(dp,u,par).
template<class T,class Merge,class Lift>
vector<T>reroot(const vvi&adj,T id,
  Merge&&merge,Lift&&lift){
  int n=sz(adj);
  vector<T>down(n,id),ans(n,id);
  auto dfsDown=[&](auto&self,int u,
    int par)->void{
    for(int v:adj[u])if(v!=par){
      self(self,v,u);
      down[u]=merge(down[u],
        lift(down[v],v,u));}};
  dfsDown(dfsDown,0,-1);
  auto dfsUp=[&](auto&self,int u,int par,
    const T&up)->void{
    int deg=sz(adj[u]);
    vector<T>vals(deg),pref(deg+1,id),
      suff(deg+1,id);
    for(int i=0;i<deg;++i){
      int v=adj[u][i];
      vals[i]=v==par?up:lift(down[v],v,u);
      pref[i+1]=merge(pref[i],vals[i]);}
    ans[u]=pref[deg];
    for(int i=deg-1;i>=0;--i)
      suff[i]=merge(vals[i],suff[i+1]);
    for(int i=0;i<deg;++i){
      int v=adj[u][i];
      if(v!=par)self(self,v,u,lift(merge(
        pref[i],suff[i+1]),u,v));}};
  dfsUp(dfsUp,0,-1,id);
  return ans;}

// Rooted/unrooted O(n) tree hash (splitmix64).
ull treeHash(const vvi&adj,int root){
  static const ull SALT=chrono::steady_clock::
    now().time_since_epoch().count();
  auto mix=[&](ull x){
    x+=SALT+0x9e3779b97f4a7c15ULL;
    x=(x^(x>>30))*0xbf58476d1ce4e5b9ULL;
    x=(x^(x>>27))*0x94d049bb133111ebULL;
    return x^(x>>31);};
  auto dfs=[&](auto&self,int u,int par)->ull{
    ull res=1;
    for(int v:adj[u])
      if(v!=par)res+=mix(self(self,v,u));
    return res;};
  return dfs(dfs,root,-1);}

ull treeHash(const vvi&adj){
  vi ctrs=treeCenters(adj);
  if(sz(ctrs)==1)return treeHash(adj,ctrs[0]);
  ull a=treeHash(adj,ctrs[0]);
  ull b=treeHash(adj,ctrs[1]);
  if(a>b)swap(a,b);
  return a*0x9e3779b97f4a7c15ULL^b;}
