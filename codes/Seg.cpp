struct Seg{
  int n;
  v64 tree;

  void build(int i,int l,int r,auto const&v){
    if(l+1==r){
      tree[i]=v[l];
      return;}
    int m=(l+r)>>1,rc=i+((r-l)&~1);
    build(i+1,l,m,v);
    build(rc,m,r,v);
    tree[i]=tree[i+1]+tree[rc];}

  void upd(int i,int l,int r,int j,int v){
    if(l+1==r){
      tree[i]=v;
      return;}
    int m=(l+r)>>1,rc=i+((r-l)&~1);
    if(j<m)upd(i+1,l,m,j,v);
    else upd(rc,m,r,j,v);
    tree[i]=tree[i+1]+tree[rc];}

  i64 ask(int i,int l,int r,int lo,int hi)const{
    if(hi<=l||r<=lo)return 0;
    if(lo<=l&&r<=hi)return tree[i];
    int m=(l+r)>>1,rc=i+((r-l)&~1);
    return ask(i+1,l,m,lo,hi)+ask(rc,m,r,lo,
      hi);}

  Seg(vi const&v){
    tree.resize(2*(n=size(v))-1);
    build(0,0,n,v);}

  void upd(int j,int v){upd(0,0,n,j,v);}

  i64 ask(int l,int r)const{
    return ask(0,0,n,l,r);}};
