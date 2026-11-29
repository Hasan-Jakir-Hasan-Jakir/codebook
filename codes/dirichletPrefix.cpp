// Requires: sieveMobius.cpp
struct DirichletPrefix{
  int B=0;
  v64 pmu,pphi;
  unordered_map<i64,i64>mmu,mphi;

  explicit DirichletPrefix(
    const LinearSieve&sv){
    B=sv.n;
    pmu.assign(B+1,0);
    pphi.assign(B+1,0);
    for(int i=1; i<=B; ++i){
      pmu[i]=pmu[i-1]+sv.mu[i];
      pphi[i]=(pphi[i-1]+sv.phi[i])%MOD;}}
  // Exact Mertens function sum_{i=1..n} mu(i)

  i64 sum_mu(i64 n){
    if(n<=B)return pmu[n];
    auto it=mmu.find(n);
    if(it!=mmu.end())return it->second;
    i64 res=1;
    for(i64 l=2,r; l<=n; l=r+1){
      r=n/(n/l);
      res-=(r-l+1)*sum_mu(n/l);}
    return mmu[n]=res;}
  // sum_{i=1..n} phi(i) mod MOD

  i64 sum_phi(i64 n){
    if(n<=B)return pphi[n];
    auto it=mphi.find(n);
    if(it!=mphi.end())return it->second;
    static constexpr i64 INV2=(MOD+1)/2;
    i64 nm=n%MOD;
    i64 res=nm*(nm+1)%MOD*INV2%MOD;
    for(i64 l=2,r; l<=n; l=r+1){
      r=n/(n/l);
      i64 cnt=(r-l+1)%MOD;
      res=(res-cnt*sum_phi(n/l)%MOD+MOD)%MOD;}
    return mphi[n]=res;}};
// Generic Du's sieve: f * g = h (mod m),
// given prefix sum pf of f up to B, SG(n) =
// sum_{1..n} g, SH(n)=sum_{1..n} h, g1=g(1).

template<class SG,class SH>
inline i64 du_sieve(i64 n,const v64&pf,SG&&sg,
  SH&&sh,unordered_map<i64,i64>&mp,i64 g1=1,
  i64 mod=MOD){
  if(n<static_cast<i64>(pf.size()))return pf[n];
  auto it=mp.find(n);
  if(it!=mp.end())return it->second;
  i64 res=sh(n)%mod;
  for(i64 l=2,r; l<=n; l=r+1){
    r=n/(n/l);
    i64 dg=(sg(r)-sg(l-1))%mod;
    if(dg<0)dg+=mod;
    i64 sub=du_sieve(n/l,pf,sg,sh,mp,g1,mod);
    res=(res-dg*sub)%mod;}
  if(res<0)res+=mod;
  if(g1!=1){
    i64 a=g1%mod,e=mod-2,inv=1;
    while(e>0){
      if(e&1)inv=inv*a%mod;
      a=a*a%mod;
      e>>=1;}
    res=res*inv%mod;}
  return mp[n]=res;}
// Exact sum_{i=1..n} tau(i) in O(sqrt(n)).

inline i64 sum_tau(i64 n){
  i64 s=static_cast<i64>(sqrt((long double)n));
  while((s+1)*(s+1)<=n)++s;
  while(s*s>n)--s;
  i64 res=0;
  for(i64 i=1; i<=s; ++i)res+=n/i;
  return 2*res-s*s;}
// sum_{i=1..n} sigma_1(i) mod m in O(sqrt(n)).

inline i64 sum_sigma(i64 n,i64 m=MOD){
  i64 res=0;
  for(i64 l=1,r; l<=n; l=r+1){
    i64 q=n/l;
    r=n/q;
    i64 cnt=(r-l+1)%m;
    i64 s2=(l+r)%m;
    i64 tri=(cnt&1)?((s2>>1)*cnt%m):
      ((cnt>>1)*s2%m);
    res=(res+(q%m)*tri)%m;}
  return res;}
// F[k] = sum_{k|d} f[d] (1-idx, O(m loglog))

inline v64 multiple_zeta(v64 f,const vi&primes){
  int m=static_cast<int>(f.size())-1;
  for(int p:primes){
    if(p>m)break;
    for(int i=m/p; i>=1; --i)f[i]+=f[i*p];}
  return f;}

inline v64 multiple_mobius(v64 f,
  const vi&primes){
  int m=static_cast<int>(f.size())-1;
  for(int p:primes){
    if(p>m)break;
    for(int i=1; i*p<=m; ++i)f[i]-=f[i*p];}
  return f;}