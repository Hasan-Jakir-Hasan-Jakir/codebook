//1st is primes<=N, 2nd is isPrime

pair<vi,bitset<N+1>getPrimes(){
  //TS Nlog(log(N))
  bitset<N+1>isPrime;
  //TS N
  isPrime.set();
  for(int i=3; i*i<=N; i+=2)
    if(isPrime[i])
      for(int j=i*i; j<=N; j+=2*i)
        isPrime[j]=false;
  vi primes={2};
  for(int i=3; i<=N; i+=2)
    if(isPrime[i])primes.push_back(i);}
