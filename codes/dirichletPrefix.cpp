// Dirichlet prefix, Du/Lucy prime sum, tau.
// Use lim~n^(2/3) in Sieve for O(n^(2/3)) Du.
// sumPhi/dirMul(g1!=1) need prime MOD.
struct DirichletPhiMu{
  int lim;
  vll prefMu,prefPhi;
  unordered_map<ll,ll>memoMu,memoPhi;
  DirichletPhiMu(const Sieve&sieve):
    lim(sieve.n),prefMu(lim+1),prefPhi(lim+1){
    for(int i=1;i<=lim;++i){
      prefMu[i]=prefMu[i-1]+sieve.mu[i];
      prefPhi[i]=
        (prefPhi[i-1]+sieve.phi[i])%MOD;}}
  ll sumMu(ll n){
    if(n<=lim)return prefMu[n];
    if(auto it=memoMu.find(n);it!=memoMu.end())
      return it->second;
    ll res=1;
    for(ll l=2,r;l<=n;l=r+1){
      r=n/(n/l);
      res-=(r-l+1)*sumMu(n/l);}
    return memoMu[n]=res;}
  ll sumPhi(ll n){
    if(n<=lim)return prefPhi[n];
    if(auto it=memoPhi.find(n);
      it!=memoPhi.end())return it->second;
    ll res=(__int128)n*(n+1)/2%MOD;
    for(ll l=2,r;l<=n;l=r+1){
      r=n/(n/l);
      res=(res-(r-l+1)%MOD*sumPhi(n/l))%MOD;}
    return memoPhi[n]=res<0?res+MOD:res;}};

// Du: f*g=h; prefF=pref f, sumG/H=pref g/h.
// Needs prime mod if g1=g(1)!=1.
template<class SumG,class SumH>
ll dirMul(ll n,const vll&prefF,SumG&&sumG,
  SumH&&sumH,unordered_map<ll,ll>&memo,
  ll g1=1,ll mod=MOD){
  if(n<sz(prefF))return prefF[n];
  ll inv=1;
  if(g1!=1){
    ll base=g1%mod,exp=mod-2;
    for(;exp>0;exp>>=1,
      base=(__int128)base*base%mod)
      if(exp&1)inv=(__int128)inv*base%mod;}
  auto calc=[&](auto&self,ll m)->ll{
    if(m<sz(prefF))return prefF[m];
    if(auto it=memo.find(m);it!=memo.end())
      return it->second;
    ll res=sumH(m)%mod;
    for(ll l=2,r;l<=m;l=r+1){
      r=m/(m/l);
      ll diffG=(sumG(r)-sumG(l-1))%mod;
      res=(res-(__int128)diffG*
        self(self,m/l))%mod;}
    if((res%=mod)<0)res+=mod;
    if(inv!=1)res=(__int128)res*inv%mod;
    return memo[m]=res;};
  return calc(calc,n);}

// Lucy: {pi(n), sum_{p<=n} p % mod}.
// O(n^(3/4)/log n) time, O(sqrt n) space.
pll primeSum(ll n,ll mod=MOD){
  if(n<2)return{0,0};
  ll root=sqrtl(n);
  vll vals,cnt,sum;
  vi loId(root+1),hiId(root+1);
  auto getId=[&](ll val){
    return val<=root?loId[val]:hiId[n/val];};
  for(ll l=1,val;l<=n;l=n/val+1){
    val=n/l;
    (val<=root?loId[val]:hiId[n/val])=sz(vals);
    vals.push_back(val);
    cnt.push_back(val-1);
    sum.push_back(
      ((__int128)val*(val+1)/2-1)%mod);}
  for(ll prime=2;prime<=root;++prime)
    if(cnt[loId[prime]]!=cnt[loId[prime-1]]){
      ll preCnt=cnt[loId[prime-1]];
      ll preSum=sum[loId[prime-1]];
      ll primeSq=prime*prime;
      for(int k=0;k<sz(vals)&&
        vals[k]>=primeSq;++k){
        int subId=getId(vals[k]/prime);
        cnt[k]-=cnt[subId]-preCnt;
        ll diff=sum[subId]-preSum;
        sum[k]=
          (sum[k]-(__int128)prime*diff)%mod;
        if(sum[k]<0)sum[k]+=mod;}}
  return{cnt[0],sum[0]};}

// Exact sum_{1..n} tau(i) in O(sqrt n).
ll sumTau(ll n){
  ll root=sqrtl(n),res=0;
  for(ll i=1;i<=root;++i)res+=n/i;
  return 2*res-root*root;}

// sum_{1..n} sigma_1(i) % mod in O(sqrt n).
ll sumSigma(ll n,ll mod=MOD){
  ll res=0;
  for(ll l=1,r;l<=n;l=r+1){
    ll quot=n/l;
    r=n/quot;
    ll segSum=(__int128)(r-l+1)*(l+r)/2%mod;
    res=(res+(__int128)(quot%mod)*segSum)%mod;}
  return res;}
