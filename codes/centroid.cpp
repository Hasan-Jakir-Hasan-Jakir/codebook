// Centroid decomp on 0-idx nonempty tree.
// Build/decomp O(n log n), O(n) space.
struct Centroid{
  int n=0,root=-1;
  // par: centroid parent (-1 at root).
  vi par,dep,sz;
  vvi cenTree;
  Centroid(const vvi&adj={}){
    if(sz(adj))build(adj);}
  static int dfsSz(const vvi&adj,const vi&dead,
    vi&sz,int u,int parent){
    sz[u]=1;
    for(int v:adj[u])if(v!=parent&&!dead[v])
      sz[u]+=dfsSz(adj,dead,sz,v,u);
    return sz[u];}
  static int findCen(const vvi&adj,
    const vi&dead,const vi&sz,int u,int parent,
    int tot){
    for(int v:adj[u])
      if(v!=parent&&!dead[v]&&sz[v]*2>tot)
        return findCen(adj,dead,sz,v,u,tot);
    return u;}
  void build(const vvi&adj){
    n=sz(adj),root=-1;
    par.assign(n,-1),dep=sz=vi(n,0);
    cenTree.assign(n,{});
    vi dead(n,0);
    auto go=[&](auto&self,int u,int parent,
      int depth)->void{
      int tot=dfsSz(adj,dead,sz,u,-1);
      int cen=findCen(adj,dead,sz,u,-1,tot);
      dead[cen]=1,par[cen]=parent;
      dep[cen]=depth;
      if(parent==-1)root=cen;
      else cenTree[parent].push_back(cen);
      for(int v:adj[cen])if(!dead[v])
        self(self,v,cen,depth+1);};
    go(go,0,-1,0);}
  // Calls fn(cen, dead) per centroid top-down.
  template<class Fn>
  static void decomp(const vvi&adj,Fn&&fn){
    int n=sz(adj);
    vi dead(n,0),sz=dead;
    auto go=[&](auto&self,int u)->void{
      int tot=dfsSz(adj,dead,sz,u,-1);
      int cen=findCen(adj,dead,sz,u,-1,tot);
      fn(cen,as_const(dead));
      dead[cen]=1;
      for(int v:adj[cen])if(!dead[v])
        self(self,v);};
    go(go,0);}};
