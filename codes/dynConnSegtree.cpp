// Offline dynamic connectivity on [0, q).
// 0-indexed u, v; edges active on [l, r).
// Time: O((n + q + E log q) log n).
struct DynConn{
  int n,q;
  vvpii tree;
  DynConn(int n,int q):n(n),q(q),tree(4*q){}
  void upd(int node,int l,int r,int ql,int qr,
    pii e){
    if(ql>=r||qr<=l)return;
    if(ql<=l&&r<=qr){
      tree[node].push_back(e);
      return;}
    int mid=(l+r)>>1;
    upd(node<<1,l,mid,ql,qr,e);
    upd(node<<1|1,mid,r,ql,qr,e);}
  void add(int l,int r,int u,int v){
    if(l<r)upd(1,0,q,l,r,{u,v});}
  template<class F>
  void dfs(int node,int l,int r,RollbackDSU&dsu,
    F&fn){
    int snapSz=dsu.snap();
    for(auto[a,b]:tree[node])dsu.unite(a,b);
    if(r-l==1)fn(l,dsu);
    else{
      int mid=(l+r)>>1;
      dfs(node<<1,l,mid,dsu,fn);
      dfs(node<<1|1,mid,r,dsu,fn);}
    dsu.rollback(snapSz);}
  template<class F>
  void solve(F&&fn){
    RollbackDSU dsu(n);
    dfs(1,0,q,dsu,fn);}};
