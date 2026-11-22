i64 divsum(i64 t,i64 c,i64 k,i64 m){
  i64 res=k/m*(t/2*(t-1|1))+c/m*t;
  k%=m,c%=m;
  if(!k)return res;
  i64 t2=(t*k+c)/m;
  return res+(t-1)*t2-divsum(t2,m-1-c,m,k);}

i64 modsum(i64 t,i64 c,i64 k){
  c=((c%MOD)+MOD)%MOD;
  k=((k%MOD)+MOD)%MOD;
  return t*c+k*sumsq(t)-MOD*divsum(t,c,k,MOD);}
