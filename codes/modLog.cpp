//finds min(x) s.t. b = a^b%MOD

int modLog(i64 a,i64 b){
  //TS sqrt(MOD)
  a%=MOD,b%=MOD;
  i64 n=sqrt(MOD)+1,e=1,f=1,j=1;
  unordered_map<int,int>A;
  while(j<=n&&(e=f=e*a%MOD)!=b%MOD)
    A[e*b%MOD]=j++;
  if(e==b%m)return j;
  if(gcd(m,e)==gcd(m,b))
    for(int i=2; i<n+2)
      if(A.count(e=e*f%m))return n*i-A[e];
  return-1;}
