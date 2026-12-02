// Fast Walsh-Hadamard & subset convolution.
// FWHT O(n log n); subsetConv O(n log^2 n).
// |a|=2^k; XOR invert needs gcd(n,mod)==1.

void fwhtXor(vll & a, bool invert = 0, ll mod = MOD) {
  int n = sz(a);
  for (int len = 1; len<n; len *= 2)
    for (int i = 0; i<n; i += len * 2)
      for (int j = 0; j<len; ++j) {
        ll x = a[i + j], y = a[i + j + len];
        a[i + j] = add(x, y, mod);
        a[i + j + len] = sub(x, y, mod);}
  if (invert) {
    ll invN = inv(n, mod);
    for (ll & x:a)x = mul(x, invN, mod);}}

void fwhtAnd(vll & a, bool invert = 0, ll mod = MOD) {
  int n = sz(a);
  for (int len = 1; len<n; len *= 2)
    for (int i = 0; i<n; i += len * 2)
      for (int j = 0; j<len; ++j) {
        ll x = a[i + j], y = a[i + j + len];
        a[i + j] = invert?sub(x, y, mod):add(x, y, mod);}}

void fwhtOr(vll & a, bool invert = 0, ll mod = MOD) {
  int n = sz(a);
  for (int len = 1; len<n; len *= 2)
    for (int i = 0; i<n; i += len * 2)
      for (int j = 0; j<len; ++j) {
        ll x = a[i + j], y = a[i + j + len];
        a[i + j + len] = invert?sub(y, x, mod):add(x, y,
          mod);}}
// AND/OR: swap fwhtXor for fwhtAnd/fwhtOr.

vll convXor(vll a, vll b, ll mod = MOD) {
  if (a.empty() || b.empty())return{};
  int n = 1;
  while (n<max(sz(a), sz(b)))n *= 2;
  a.resize(n);
  b.resize(n);
  fwhtXor(a, 0, mod);
  fwhtXor(b, 0, mod);
  for (int i = 0; i<n; ++i)a[i] = mul(a[i], b[i], mod);
  fwhtXor(a, 1, mod);
  return a;}
// c[s] = sum_{t sub s} a[t]*b[s^t]; pads 2^k.

vll subsetConv(const vll & a, const vll & b, ll mod = MOD) {
  if (a.empty() || b.empty())return{};
  int n = 1, bits = 0;
  while (n<max(sz(a), sz(b)))n *= 2, ++bits;
  vvll hatA(bits + 1, vll(n)), hatB = hatA, hatC = hatA;
  for (int i = 0; i<sz(a); ++i)
    hatA[__builtin_popcount(i)][i] = a[i];
  for (int i = 0; i<sz(b); ++i)
    hatB[__builtin_popcount(i)][i] = b[i];
  for (int k = 0; k <= bits; ++k)
    fwhtOr(hatA[k], 0, mod), fwhtOr(hatB[k], 0, mod);
  for (int k = 0; k <= bits; ++k) {
    for (int j = 0; j <= k; ++j)
      for (int i = 0; i<n; ++i)
        hatC[k][i] = add(hatC[k][i],
          mul(hatA[j][i], hatB[k - j][i], mod), mod);
    fwhtOr(hatC[k], 1, mod);}
  vll res(n);
  for (int i = 0; i<n; ++i)
    res[i] = hatC[__builtin_popcount(i)][i];
  return res;}
