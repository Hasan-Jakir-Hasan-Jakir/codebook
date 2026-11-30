// Lazy segtree on 0-indexed [l, r).
// Build O(n), ops O(log n), space 4*n.
// Node{} is identity; indices in [0, n).
struct LazySeg{
  struct Node{ll sum=0,minVal=INF;};
  int n=0;
  vector<Node>tree;
  vll lazy;
  LazySeg(int n=0,ll val=0){build(vll(n,val));}
  LazySeg(const vll&arr){build(arr);}
  // Hook: associative merge of children.
  Node merge(Node a,Node b){
    return{a.sum+b.sum,min(a.minVal,b.minVal)};}
  // Hook: apply tag val to [l, r) & compose.
  void apply(int u,int l,int r,ll val){
    tree[u].sum+=val*(r-l);
    tree[u].minVal+=val,lazy[u]+=val;}
  void push(int u,int l,int r){
    if(!lazy[u])return;
    int mid=(l+r)>>1;
    apply(u<<1,l,mid,lazy[u]);
    apply(u<<1|1,mid,r,lazy[u]);
    lazy[u]=0;}
  void pull(int u){
    tree[u]=merge(tree[u<<1],tree[u<<1|1]);}
  void build(const vll&arr){
    n=sz(arr);
    tree.assign(4*n,{}),lazy.assign(4*n,0);
    if(n)build(1,0,n,arr);}
  void build(int u,int l,int r,const vll&arr){
    if(r-l==1){
      tree[u]={arr[l],arr[l]};
      return;}
    int mid=(l+r)>>1;
    build(u<<1,l,mid,arr);
    build(u<<1|1,mid,r,arr);
    pull(u);}
  void setVal(int pos,ll val){
    setVal(1,0,n,pos,val);}
  void setVal(int u,int l,int r,int pos,ll val){
    if(r-l==1){
      tree[u]={val,val},lazy[u]=0;
      return;}
    push(u,l,r);
    int mid=(l+r)>>1;
    if(pos<mid)setVal(u<<1,l,mid,pos,val);
    else setVal(u<<1|1,mid,r,pos,val);
    pull(u);}
  void upd(int l,int r,ll val){
    if(l<r)upd(1,0,n,l,r,val);}
  void upd(int u,int l,int r,int ql,int qr,
    ll val){
    if(ql>=r||qr<=l)return;
    if(ql<=l&&r<=qr){
      apply(u,l,r,val);
      return;}
    push(u,l,r);
    int mid=(l+r)>>1;
    upd(u<<1,l,mid,ql,qr,val);
    upd(u<<1|1,mid,r,ql,qr,val);
    pull(u);}
  Node qry(int l,int r){
    return l<r?qry(1,0,n,l,r):Node{};}
  Node qry(int u,int l,int r,int ql,int qr){
    if(ql>=r||qr<=l)return{};
    if(ql<=l&&r<=qr)return tree[u];
    push(u,l,r);
    int mid=(l+r)>>1;
    return merge(qry(u<<1,l,mid,ql,qr),
      qry(u<<1|1,mid,r,ql,qr));}
  // First i in [l, r) with pred(leaf[i]); -1
  // if none; pred must distribute over merge.
  template<class F>
  int findFirst(int l,int r,F&&pred){
    return l<r?findFirst(1,0,n,l,r,pred):-1;}
  template<class F>
  int findFirst(int u,int l,int r,int ql,int qr,
    F&pred){
    if(ql>=r||qr<=l||!pred(tree[u]))return -1;
    if(r-l==1)return l;
    push(u,l,r);
    int mid=(l+r)>>1;
    int res=findFirst(u<<1,l,mid,ql,qr,pred);
    return res!=-1?res:
      findFirst(u<<1|1,mid,r,ql,qr,pred);}};
