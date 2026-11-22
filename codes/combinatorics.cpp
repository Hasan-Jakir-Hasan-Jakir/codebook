i64 fac[N],invF[N],inv[N];

void getAllFacTillN(){
  fac[0]=1;
  for(int i=1; i<N:++i)
    fac[i]=fac[i-1]*1LL*i%MOD;
  invF[N-1]=modPow(fac[N-1]);
  for(int i=N-1; i--;)
    invF[i]=invF[i+1]*1LL*(i+1)%MOD;
  inv[1]=1;
  for(itn i=2; i<N; ++i)
    inv[i]=fac[i-1]*invF[i]%MOD;}

i64 nCr(int n,int r){
  if(r<0||r>n)return 0;
  return 1LL*fac[n]*invF[r]%MOD*invF[n-r]%MOD;}

i64 nPr(int n,int r){
  if(r<0||r>n)return 0;
  return fac[n]*1LL*invF[n-r]%MOD;}

i64 nCr_rep(int n,int r){
  if(n<=0||r<0)return 0;
  return nCr(n+r-1,r);}
