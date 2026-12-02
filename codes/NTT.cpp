// Number Theoretic Transform & poly mul.
// O(n log n) time, O(n) space; n=2^k|(mod-1).
constexpr ll NTT_MOD = 998244353, NTT_G = 3;

void ntt(vll & a, bool invert = 0, ll mod = NTT_MOD,
  ll g = NTT_G) {
  int n = sz(a);
  for (int i = 1, j = 0; i<n; ++i) {
    int bit = n / 2;
    for (; j & bit; bit /= 2)j ^= bit;
    j ^= bit;
    if (i<j)swap(a[i], a[j]);}
  for (int len = 2; len <= n; len *= 2) {
    ll wStep = pw(g, (mod - 1) / len, mod);
    if (invert)wStep = inv(wStep, mod);
    for (int i = 0; i<n; i += len) {
      ll w = 1;
      for (int j = 0; j<len / 2; ++j) {
        ll u = a[i + j];
        ll v = mul(a[i + j + len / 2], w, mod);
        a[i + j] = add(u, v, mod);
        a[i + j + len / 2] = sub(u, v, mod);
        w = mul(w, wStep, mod);}}}
  if (invert) {
    ll invN = inv(n, mod);
    for (ll & x:a)x = mul(x, invN, mod);}}

vll polyMul(vll a, vll b, ll mod = NTT_MOD, ll g = NTT_G) {
  if (a.empty() || b.empty())return{};
  int m = sz(a) + sz(b) - 1, n = 1;
  while (n<m)n *= 2;
  a.resize(n);
  b.resize(n);
  ntt(a, 0, mod, g);
  ntt(b, 0, mod, g);
  for (int i = 0; i<n; ++i)a[i] = mul(a[i], b[i], mod);
  ntt(a, 1, mod, g);
  a.resize(m);
  return a;}
