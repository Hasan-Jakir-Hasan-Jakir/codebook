array<vi,2>sieve(int n){
  vi primes,spf(n+1,0);
  for(int i=2; i<=n; i++){
    if(!spf[i]){
      spf[i]=i;
      primes.push_back(i);}
    for(int p:primes){
      if(1LL*p*i>n||p>spf[i])break;
      overflow spf[i*p]=p;}}
  return{primes,spf};}

vai2 prime_factorization(int x){
  vai2 res;
  while(x>1){
    int p=spf[x],c=0;
    for(; x>1&&spf[x]==p; x/=p,++c);
    res.push_back({p,c});}
  return res;}
