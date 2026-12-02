// BSGS, Ext-BSGS, Tonelli-Shanks, Prim Root.
// O(sqrt m) BSGS, O(log^2 p) Tonelli-Shanks.
// tonelli & primRoot require prime p.

ll modPow(ll base, ll exp, ll mod) {
  if ((base %= mod)<0)base += mod;
  ll res = 1 % mod;
  for (; exp>0; exp >>= 1, base = (__int128)base * base % mod)
    if (exp & 1)res = (__int128)res * base % mod;
  return res;}
// Min x>=0: coef*base^x=rhs (mod mod); gcd=1.

ll bsgs(ll base, ll rhs, ll mod, ll coef = 1) {
  base = (base % mod + mod) % mod;
  rhs = (rhs % mod + mod) % mod;
  coef = (coef % mod + mod) % mod;
  if (mod == 1 || rhs == coef)return 0;
  ll block = sqrtl(mod) + 1, cur = rhs;
  unordered_map<ll, ll>baby;
  for (ll i = 0; i<block; ++i)
    baby[cur] = i, cur = (__int128)cur * base % mod;
  ll step = modPow(base, block, mod);
  cur = coef;
  for (ll i = 1; i <= block; ++i) {
    cur = (__int128)cur * step % mod;
    if (auto it = baby.find(cur);it != baby.end())
      return i * block - it->second;}
  return - 1;}
// Min x>=0: base^x=rhs (mod mod), any mod>=1.

ll exBsgs(ll base, ll rhs, ll mod) {
  base = (base % mod + mod) % mod;
  rhs = (rhs % mod + mod) % mod;
  if (mod == 1 || rhs == 1)return 0;
  ll coef = 1, add = 0, gcdVal;
  while ((gcdVal = gcd(base, mod))>1) {
    if (rhs == coef)return add;
    if (rhs % gcdVal)return - 1;
    rhs /= gcdVal;
    mod /= gcdVal;
    coef = (__int128)coef * (base / gcdVal) % mod;
    ++add;}
  ll res = bsgs(base, rhs, mod, coef);
  return res == - 1? - 1:res + add;}
// x with x^2=val (mod prime), or -1.

ll tonelli(ll val, ll prime) {
  if ((val %= prime)<0)val += prime;
  if (!val || prime == 2)return val;
  if (modPow(val, (prime - 1) / 2, prime) != 1)return - 1;
  if (prime % 4 == 3)return modPow(val, prime / 4 + 1, prime);
  ll odd = prime - 1, nonRes = 2;
  int exp2 = __builtin_ctzll(odd);
  odd >>= exp2;
  while (modPow(nonRes, (prime - 1) / 2, prime) != prime - 1)
    ++nonRes;
  ll gen = modPow(nonRes, odd, prime);
  ll err = modPow(val, odd, prime);
  ll res = modPow(val, (odd + 1) / 2, prime);
  while (err != 1) {
    int ord = 1;
    ll cur = (__int128)err * err % prime;
    while (cur != 1)cur = (__int128)cur * cur % prime, ++ord;
    ll fac = modPow(gen, 1LL<<(exp2 - ord - 1), prime);
    exp2 = ord;
    gen = (__int128)fac * fac % prime;
    err = (__int128)err * gen % prime;
    res = (__int128)res * fac % prime;}
  return res;}
// Min primitive root mod prime; O(sqrt p).

ll primRoot(ll prime) {
  if (prime == 2)return 1;
  ll phi = prime - 1, rem = phi;
  vll factors;
  for (ll fac = 2; fac <= rem / fac; ++fac)
    if (rem % fac == 0) {
      factors.push_back(fac);
      while (rem % fac == 0)rem /= fac;}
  if (rem>1)factors.push_back(rem);
  for (ll cand = 2; cand<prime; ++cand) {
    bool ok = 1;
    for (ll fac:factors)
      if (modPow(cand, phi / fac, prime) == 1) {
        ok = 0;
        break;}
    if (ok)return cand;}
  return - 1;}
