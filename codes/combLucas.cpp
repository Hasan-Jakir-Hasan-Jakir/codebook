// Binomial Coefficients & Lucas Theorem.
// Comb: O(n+log m) init, O(1) (n! coprime m).
// lucas: O(log_p n) w/ Comb, or runtime prime.
struct Comb {
  ll mod = MOD;
  vll fac, ifac, invN;

  Comb(int n = 0, ll mod = MOD):mod(mod) {init(n);}

  void init(int n) {
    fac.assign(n + 1, 1 % mod);
    ifac = fac;
    invN.assign(n + 1, 0);
    for (int i = 1; i <= n; ++i)
      fac[i] = mul(fac[i - 1], i, mod);
    ifac[n] = inv(fac[n], mod);
    for (int i = n - 1; i >= 0; --i)
      ifac[i] = mul(ifac[i + 1], i + 1, mod);
    for (int i = 1; i <= n; ++i)
      invN[i] = mul(fac[i - 1], ifac[i], mod);}

  ll nCr(int n, int r)const {
    if (r<0 || r>n)return 0;
    return mul(fac[n], mul(ifac[r], ifac[n - r], mod), mod);}

  ll nPr(int n, int r)const {
    if (r<0 || r>n)return 0;
    return mul(fac[n], ifac[n - r], mod);}

  ll starsBars(int n, int k)const {
    if (!n && !k)return 1 % mod;
    return n <= 0 || k<0?0:nCr(n + k - 1, k);}

  ll lucas(ll n, ll r)const {
    if (r<0 || r>n)return 0;
    ll res = 1 % mod;
    for (; n || r; n /= mod, r /= mod)
      res = mul(res, nCr(n % mod, r % mod), mod);
    return res;}};

ll lucas(ll n, ll r, ll mod) {
  if (r<0 || r>n)return 0;
  ll res = 1 % mod;
  for (; n || r; n /= mod, r /= mod) {
    ll curN = n % mod, curR = r % mod;
    if (curR>curN)return 0;
    curR = min(curR, curN - curR);
    ll num = 1, den = 1;
    for (ll i = 0; i<curR; ++i)
      num = mul(num, curN - i, mod),
        den = mul(den, i + 1, mod);
    res = mul(res, mul(num, inv(den, mod), mod), mod);}
  return res;}
