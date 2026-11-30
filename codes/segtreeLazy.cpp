// Lazy segtree (range add, range sum).
// Build O(n), ops O(log n), space 4*n.
// 0-indexed [l, r); edit merge/apply to adapt.
struct Lazy{
  int n=0;
  vll tree,lazy;

  Lazy(const vll&arr):n(sz(arr)),tree(2*n-1,0),
    lazy(2*n-1,0){
    if(n)build(0,0,n,arr);}

  void upd(int l,int r,ll v){
    if(l<r)upd(0,0,n,l,r,v);}

  ll qry(int l,int r){
    return l<r?yy(1,0,n,l,r):0;}
  private:

  static ll merge(ll a,ll b){return a+b;}

  void apply(int u,int l,int r,ll val){
    tree[u]+=val*(r-l);
    lazy[u]+=val;}

  void push(int u,int l,int r){
    apply(u+1,l,l+r>>1,lazy[u]);
    apply(u+(r-l&~1),l+r>>1,r,lazy[u]);
    lazy[u]=0;}

  void build(int u,int l,int r,const vll&arr){
    if(r-l==1){
      tree[u]=arr[l];
      return;}
    build(u+1,l,l+r>>1,arr);
    build(u+(r-l&~1),l+r>>1,r,arr);
    pull(u);}

  void upd(int u,int l,int r,int x,int y,ll v){
    if(x>=r||y<=l)return;
    if(x<=l&&r<=y){
      apply(u,l,r,val);
      return;}
    if(lazy[u])push(u,l,r);
    upd(u+1,l,l+r>>1,x,y,val);
    upd(u+(r-l&~1),l+r>>1,r,x,y,val);
    pull(u);}

  ll qry(int u,int l,int r,int x,int y){
    if(x>=r||y<=l)return 0;
    if(x<=l&&r<=y)return tree[u];
    push(u,l,r);
    return merge(yy(u+1,l,l+r>>1,x,y),
      yy(u+(r-l&~1),l+r>>1,r,x,y));}};
