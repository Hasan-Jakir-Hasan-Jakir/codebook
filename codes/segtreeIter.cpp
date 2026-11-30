// Bottom-up iterative segment tree.
// O(N) build, O(log N) upd/qry; O(N) space.
// 0-indexed [l, r); merge assoc with id.
template<class T=ll,class F=plus<T>>
struct Seg{
  int n=0;
  T id{};
  F merge{};
  vector<T>tree;
  Seg(int n=0,T id=T{},F merge=F{}):
    n(n),id(id),merge(merge),tree(2*n,id){}
  Seg(const vector<T>&a,T id=T{},F merge=F{}):
    n(sz(a)),id(id),merge(merge),tree(2*n,id){
    for(int i=0; i<n; ++i)tree[n+i]=a[i];
    for(int i=n-1; i>0; --i)
      tree[i]=merge(tree[i<<1],tree[i<<1|1]);}
  void upd(int i,const T&v){
    for(tree[i+=n]=v; i>>=1;)
      tree[i]=merge(tree[i<<1],tree[i<<1|1]);}
  T get(int i)const{return tree[i+n];}
  // Folds [l, r); supports non-comm merge.
  T qry(int l,int r)const{
    T resL=id,resR=id;
    for(l+=n,r+=n; l<r; l>>=1,r>>=1){
      if(l&1)resL=merge(resL,tree[l++]);
      if(r&1)resR=merge(tree[--r],resR);}
    return merge(resL,resR);}};
