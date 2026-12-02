// Dirichlet prefix, Lucy prime sum, tau/sigma.
// Use lim~n^(2/3) in Sieve for O(n^(2/3)) Du.
struct DirichletPhiMu {
  int lim;
  vll prefMu, prefPhi;
  unordered_map<ll, ll>memoMu, memoPhi;

  DirichletPhiMu(const Sieve & sieve):lim(sieve.n),
    prefMu(lim + 1), prefPhi(lim + 1) {
    for (int i = 1; i <= lim; ++i) {
      prefMu[i] = prefMu[i - 1] + sieve.mu[i];
      prefPhi[i] = (prefPhi[i - 1] + sieve.phi[i]) % MOD;}}

  ll sumMu(ll n) {
    if (n <= lim)return prefMu[n];
    if (auto it = memoMu.find(n);it != memoMu.end())
      return it->second;
    ll res = 1;
    for (ll l = 2, r; l <= n; l = r + 1) {
      r = n / (n / l);
      res -= (r - l + 1) * sumMu(n / l);}
    return memoMu[n] = res;}

  ll sumPhi(ll n) {
    if (n <= lim)return prefPhi[n];
    if (auto it = memoPhi.find(n);it != memoPhi.end())
      return it->second;
    ll res = (__int128)n * (n + 1) / 2 % MOD;
    for (ll l = 2, r; l <= n; l = r + 1) {
      r = n / (n / l);
      res = (res - (r - l + 1) % MOD * sumPhi(n / l)) % MOD;}
    return memoPhi[n] = res<0?res + MOD:res;}};
// Lucy: {pi(n), sum_{p<=n} p % mod}.
// O(n^(3/4)/log n) time, O(sqrt n) space.

pll primeSum(ll n, ll mod = MOD) {
  if (n<2)return{0, 0};
  ll root = sqrtl(n);
  vll vals, cnt, sum;
  vi loId(root + 1), hiId(root + 1);
  auto getId = [ & ](ll val) {
    return val <= root?loId[val]:hiId[n / val];};
  for (ll l = 1, val; l <= n; l = n / val + 1) {
    val = n / l;
    (val <= root?loId[val]:hiId[n / val]) = sz(vals);
    vals.push_back(val);
    cnt.push_back(val - 1);
    sum.push_back(((__int128)val * (val + 1) / 2 - 1) % mod);}
  for (ll prime = 2; prime <= root; ++prime)
    if (cnt[loId[prime]] != cnt[loId[prime - 1]]) {
      ll preCnt = cnt[loId[prime - 1]];
      ll preSum = sum[loId[prime - 1]];
      ll primeSq = prime * prime;
      for (int k = 0; k<sz(vals) && vals[k] >= primeSq; ++k) {
        int subId = getId(vals[k] / prime);
        cnt[k] -= cnt[subId] - preCnt;
        ll diff = sum[subId] - preSum;
        sum[k] = (sum[k] - (__int128)prime * diff) % mod;
        if (sum[k]<0)sum[k] += mod;}}
  return{cnt[0], sum[0]};}
// Exact sum_{1..n} tau(i) in O(sqrt n).

ll sumTau(ll n) {
  ll root = sqrtl(n), res = 0;
  for (ll i = 1; i <= root; ++i)res += n / i;
  return 2 * res - root * root;}
// sum_{1..n} sigma_1(i) % mod in O(sqrt n).

ll sumSigma(ll n, ll mod = MOD) {
  ll res = 0;
  for (ll l = 1, r; l <= n; l = r + 1) {
    ll quot = n / l;
    r = n / quot;
    ll segSum = (__int128)(r - l + 1) * (l + r) / 2 % mod;
    res = (res + (__int128)(quot % mod) * segSum) % mod;}
  return res;}
