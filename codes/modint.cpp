// Modular arithmetic (inputs in [0, m)).
// O(1) ops, O(log e) pw, O(log m) extgcd inv.

ll norm(ll x, ll m = MOD) {
  x %= m;
  return x<0?x + m:x;}

ll add(ll a, ll b, ll m = MOD) {
  a += b;
  return a >= m?a - m:a;}

ll sub(ll a, ll b, ll m = MOD) {
  a -= b;
  return a<0?a + m:a;}

ll mul(ll a, ll b, ll m = MOD) {return __int128(a) * b % m;}

ll pw(ll a, ll e, ll m = MOD) {
  a = norm(a, m);
  ll res = 1 % m;
  for (; e>0; e >>= 1, a = mul(a, a, m))
    if (e & 1)res = mul(res, a, m);
  return res;}

ll inv(ll a, ll m = MOD) {
  ll b = m, x = 1, y = 0;
  a = norm(a, m);
  while (b) {
    ll q = a / b;
    a -= q * b;
    swap(a, b);
    x -= q * y;
    swap(x, y);}
  return norm(x, m);}
