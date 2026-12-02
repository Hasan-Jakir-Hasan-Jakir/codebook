// Formal power series mod (NTT_MOD, x^n).
// Ops O(n log n) time; inv a[0]!=0,
// log a[0]==1, exp a[0]==0, divmod b!=0.
using Poly = vll;

void trim(Poly & a) {
  while (sz(a) && !a.back())a.pop_back();}

Poly add(Poly a, const Poly & b) {
  if (sz(a)<sz(b))a.resize(sz(b));
  for (int i = 0; i<sz(b); ++i)a[i] = add(a[i], b[i], NTT_MOD);
  return a;}

Poly sub(Poly a, const Poly & b) {
  if (sz(a)<sz(b))a.resize(sz(b));
  for (int i = 0; i<sz(b); ++i)a[i] = sub(a[i], b[i], NTT_MOD);
  return a;}

Poly deriv(const Poly & a) {
  if (sz(a) <= 1)return{};
  Poly res(sz(a) - 1);
  for (int i = 1; i<sz(a); ++i)
    res[i - 1] = mul(a[i], i, NTT_MOD);
  return res;}

Poly integ(const Poly & a) {
  Poly res(sz(a) + 1);
  ll mod = NTT_MOD;
  for (int i = 0; i<sz(a); ++i)
    res[i + 1] = mul(a[i], inv(ll(i + 1), mod), mod);
  return res;}

Poly inv(const Poly & a, int n) {
  if (n <= 0)return{};
  ll mod = NTT_MOD;
  Poly res{inv(a[0], mod)};
  for (int m = 1; m<n; m <<= 1) {
    int len = m<<1;
    Poly cur(begin(a), begin(a) + min(sz(a), len));
    cur = polyMul(cur, res);
    cur.resize(len);
    for (ll & val:cur)val = sub(0, val, mod);
    cur[0] = add(cur[0], 2, mod);
    res = polyMul(res, cur);
    res.resize(len);}
  res.resize(n);
  return res;}

pair<Poly, Poly>divmod(Poly a, Poly b) {
  trim(a);
  trim(b);
  if (sz(a)<sz(b))return{{}, a};
  int len = sz(a) - sz(b) + 1;
  Poly revA = a, revB = b;
  reverse(all(revA));
  reverse(all(revB));
  revA.resize(len);
  Poly quot = polyMul(revA, inv(revB, len));
  quot.resize(len);
  reverse(all(quot));
  Poly rem = sub(move(a), polyMul(b, quot));
  trim(quot);
  trim(rem);
  return{quot, rem};}

Poly log(const Poly & a, int n) {
  if (n <= 0)return{};
  Poly pref(begin(a), begin(a) + min(sz(a), n));
  Poly quot = polyMul(deriv(pref), inv(a, n));
  quot.resize(n - 1);
  return integ(quot);}

Poly exp(const Poly & a, int n) {
  if (n <= 0)return{};
  Poly res{1};
  ll mod = NTT_MOD;
  for (int m = 1; m<n; m <<= 1) {
    int len = m<<1;
    Poly ln = log(res, len), diff(len);
    diff[0] = 1;
    for (int i = 0; i<len; ++i)
      diff[i] = add(diff[i], sub(i<sz(a)?a[i]:0, ln[i], mod),
        mod);
    res = polyMul(res, diff);
    res.resize(len);}
  res.resize(n);
  return res;}

Poly pow(const Poly & a, ll e, int n) {
  if (n <= 0)return{};
  Poly res(n);
  if (e == 0) {
    res[0] = 1;
    return res;}
  int shift = 0;
  while (shift<sz(a) && !a[shift])++shift;
  if (shift == sz(a) || shift>(n - 1) / e)return res;
  int m = n - shift * e;
  ll mod = NTT_MOD;
  Poly cur(begin(a) + shift, begin(a) + min(sz(a), shift + m));
  ll c0 = cur[0], inv0 = inv(c0, mod), eMod = e % mod;
  for (ll & val:cur)val = mul(val, inv0, mod);
  cur = log(cur, m);
  for (ll & val:cur)val = mul(val, eMod, mod);
  cur = exp(cur, m);
  ll scale = pw(c0, e, mod);
  for (int i = 0; i<m; ++i)
    res[i + shift * e] = mul(cur[i], scale, mod);
  return res;}

ll sqrtMod(ll a) {
  ll mod = NTT_MOD;
  a = norm(a, mod);
  if (!a)return 0;
  if (pw(a, (mod - 1) / 2, mod) != 1)return - 1;
  ll odd = mod - 1;
  int ord = 0;
  while (!(odd & 1))odd >>= 1, ++ord;
  ll nonRes = 2;
  while (pw(nonRes, (mod - 1) / 2, mod) == 1)++nonRes;
  ll base = pw(nonRes, odd, mod), cur = pw(a, odd, mod);
  ll res = pw(a, (odd + 1) / 2, mod);
  while (cur != 1) {
    int i = 1;
    ll sq = mul(cur, cur, mod);
    while (sq != 1)sq = mul(sq, sq, mod), ++i;
    ll fac = pw(base, 1LL<<(ord - i - 1), mod);
    ord = i;
    base = mul(fac, fac, mod);
    cur = mul(cur, base, mod);
    res = mul(res, fac, mod);}
  return res;}

Poly sqrt(const Poly & a, int n) {
  if (n <= 0)return{};
  int shift = 0;
  while (shift<sz(a) && !a[shift])++shift;
  if (shift == sz(a) || shift >= n)return Poly(n);
  if (shift & 1)return{};
  ll root0 = sqrtMod(a[shift]);
  if (root0 == - 1)return{};
  Poly tail(begin(a) + shift, end(a));
  int need = n - shift / 2;
  Poly res{root0};
  ll mod = NTT_MOD;
  ll inv2 = inv(2LL, mod);
  for (int m = 1; m<need; m <<= 1) {
    int len = m<<1;
    Poly pref(begin(tail), begin(tail) + min(sz(tail), len));
    Poly quot = polyMul(pref, inv(res, len));
    quot.resize(len);
    res.resize(len);
    for (int i = 0; i<len; ++i)
      res[i] = mul(add(res[i], quot[i], mod), inv2, mod);}
  res.resize(need);
  Poly ans(shift / 2);
  ans.insert(end(ans), all(res));
  return ans;}
