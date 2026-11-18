struct BIT{
  int n;
  v64 tree;

  i64 ask(int i)const{
    i64 ans=0;
    for(; i; i&=i-1)ans+=tree[i];
    return ans;}

  BIT(vi const&v){
    tree.assign(n=v.size()+1,0);
    for(int i=1; i<n; ++i){
      tree[i]+=v[i-1];
      int p=i+(i&-i);
      if(p<n)tree[p]+=tree[i];}}

  void upd(int i,int v){
    for(++i; i<n; i+=i&-i)tree[i]+=v;}

  i64 ask(int lo,int hi)const{
    return ask(hi)-ask(lo);}};
