// Unimodal ternary search & numeric helpers.
// Int ternary: O(log(r-l)) on [l, r]; real:
// fixed iters (default 100). All f unimodal.
// Argmin on [l, r] (inclusive); requires l<=r.

template<class F>
ll ts_min(ll l, ll r, F && f) {
  while (r - l>2) {
    ll m1 = l + (r - l) / 3, m2 = r - (r - l) / 3;
    if (f(m1)>f(m2))l = m1;else r = m2;}
  ll best = l;
  for (ll x = l + 1; x <= r; ++x)if (f(x)<f(best))best = x;
  return best;}
// Argmax on [l, r] (inclusive); requires l<=r.

template<class F>
ll ts_max(ll l, ll r, F && f) {
  while (r - l>2) {
    ll m1 = l + (r - l) / 3, m2 = r - (r - l) / 3;
    if (f(m1)<f(m2))l = m1;else r = m2;}
  ll best = l;
  for (ll x = l + 1; x <= r; ++x)if (f(x)>f(best))best = x;
  return best;}
// Approx argmin on [l, r] in O(iters).

template<class F>
double ts_min_real(double l, double r, F && f, int it = 100) {
  while (it--) {
    double m1 = l + (r - l) / 3, m2 = r - (r - l) / 3;
    if (f(m1)>f(m2))l = m1;else r = m2;}
  return 0.5 * (l + r);}
// Approx argmax on [l, r] in O(iters).

template<class F>
double ts_max_real(double l, double r, F && f, int it = 100) {
  while (it--) {
    double m1 = l + (r - l) / 3, m2 = r - (r - l) / 3;
    if (f(m1)<f(m2))l = m1;else r = m2;}
  return 0.5 * (l + r);}
// Clamped trig/sqrt to avoid NaN near +-1/0.

double safe_acos(double x) {return acos(clamp(x, - 1.0, 1.0));}

double safe_asin(double x) {return asin(clamp(x, - 1.0, 1.0));}

double safe_sqrt(double x) {return sqrt(max(0.0, x));}
// Non-negative remainder in [0, m) for m > 0.

ll safe_mod(ll a, ll m) {
  a %= m;
  return a<0?a + m:a;}
// Signed floor(a / b) for b != 0.

ll floor_div(ll a, ll b) {return a / b - ((a ^ b)<0 && a % b);}
// Signed ceil(a / b) for b != 0.

ll ceil_div(ll a, ll b) {
  return a / b + ((a ^ b) >= 0 && a % b);}
