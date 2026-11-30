// DSU on tree (sack) for subtree queries.
// Build O(n); run O(n log n) ops, O(n) ans.
// 0-indexed nonempty tree; default root 0.
struct Sack{
  int n=0,root=0,timer=0;
  vvi adj;
  vi sz,heavy,tin,tout,ord;
  Sack(const vvi&adjIn={},int rootIn=0){
    if(sz(adjIn))build(adjIn,rootIn);}
  void build(const vvi&adjIn,int rootIn=0){
    n=sz(adjIn),root=rootIn,adj=adjIn,timer=0;
    heavy=vi(n,-1),sz=tin=tout=ord=vi(n,0);
    auto dfs=[&](auto&self,int u,int par)->void{
      tin[u]=timer,ord[timer++]=u,sz[u]=1;
      int maxSz=0;
      for(int v:adj[u])if(v!=par){
        self(self,v,u);
        sz[u]+=sz[v];
        if(sz[v]>maxSz)
          maxSz=sz[v],heavy[u]=v;}
      tout[u]=timer;};
    dfs(dfs,root,-1);}
  // ans(u) runs when u's subtree is in DS.
  template<class Add,class Rem,class Ans>
  void run(Add&&add,Rem&&rem,Ans&&ans)const{
    auto dfs=[&](auto&self,int u,int par,
      bool keep)->void{
      for(int v:adj[u])if(v!=par&&v!=heavy[u])
        self(self,v,u,0);
      // Keep heavy child's state in DS.
      if(heavy[u]!=-1)self(self,heavy[u],u,1);
      for(int v:adj[u])
        if(v!=par&&v!=heavy[u])
          for(int i=tin[v];i<tout[v];++i)
            add(ord[i]);
      add(u),ans(u);
      if(!keep)
        for(int i=tin[u];i<tout[u];++i)
          rem(ord[i]);};
    dfs(dfs,root,-1,0);}};
