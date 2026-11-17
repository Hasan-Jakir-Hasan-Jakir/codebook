i64 push(i64 x,vi&cnt){return (2*++cnt[x]-1)*x;}

i64 pop(i64 x,vi&cnt){return -(2*--cnt[x]+1)*x;}

v64 mosAlgo(vai3&query,vi const&v){
  const int B=max(1.0,sqrt(size(v)));
  sort(all(query),[B](ai3 x,ai3 y){
    int bx=x[0]/B,by=y[0]/B;
    if(bx!=by)return bx<by;
    if(bx&1)return x[1]>y[1];
    return x[1]<y[1];});
  vi cnt(*max_element(all(v))+1);
  v64 ans(query.size());
  int L=0,R=0;
  i64 ask=0;
  for(auto [lo,hi,id]:query){
    while(L>lo)ask+=push(v[--L],cnt);
    while(R<hi)ask+=push(v[R++],cnt);
    while(L<lo)ask+=pop(v[L++],cnt);
    while(R>hi)ask+=pop(v[--R],cnt);
    ans[id]=ask;}
  return ans;}