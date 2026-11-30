// Berlekamp-Massey + Kitamasa linear rec.
// bm O(n^2), linRec O(n^2+L^2 log k); k>=0.
// Prime mod, >=2L; s[i]=sum rec[j]s[i-1-j].
vll bm(vll seq,ll mod=MOD){
  for(ll&x:seq)x=norm(x,mod);
  int n=sz(seq),len=0,shift=0;
  vll cur(n+1),best(n+1),tmp;
  cur[0]=best[0]=1;
  ll bestD=1;
  for(int i=0; i<n; ++i){
    ++shift;
    ll delta=seq[i];
    for(int j=1; j<=len; ++j)
      delta=add(delta,
        mul(cur[j],seq[i-j],mod),mod);
    if(!delta)continue;
    tmp=cur;
    ll fac=mul(delta,inv(bestD,mod),mod);
    for(int j=shift; j<n; ++j)
      cur[j]=sub(cur[j],
        mul(fac,best[j-shift],mod),mod);
    if(2*len<=i)
      len=i+1-len,best=move(tmp),
      bestD=delta,shift=0;}
  vll rec(len);
  for(int i=0; i<len; ++i)
    rec[i]=sub(0,cur[i+1],mod);
  return rec;}

// 0-indexed seq[idx] via BM+Kitamasa; idx>=0.
ll linRec(vll seq,ll idx,ll mod=MOD){
  for(ll&x:seq)x=norm(x,mod);
  if(idx<sz(seq))return seq[idx];
  vll rec=bm(seq,mod);
  int len=sz(rec);
  if(!len)return 0;
  if(len==1)
    return mul(seq[0],pw(rec[0],idx,mod),mod);
  auto combine=[&](const vll&a,const vll&b){
    vll prod(2*len-1);
    for(int i=0; i<len; ++i)
      for(int j=0; j<len; ++j)
        prod[i+j]=add(prod[i+j],
          mul(a[i],b[j],mod),mod);
    for(int i=2*len-2; i>=len; --i)if(prod[i])
      for(int j=0; j<len; ++j)
        prod[i-1-j]=add(prod[i-1-j],
          mul(prod[i],rec[j],mod),mod);
    prod.resize(len);
    return prod;};
  vll res(len),base(len);
  res[0]=base[1]=1;
  for(; idx>0; idx>>=1,base=combine(base,base))
    if(idx&1)res=combine(res,base);
  ll ans=0;
  for(int i=0; i<len; ++i)
    ans=add(ans,mul(res[i],seq[i],mod),mod);
  return ans;}
