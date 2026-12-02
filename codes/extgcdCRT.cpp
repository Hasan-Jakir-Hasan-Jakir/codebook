// ExtGCD, linear Diophantine, and general CRT.
// O(log min(a,b)) / O(k log M), O(1) space.
// Uses __int128; needs m_i > 0, lcm < 2^63.
// {g,x,y} with a*x+b*y = g = gcd(|a|,|b|).

array<ll, 3>extgcd(ll a, ll b) {
  if (!b)return{abs(a), a<0? - 1:1, 0};
  auto[g, y, x] = extgcd(b, a % b);
  return{g, x, y - a / b * x};}
// a*x+b*y=c; x in [0,|b|/g) if b!=0.

bool diophantine(ll a, ll b, ll c, ll & x, ll & y, ll & g) {
  if (!a && !b)return g = x = y = 0, !c;
  auto[g0, xg, yg] = extgcd(a, b);
  if (c % (g = g0))return 0;
  if (!b)return x = c / a, y = 0, 1;
  ll step = abs(b / g);
  x = ((__int128)xg * (c / g) % step + step) % step;
  y = ((__int128)c - (__int128)a * x) / b;
  return 1;}
// x=r1(mod m1), x=r2(mod m2) -> {r,lcm}/{0,-1}.

pll crt(ll r1, ll m1, ll r2, ll m2) {
  if ((r1 %= m1)<0)r1 += m1;
  if ((r2 %= m2)<0)r2 += m2;
  auto[g, p, q] = extgcd(m1, m2);
  if (((__int128)r2 - r1) % g)return{0, - 1};
  __int128 lcm = (__int128)m1 / g * m2;
  __int128 k = ((__int128)r2 - r1) / g * p % (m2 / g);
  ll res = ((r1 + k * m1) % lcm + lcm) % lcm;
  return{res, ll(lcm)};}
// Solves x=r[i](mod m[i]); {0,1} if empty.

pll crtAll(const vll & r, const vll & m) {
  ll curR = 0, curM = 1;
  for (int i = 0; i<sz(r); ++i) {
    tie(curR, curM) = crt(curR, curM, r[i], m[i]);
    if (curM == - 1)return{0, - 1};}
  return{curR, curM};}
