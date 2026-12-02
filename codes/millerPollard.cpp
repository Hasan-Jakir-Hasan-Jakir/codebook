// Deterministic Miller-Rabin & Pollard's Rho.
// O(log n) prime, ~O(n^(1/4)) factor, O(1) mem.
// Exact for all unsigned 64-bit integers.

ull mulMod(ull a, ull b, ull mod) {
  return(__uint128_t)a * b % mod;}

ull powMod(ull base, ull exp, ull mod) {
  ull res = 1 % mod;
  for (base %= mod; exp>0;
    exp >>= 1, base = mulMod(base, base, mod))
    if (exp & 1)res = mulMod(res, base, mod);
  return res;}

bool isPrime(ull n) {
  if (n<2 || n % 6 % 4 != 1)return(n | 1) == 3;
  ull bases[] = {2, 325, 9375, 28178, 450775, 9780504,
    1795265022};
  ull tz = __builtin_ctzll(n - 1), odd = n>>tz;
  for (ull base:bases) {
    ull cur = powMod(base % n, odd, n), rem = tz;
    while (cur != 1 && cur != n - 1 && base % n && rem--)
      cur = mulMod(cur, cur, n);
    if (cur != n - 1 && rem != tz)return 0;}
  return 1;}
// Non-trivial factor; composite n > 1 only.

ull rho(ull n) {
  if (n % 2 == 0)return 2;
  auto step = [n](ull x) {
    return mulMod(x, x, n) + 1;};
  ull x = 0, y = 0, cnt = 30, prod = 2, seed = 1, nxt;
  while (cnt++ % 40 || gcd(prod, n) == 1) {
    if (x == y)x = ++seed, y = step(x);
    if ((nxt = mulMod(prod, max(x, y) - min(x, y), n)))
      prod = nxt;
    x = step(x);
    y = step(step(y));}
  return gcd(prod, n);}
// Sorted prime factors with multiplicity.

vector<ull>factorize(ull n) {
  if (n<2)return{};
  if (isPrime(n))return{n};
  ull fac = rho(n);
  auto lhs = factorize(fac);
  auto rhs = factorize(n / fac);
  lhs.insert(lhs.end(), all(rhs));
  sort(all(lhs));
  return lhs;}
