// Requires: NTT.cpp
inline v64 poly_mul_mod(const v64&a,const v64&b,
  i64 mod){
  if(a.empty()||b.empty())return{};
  int need=
    static_cast<int>(a.size()+b.size())-1;
  if(mod<=1)return v64(need,0);
  static constexpr int M1=998244353,
    M2=167772161,M3=469762049;
  auto conv=[&](auto tag){
    constexpr int P=decltype(tag)::value;
    vector<ModInt<P>>fa(a.size()),fb(b.size());
    for(size_t i=0; i<a.size(); ++i)
      fa[i]=(a[i]%mod+mod)%mod;
    for(size_t i=0; i<b.size(); ++i)
      fb[i]=(b[i]%mod+mod)%mod;
    return poly_mul<P,3>(move(fa),move(fb));};
  auto c1=conv(integral_constant<int,M1>{});
  auto c2=conv(integral_constant<int,M2>{});
  auto c3=conv(integral_constant<int,M3>{});
  static const i64 inv12=
    ModInt<M2>(M1).inv().val();
  static const i64 inv12_3=
    (ModInt<M3>(M1)*M2).inv().val();
  i64 m12_mod=static_cast<i64>(
    __int128_t(M1%mod)*(M2%mod)%mod);
  v64 res(need);
  for(int i=0; i<need; ++i){
    i64 r1=c1[i].val(),r2=c2[i].val(),
      r3=c3[i].val();
    i64 k1=(r2-r1%M2+M2)%M2*inv12%M2;
    i64 x12=r1+k1*M1;
    i64 k2=(r3-x12%M3+M3)%M3*inv12_3%M3;
    res[i]=static_cast<i64>(
      (x12%mod+__int128_t(k2)*m12_mod)%mod);}
  return res;}

inline v64 poly_pow_mod(v64 a,i64 e,int lim,
  i64 mod){
  v64 res{mod>1?1:0};
  if(lim<=0)return{};
  res.resize(min<int>(1,lim));
  if(static_cast<int>(a.size())>lim)
    a.resize(lim);
  while(e>0){
    if(e&1){
      res=poly_mul_mod(res,a,mod);
      if(static_cast<int>(res.size())>lim)
        res.resize(lim);}
    e>>=1;
    if(e>0){
      a=poly_mul_mod(a,a,mod);
      if(static_cast<int>(a.size())>lim)
        a.resize(lim);}}
  return res;}