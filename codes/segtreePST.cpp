// Persistent segtree on half-open [lo, hi).
// Ops O(log d), build O(d), d = hi - lo.
// Root 0 = empty; reserve ~q*log2(d)+2*d.
struct PST{
  struct Node{int chL=0,chR=0; ll sum=0;};
  int lo,hi;
  vector<Node>tree;
  PST(int lo=0,int hi=0,int cap=0):
    lo(lo),hi(hi){
    if(cap>0)tree.reserve(cap+1);
    tree.push_back({});}
  int clone(int u){
    tree.push_back(tree[u]);
    return sz(tree)-1;}
  // O(hi-lo) build from vals; ret root.
  int build(const vll&vals){
    return lo<hi?build(lo,hi,vals):0;}
  int add(int prevRt,int pos,ll delta){
    return add(prevRt,lo,hi,pos,delta);}
  ll qry(int rt,int ql,int qr)const{
    return ql<qr?qry(rt,lo,hi,ql,qr):0;}
  // 0-indexed k-th in (rtR-rtL); counts >= 0,
  // returns hi if k out of range.
  int kth(int rtL,int rtR,ll k)const{
    if(k<0||k>=tree[rtR].sum-tree[rtL].sum)
      return hi;
    return kth(rtL,rtR,lo,hi,k);}
  int build(int l,int r,const vll&vals){
    int u=clone(0);
    if(r-l==1){
      tree[u].sum=vals[l-lo];
      return u;}
    int mid=l+(r-l)/2;
    int chL=build(l,mid,vals);
    int chR=build(mid,r,vals);
    tree[u].chL=chL,tree[u].chR=chR;
    tree[u].sum=tree[chL].sum+tree[chR].sum;
    return u;}
  int add(int prevRt,int l,int r,
      int pos,ll delta){
    int u=clone(prevRt);
    tree[u].sum+=delta;
    if(r-l==1)return u;
    int mid=l+(r-l)/2;
    if(pos<mid){
      int chL=add(tree[u].chL,l,mid,pos,delta);
      tree[u].chL=chL;
    }else{
      int chR=add(tree[u].chR,mid,r,pos,delta);
      tree[u].chR=chR;}
    return u;}
  ll qry(int u,int l,int r,int ql,int qr)const{
    if(!u||ql>=r||qr<=l)return 0;
    if(ql<=l&&r<=qr)return tree[u].sum;
    int mid=l+(r-l)/2;
    return qry(tree[u].chL,l,mid,ql,qr)
      +qry(tree[u].chR,mid,r,ql,qr);}
  int kth(int uL,int uR,int l,int r,
      ll k)const{
    if(r-l==1)return l;
    ll cnt=tree[tree[uR].chL].sum
      -tree[tree[uL].chL].sum;
    int mid=l+(r-l)/2;
    if(k<cnt)
      return kth(tree[uL].chL,tree[uR].chL,
        l,mid,k);
    return kth(tree[uL].chR,tree[uR].chR,
      mid,r,k-cnt);}};
