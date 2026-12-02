// Double rolling hash (mod 1e9+7 and 1e9+9).
// Build O(n), get O(1), lcp/cmp O(log n).
// Random bases in [256, MOD); [l, r) 0-idx.
struct Hash {
  static constexpr ll MOD1 = MOD, MOD2 = 1e9 + 9;

  static pll genBase() {
    mt19937_64 rng(
      chrono::steady_clock::now().time_since_epoch().count());
    auto rnd = [ & ]() {
      return uniform_int_distribution<ll>(256, MOD - 1)(rng);};
    return{rnd(), rnd()};}
  inline static const pll BASE = genBase();
  inline static vll pw1{1}, pw2{1};
  vll h1, h2;

  Hash(const string & s = "") {init(s);}
  // Precomputes prefix hashes; byte+1 avoids 0.

  void init(const string & s) {
    int n = sz(s);
    while (sz(pw1) <= n) {
      pw1.push_back(pw1.back() * BASE.first % MOD1);
      pw2.push_back(pw2.back() * BASE.second % MOD2);}
    h1.assign(n + 1, 0);
    h2.assign(n + 1, 0);
    for (int i = 0; i<n; ++i) {
      ll c = (unsigned char)s[i] + 1;
      h1[i + 1] = (h1[i] * BASE.first + c) % MOD1;
      h2[i + 1] = (h2[i] * BASE.second + c) % MOD2;}}
  // Hash of s[l..r) (0-indexed half-open).

  pll get(int l, int r)const {
    ll x1 = (h1[r] - h1[l] * pw1[r - l] % MOD1 + MOD1) % MOD1;
    ll x2 = (h2[r] - h2[l] * pw2[r - l] % MOD2 + MOD2) % MOD2;
    return{x1, x2};}
  int lcp(int i, int j)const;};

int lcp(const Hash & a, int i, const Hash & b, int j) {
  int lo = 0, hi = min(sz(a.h1) - 1 - i, sz(b.h1) - 1 - j);
  while (lo<hi) {
    int mid = (lo + hi + 1) / 2;
    if (a.get(i, i + mid) == b.get(j, j + mid))lo = mid;
    else hi = mid - 1;}
  return lo;}

int Hash::lcp(int i, int j)const {
  return::lcp(* this, i, * this, j);}
// Lex cmp a[l1..r1) vs b[l2..r2): -1,0,1.

int cmp(const Hash & a, const string & sa, int l1, int r1,
  const Hash & b, const string & sb, int l2, int r2) {
  int common = min({r1 - l1, r2 - l2, lcp(a, l1, b, l2)});
  if (common<r1 - l1 && common<r2 - l2)
    return uint8_t(sa[l1 + common])<uint8_t(sb[l2 + common])?
      - 1:1;
  return(r1 - l1<r2 - l2)? - 1:(r1 - l1>r2 - l2);}
