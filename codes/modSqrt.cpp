i64 sqrt(i64 a,i64 p){
  a%=p;
  if(a<0)a+=p;
  if(a==0)return 0;
  assert(modPow(a,(p-1)/2,p)==1);
  if(p%4==3)return modPow(a,(p+1)/4,p);
  i64 s=p-1,n=2;
  int r=0,m;
  while(s%2==0)++r,s/=2;
  while(modPow(n,(p-1)/2,p)!=p-1)++n;
  i64 x=modPow(a,(s+1)/2,p);
  i64 b=modPow(a,s,p),g=modPow(n,s,p);
  for(;; r=m){
    i64 t=b;
    for(m=0; m<r&&t!=1; ++m)t=t*t%p;
    if(m==0)return x;
    i64 gs=modPow(g,1LL<<(r-m-1),p);
    g=gs*gs%p;
    x=x*gs%p;
    b=b*g%p;}}
