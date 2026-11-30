// Heavy-Light Decomposition (0-indexed tree).
// O(N) build, O(log N) sub, O(log^2 N) path.
// qryPath needs comm merge; onEdge=1: edges.
template<class T=ll,class F=plus<T>>
struct HLD{
  int n=0;
  bool onEdge=0;
  vi par,dep,heavy,head,pos,sz,ord;
  Seg<T,F>seg;
  HLD(){}
  HLD(const vvi&adj,const vector<T>&vals={},
    int root=0,T id=T{},F merge=F{},
    bool isEdge=0){
    build(adj,vals,root,id,merge,isEdge);}
  void build(const vvi&adj,
    const vector<T>&vals={},int root=0,T id=T{},
    F merge=F{},bool isEdge=0){
    n=sz(adj),onEdge=isEdge;
    par=heavy=vi(n,-1);
    dep=head=pos=sz=ord=vi(n,0);
    auto dfs1=[&](auto&self,int u,int from)
      ->int{
      par[u]=from,sz[u]=1;
      int maxSz=0;
      for(int v:adj[u])if(v!=from){
        dep[v]=dep[u]+1;
        int subSz=self(self,v,u);
        sz[u]+=subSz;
        if(subSz>maxSz)maxSz=subSz,heavy[u]=v;}
      return sz[u];};
    dfs1(dfs1,root,-1);
    int timer=0;
    auto dfs2=[&](auto&self,int u,int top)
      ->void{
      head[u]=top,pos[u]=timer,ord[timer++]=u;
      if(heavy[u]!=-1)self(self,heavy[u],top);
      for(int v:adj[u])
        if(v!=par[u]&&v!=heavy[u])
          self(self,v,v);};
    dfs2(dfs2,root,root);
    vector<T>base(n,id);
    for(int i=0;i<sz(vals);++i)
      base[pos[i]]=vals[i];
    if(onEdge)base[pos[root]]=id;
    seg=Seg<T,F>(base,id,merge);}
  void upd(int u,const T&x){seg.upd(pos[u],x);}
  void updEdge(int u,int v,const T&x){
    seg.upd(pos[dep[u]>dep[v]?u:v],x);}
  int lca(int u,int v)const{
    while(head[u]!=head[v]){
      if(dep[head[u]]<dep[head[v]])swap(u,v);
      u=par[head[u]];}
    return dep[u]<dep[v]?u:v;}
  // Calls fn(l, r) on [l, r) path ranges.
  template<class G>
  void forPath(int u,int v,G&&fn)const{
    while(head[u]!=head[v]){
      if(dep[head[u]]<dep[head[v]])swap(u,v);
      fn(pos[head[u]],pos[u]+1);
      u=par[head[u]];}
    if(dep[u]>dep[v])swap(u,v);
    int l=pos[u]+onEdge,r=pos[v]+1;
    if(l<r)fn(l,r);}
  T qryPath(int u,int v)const{
    T res=seg.id;
    forPath(u,v,[&](int l,int r){
      res=seg.merge(res,seg.qry(l,r));});
    return res;}
  T qrySub(int u)const{
    int l=pos[u]+onEdge,r=pos[u]+sz[u];
    return l<r?seg.qry(l,r):seg.id;}};
