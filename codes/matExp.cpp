// Matrix exponentiation & Kitamasa (mod MOD).
// pw: O(n^3 log e), kitamasa: O(k^2 log n).
struct Mat {
  int n;
  vvll d;

  Mat(int n = 0):n(n), d(n, vll(n, 0)) {}

  static Mat id(int n) {
    Mat res(n);
    for (int i = 0; i<n; ++i)res.d[i][i] = 1 % MOD;
    return res;}
  Mat pw(ll e)const;};

Mat mul(const Mat & a, const Mat & b) {
  int n = a.n;
  Mat res(n);
  for (int i = 0; i<n; ++i)
    for (int k = 0; k<n; ++k)
      if (a.d[i][k]) {
        ll v = a.d[i][k];
        for (int j = 0; j<n; ++j)
          res.d[i][j] = add(res.d[i][j], mul(v, b.d[k][j]));}
  return res;}

Mat Mat::pw(ll e)const {
  Mat res = id(n), base = * this;
  for (; e>0; e >>= 1, base = mul(base, base))
    if (e & 1)res = mul(res, base);
  return res;}
// a[m]=sum coef[i]*a[m-1-i] (m>=k).

ll kitamasa(const vll & coef, const vll & init, ll n) {
  int k = sz(coef);
  if (n<k)return init[n];
  if (k == 1)return mul(init[0], pw(coef[0], n));
  auto comb = [ & ](const vll & x, const vll & y) {
    vll prod(2 * k - 1, 0);
    for (int i = 0; i<k; ++i)
      for (int j = 0; j<k; ++j)
        prod[i + j] = add(prod[i + j], mul(x[i], y[j]));
    for (int i = 2 * k - 2; i >= k; --i)
      if (prod[i])
        for (int j = 0; j<k; ++j)
          prod[i - 1 - j] = add(prod[i - 1 - j],
            mul(prod[i], coef[j]));
    prod.resize(k);
    return prod;};
  vll res(k, 0), base(k, 0);
  res[0] = base[1] = 1;
  for (; n>0; n >>= 1, base = comb(base, base))
    if (n & 1)res = comb(res, base);
  ll ans = 0;
  for (int i = 0; i<k; ++i)
    ans = add(ans, mul(res[i], init[i]));
  return ans;}
