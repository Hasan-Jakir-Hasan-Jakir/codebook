// Euler-tour RMQ LCA on 0-indexed tree.
// Build O(n log n) time/mem; lca/dist O(1).
// Assumes connected tree; root defaults to 0.
struct LCAO1{
  int n=0;
  vi tin,dep;
  RMQ<pii>rmq;
  LCAO1(const vvi&adj={},int root=0){
    build(adj,root);}
  void build(const vvi&adj,int root=0){
    if(!(n=sz(adj)))return;
    tin=dep=vi(n,0);
    vpii tour;
    tour.reserve(2*n-1);
    // Record u on entry and after each child.
    auto dfs=[&](auto&self,int u,int par)->void{
      tin[u]=sz(tour);
      tour.push_back({dep[u],u});
      for(int v:adj[u])
        if(v!=par){
          dep[v]=dep[u]+1;
          self(self,v,u);
          tour.push_back({dep[u],u});}};
    dfs(dfs,root,root);
    rmq.init(tour);}
  int lca(int u,int v)const{
    int l=tin[u],r=tin[v];
    if(l>r)swap(l,r);
    return rmq.qry(l,r+1).second;}
  int dist(int u,int v)const{
    return dep[u]+dep[v]-2*dep[lca(u,v)];}};
