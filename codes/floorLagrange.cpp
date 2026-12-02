// Floor sum & consecutive Lagrange interp.
// O(log(m+|a|)) floorSum, O(n+log m) lagrange.
// sum_{i=0}^{n-1} floor((a*i+b)/m), n>=0, m>0.

ll floorSum(ll n, ll m, ll a, ll b) {
  __int128 sum = 0, curN = n, curM = m, curA = a, curB = b;
  while (curN>0) {
    if (curA<0 || curA >= curM) {
      __int128 quot = (curA<0?curA - curM + 1:curA) / curM;
      sum += curN * (curN - 1) / 2 * quot;
      curA -= quot * curM;}
    if (curB<0 || curB >= curM) {
      __int128 quot = (curB<0?curB - curM + 1:curB) / curM;
      sum += curN * quot;
      curB -= quot * curM;}
    __int128 yMax = curA * curN + curB;
    if (yMax<curM)break;
    curN = yMax / curM;
    curB = yMax % curM;
    swap(curM, curA);}
  return ll(sum);}
// Eval deg<n P(x) from P(0..n-1), prime m>=n.

ll lagrange(const vll & y, ll x, ll m = MOD) {
  int n = sz(y);
  if (x >= 0 && x<n)return norm(y[x], m);
  vll invFac(n, 1), pre(n, 1), suf(n, 1);
  ll fact = 1, xMod = norm(x, m);
  for (int i = 1; i<n; ++i) {
    fact = mul(fact, i, m);
    pre[i] = mul(pre[i - 1], sub(xMod, i - 1, m), m);}
  invFac[n - 1] = inv(fact, m);
  for (int i = n - 2; i >= 0; --i) {
    invFac[i] = mul(invFac[i + 1], i + 1, m);
    suf[i] = mul(suf[i + 1], sub(xMod, i + 1, m), m);}
  ll res = 0;
  for (int i = 0; i<n; ++i) {
    ll num = mul(pre[i], suf[i], m);
    num = mul(num, norm(y[i], m), m);
    ll invDen = mul(invFac[i], invFac[n - 1 - i], m);
    ll term = mul(num, invDen, m);
    res = ((n - 1 - i) & 1)?sub(res, term, m):add(res, term,
      m);}
  return res;}
