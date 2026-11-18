struct Lazy{
  int n;
  va64_2 tree;

  void build(int i,int l,int r,auto const&v){
    if(l+1==r){
      tree[i]={v[l],0};
      return;}
    int m=(l+r)>>1,rc=i+((r-l)&~1);
    build(i+1,l,m,v);
    build(rc,m,r,v);
    tree[i][0]=tree[i+1][0]+tree[rc][0];}

  void push(int i,int l,int r){
    int m=(l+r)>>1,rc=i+((r-l)&~1);
    i64 d=tree[i][1];
    tree[i][1]=0;
    tree[i+1][0]+=(m-l)*d;
    tree[i+1][1]+=d;
    tree[rc][0]+=(r-m)*d;
    tree[rc][1]+=d;}

  void upd(int i,int l,int r,int lo,int hi,
    int v){
    if(hi<=l||r<=lo)return;
    if(lo<=l&&r<=hi){
      tree[i][0]+=i64(r-l)*v;
      tree[i][1]+=v;
      return;}
    if(tree[i][1])push(i,l,r);
    int m=(l+r)>>1,rc=i+((r-l)&~1);
    upd(i+1,l,m,lo,hi,v);
    upd(rc,m,r,lo,hi,v);
    tree[i][0]=tree[i+1][0]+tree[rc][0];}

  i64 ask(int i,int l,int r,int lo,int hi){
    if(hi<=l||r<=lo)return 0;
    if(lo<=l&&r<=hi)return tree[i][0];
    if(tree[i][1])push(i,l,r);
    int m=(l+r)>>1,rc=i+((r-l)&~1);
    return ask(i+1,l,m,lo,hi)+ask(rc,m,r,lo,
      hi);}

  Lazy(vi const&v){
    tree.assign(2*(n=size(v))-1,{0,0});
    build(0,0,n,v);}

  void upd(int l,int r,int v){upd(0,0,n,l,r,v);}

  i64 ask(int l,int r){return ask(0,0,n,l,r);}};
