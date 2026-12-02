// Arbitrary-mod poly mul & pow via 3-NTT CRT.
// Mul: O(n log n), Pow: O(lim log lim log e).
// Max n <= 2^23; exact if res < 7.8e25.

vll convMod(vll a, vll b, ll mod) {
  if (a.empty() || b.empty())return{};
  for (ll & x:a)x = norm(x, mod);
  for (ll & x:b)x = norm(x, mod);
  constexpr ll M1 = 998244353, M2 = 167772161, M3 = 469762049;
  auto mulMod = [ & ](ll p) {
    vll x(sz(a)), y(sz(b));
    for (int i = 0; i<sz(a); ++i)x[i] = a[i] % p;
    for (int i = 0; i<sz(b); ++i)y[i] = b[i] % p;
    return polyMul(move(x), move(y), p, 3);};
  auto c1 = mulMod(M1);
  auto c2 = mulMod(M2);
  auto c3 = mulMod(M3);
  ll inv12 = inv(M1, M2);
  ll inv123 = inv(mul(M1, M2, M3), M3);
  ll mod12 = mul(M1, M2, mod);
  int len = sz(c1);
  vll res(len);
  // Garner CRT: x = r1 + k1*M1 + k2*M1*M2.
  for (int i = 0; i<len; ++i) {
    ll r1 = c1[i], r2 = c2[i], r3 = c3[i];
    ll k1 = mul(sub(r2, r1 % M2, M2), inv12, M2);
    ll x12 = r1 + k1 * M1;
    ll k2 = mul(sub(r3, x12 % M3, M3), inv123, M3);
    res[i] = add(x12 % mod, mul(k2, mod12, mod), mod);}
  return res;}

vll polyPowMod(vll a, ll e, int lim, ll mod) {
  if (lim <= 0)return{};
  vll res{1 % mod};
  if (sz(a)>lim)a.resize(lim);
  while (e>0) {
    if (e & 1) {
      res = convMod(res, a, mod);
      if (sz(res)>lim)res.resize(lim);}
    e >>= 1;
    if (e>0) {
      a = convMod(a, a, mod);
      if (sz(a)>lim)a.resize(lim);}}
  return res;}
