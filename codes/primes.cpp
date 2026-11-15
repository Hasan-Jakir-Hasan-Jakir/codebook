// Odd-only bitset sieve: fills 0-idx primes in [2..N]
// TS:NloglogN, N; req: N >= 2, single call
constexpr int N = 1e6;
vector<int> primes;

void getPrimes() {
  bitset<N + 1> isPrime;
  isPrime.set();
  for (int i = 3; i * i <= N; i += 2)
    if (isPrime[i])
      for (int j = i * i; j <= N; j += 2 * i)
        isPrime[j] = false;
  primes.push_back(2);
  for (int i = 3; i <= N; i += 2)
    if (isPrime[i]) primes.push_back(i); }
