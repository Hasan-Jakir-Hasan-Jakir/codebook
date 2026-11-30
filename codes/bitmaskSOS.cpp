// Bitmask enumeration & SOS DP, 0-indexed.
// Submasks O(3^n total), SOS O(bits 2^bits).
// Calls fn(sub) on submasks of mask to 0.
template<class Fn>
void forSub(int mask,Fn&&fn){
  for(int sub=mask;;sub=(sub-1)&mask){
    fn(sub);
    if(!sub)break;}}

// Gosper's hack: k-subsets of [0,n), n<=62.
template<class Fn>
void forKSub(int n,int k,Fn&&fn){
  if(k<0||k>n)return;
  if(!k){fn(0);return;}
  ll lim=1LL<<n,sub=(1LL<<k)-1;
  while(sub<lim){
    fn(sub);
    ll lsb=sub&-sub,carry=sub+lsb;
    sub=(((carry^sub)>>2)/lsb)|carry;}}

// SOS/Mobius helper (sup=0 sub, 1 sup).
vll sosStep(vll dp,int bits,bool sup,int sgn){
  for(int bit=0;bit<bits;++bit)
    for(int mask=0;mask<(1<<bits);++mask)
      if(((mask>>bit)&1)!=sup)
        dp[mask]+=sgn*dp[mask^(1<<bit)];
  return dp;}

// Subset sum & inv: sum_{s sub m} dp[s].
vll sosFwd(vll dp,int bits){
  return sosStep(move(dp),bits,0,1);}

vll sosBwd(vll dp,int bits){
  return sosStep(move(dp),bits,0,-1);}

// Superset sum & inv: sum_{s sup m} dp[s].
vll supFwd(vll dp,int bits){
  return sosStep(move(dp),bits,1,1);}

vll supBwd(vll dp,int bits){
  return sosStep(move(dp),bits,1,-1);}
