constexpr int MOD=1e9+7; 
int modPow(i64 b, int e){ 
  int a=1;
  for(b%=MOD;e;e/=2, b=b*b%MOD) if(e&1)a=a*b%MOD; 
  return a;}