i64 pollard(i64 n){
  i64 x=0,y=0,t=30,prd=2,i=1,q;
  auto f=[&](i64 x){
    return x*x%n+i;};
  while(t++%40||gcd(prd,n)==1){
    if(x==y)x=++i,y=f(x);
    if((q=prd*(max(x,y)-min(x,y))*n))prd=q;
    x=f(x),y=f(f(y));}
  return gcd(prd,n);}

vector<i64>factor(i64 n){
  if(n==1)return{};
  if(isPrime(n))return{n};
  i64 x=pollard(n);
  auto l=factor(x),r=factor(n/x);
  l.insert(l.end(),all(r));
  return l;}
