// BigInt & Fraction (no ops); deps: [03, 60].
using i128 = __int128;
constexpr ll BASE = 1e9;
constexpr int DIGS = 9, KARA = 64, FFTC = 512;
struct bigInt {
  int s = 1;
  vll d;

  bigInt(ll x = 0) {
    if (x<0)s = - 1, x = - x;
    for (; x; x /= BASE)d.push_back(x % BASE);}

  bigInt(const string & str) {
    int i = 0, n = sz(str);
    while (i<n && str[i] <= ' ')++i;
    if (i<n && (str[i] == '-' || str[i] == '+'))
      s = (str[i++] == '-'? - 1:1);
    for (int j = n; j>i; j -= DIGS) {
      ll v = 0;
      for (int k = max(i, j - DIGS); k<j; ++k)
        v = v * 10 + (str[k] - '0');
      d.push_back(v);}
    trim();}

  void trim() {
    while (sz(d) && !d.back())d.pop_back();
    if (d.empty())s = 1;}

  bool isZero()const {return d.empty();}

  bigInt abs()const {
    bigInt r = * this;
    r.s = 1;
    return r;}

  bigInt neg()const {
    bigInt r = * this;
    if (!r.isZero())r.s = - r.s;
    return r;}

  void div2() {
    ll rem = 0;
    for (int i = sz(d) - 1; i >= 0; --i) {
      ll c = d[i] + rem * BASE;
      d[i] = c>>1, rem = c & 1;}
    trim();}

  string toString()const {
    if (isZero())return"0";
    string r = (s<0?"-":"") + to_string(d.back());
    for (int i = sz(d) - 2; i >= 0; --i) {
      string t = to_string(d[i]);
      r += string(DIGS - sz(t), '0') + t;}
    return r;}};

int bigCmpAbs(const bigInt & a, const bigInt & b) {
  if (sz(a.d) != sz(b.d))return sz(a.d)<sz(b.d)? - 1:1;
  for (int i = sz(a.d) - 1; i >= 0; --i)
    if (a.d[i] != b.d[i])return a.d[i]<b.d[i]? - 1:1;
  return 0;}

int bigCmp(const bigInt & a, const bigInt & b) {
  if (a.s != b.s)return a.s<b.s? - 1:1;
  return a.s * bigCmpAbs(a, b);}

bool bigEq(const bigInt & a, const bigInt & b) {
  return!bigCmp(a, b);}

bool bigLt(const bigInt & a, const bigInt & b) {
  return bigCmp(a, b)<0;}

bool bigLe(const bigInt & a, const bigInt & b) {
  return bigCmp(a, b) <= 0;}

bigInt bigAddAbs(const bigInt & a, const bigInt & b) {
  bigInt r;
  int n = max(sz(a.d), sz(b.d));
  r.d.resize(n);
  ll c = 0;
  for (int i = 0; i<n; ++i) {
    ll v = c + (i<sz(a.d)?a.d[i]:0) + (i<sz(b.d)?b.d[i]:0);
    r.d[i] = v >= BASE?(c = 1, v - BASE):(c = 0, v);}
  if (c)r.d.push_back(c);
  return r;}

bigInt bigSubAbs(const bigInt & a, const bigInt & b) {
  bigInt r;
  r.d.resize(sz(a.d));
  ll c = 0;
  for (int i = 0; i<sz(a.d); ++i) {
    ll v = a.d[i] - c - (i<sz(b.d)?b.d[i]:0);
    r.d[i] = v<0?(c = 1, v + BASE):(c = 0, v);}
  r.trim();
  return r;}

bigInt bigAdd(const bigInt & a, const bigInt & b) {
  if (a.s == b.s) {
    bigInt r = bigAddAbs(a, b);
    r.s = a.s;
    r.trim();
    return r;}
  int c = bigCmpAbs(a, b);
  if (!c)return bigInt(0);
  bigInt r = c>0?bigSubAbs(a, b):bigSubAbs(b, a);
  r.s = c>0?a.s:b.s;
  return r;}

bigInt bigSub(const bigInt & a, const bigInt & b) {
  return bigAdd(a, b.neg());}

bigInt bigMulSmall(const bigInt & a, ll k) {
  if (a.isZero() || !k)return bigInt(0);
  bigInt r;
  r.s = a.s * (k<0? - 1:1);
  if (k<0)k = - k;
  r.d.resize(sz(a.d));
  i128 c = 0;
  for (int i = 0; i<sz(a.d); ++i) {
    i128 v = i128(a.d[i]) * k + c;
    r.d[i] = ll(v % BASE), c = v / BASE;}
  for (; c; c /= BASE)r.d.push_back(ll(c % BASE));
  r.trim();
  return r;}

pair<bigInt, ll>bigDivModSmall(const bigInt & a, ll k) {
  bigInt q;
  q.s = a.s * (k<0? - 1:1);
  ll ak = k<0? - k:k;
  q.d.resize(sz(a.d));
  i128 rem = 0;
  for (int i = sz(a.d) - 1; i >= 0; --i) {
    i128 v = rem * BASE + a.d[i];
    q.d[i] = ll(v / ak), rem = v % ak;}
  q.trim();
  return{q, a.s * ll(rem)};}

vll mulBasicV(const vll & a, const vll & b) {
  vll c(sz(a) + sz(b));
  for (int i = 0; i<sz(a); ++i) {
    i128 cr = 0;
    for (int j = 0; j<sz(b) || cr; ++j) {
      i128 v = c[i + j] + cr + (j<sz(b)?i128(a[i]) * b[j]:0);
      c[i + j] = ll(v % BASE), cr = v / BASE;}}
  while (sz(c) && !c.back())c.pop_back();
  return c;}

vll karaV(const vll & a, const vll & b) {
  int n = sz(a), m = sz(b);
  if (min(n, m) <= KARA)return mulBasicV(a, b);
  int k = max(n, m) / 2;
  vll a0(begin(a), begin(a) + min(n, k));
  vll a1(begin(a) + min(n, k), end(a));
  vll b0(begin(b), begin(b) + min(m, k));
  vll b1(begin(b) + min(m, k), end(b));
  auto addV = [](const vll & x, const vll & y) {
    vll r(max(sz(x), sz(y)));
    ll c = 0;
    for (int i = 0; i<sz(r); ++i) {
      ll v = c + (i<sz(x)?x[i]:0) + (i<sz(y)?y[i]:0);
      r[i] = v >= BASE?(c = 1, v - BASE):(c = 0, v);}
    if (c)r.push_back(c);
    return r;};
  auto subV = [](vll & x, const vll & y) {
    ll c = 0;
    for (int i = 0; i<sz(x); ++i) {
      ll v = x[i] - c - (i<sz(y)?y[i]:0);
      x[i] = v<0?(c = 1, v + BASE):(c = 0, v);}
    while (sz(x) && !x.back())x.pop_back();};
  vll z0 = karaV(a0, b0), z2 = karaV(a1, b1);
  vll z1 = karaV(addV(a0, a1), addV(b0, b1));
  subV(z1, z0);
  subV(z1, z2);
  vll r(max({sz(z0), sz(z1) + k, sz(z2) + 2 * k}) + 1);
  for (int i = 0; i<sz(z0); ++i)r[i] += z0[i];
  for (int i = 0; i<sz(z1); ++i)r[i + k] += z1[i];
  for (int i = 0; i<sz(z2); ++i)r[i + 2 * k] += z2[i];
  ll c = 0;
  for (ll & x:r) {
    x += c;
    c = x / BASE;
    x %= BASE;}
  if (c)r.push_back(c);
  while (sz(r) && !r.back())r.pop_back();
  return r;}

bigInt bigMulBasic(const bigInt & a, const bigInt & b) {
  if (a.isZero() || b.isZero())return bigInt(0);
  bigInt r;
  r.s = a.s * b.s;
  r.d = mulBasicV(a.d, b.d);
  r.trim();
  return r;}

bigInt bigMulKara(const bigInt & a, const bigInt & b) {
  if (a.isZero() || b.isZero())return bigInt(0);
  bigInt r;
  r.s = a.s * b.s;
  r.d = karaV(a.d, b.d);
  r.trim();
  return r;}

bigInt bigMulFFT(const bigInt & a, const bigInt & b) {
  if (a.isZero() || b.isZero())return bigInt(0);
  constexpr ll B3 = 1000;
  int n = 1, tot = (sz(a.d) + sz(b.d)) * 3;
  while (n<tot)n <<= 1;
  vector<cd>fa(n), fb(n);
  auto pack = [ & ](const vll & d, vector<cd> & f) {
    for (int i = 0; i<sz(d); ++i) {
      ll v = d[i];
      f[3 * i] = v % B3, f[3 * i + 1] = v / B3 % B3,
        f[3 * i + 2] = v / (B3 * B3);}};
  pack(a.d, fa);
  pack(b.d, fb);
  fft(fa, 0);
  fft(fb, 0);
  for (int i = 0; i<n; ++i)fa[i] *= fb[i];
  fft(fa, 1);
  vll c(n);
  ll cr = 0;
  for (int i = 0; i<n; ++i) {
    ll v = llround(fa[i].real()) + cr;
    c[i] = v % B3, cr = v / B3;}
  bigInt r;
  r.s = a.s * b.s;
  r.d.resize((n + 2) / 3);
  for (int i = 0; i<sz(r.d); ++i)
    r.d[i] =
      (3 * i<n?c[3 * i]:0) + (3 * i + 1<n?c[3 * i + 1] * B3:
      0) + (3 * i + 2<n?c[3 * i + 2] * B3 * B3:0);
  r.trim();
  return r;}

bigInt bigMul(const bigInt & a, const bigInt & b) {
  int mn = min(sz(a.d), sz(b.d));
  if (mn <= KARA)return bigMulBasic(a, b);
  if (mn <= FFTC)return bigMulKara(a, b);
  return bigMulFFT(a, b);}

pair<bigInt,
  bigInt>bigDivMod(const bigInt & a, const bigInt & b) {
  int cmp = bigCmpAbs(a, b);
  if (cmp<0)return{bigInt(0), a};
  if (!cmp)return{bigInt(a.s * b.s), bigInt(0)};
  if (sz(b.d) == 1) {
    auto[q, rm] = bigDivModSmall(a, b.s * b.d[0]);
    return{q, bigInt(rm)};}
  ll sc = BASE / (b.d.back() + 1);
  bigInt x = bigMulSmall(a.abs(), sc);
  bigInt y = bigMulSmall(b.abs(), sc);
  int n = sz(x.d), m = sz(y.d);
  bigInt q, rm;
  q.d.assign(n, 0);
  ll yT = y.d.back();
  for (int i = n - 1; i >= 0; --i) {
    if (!rm.isZero() || x.d[i])
      rm.d.insert(begin(rm.d), x.d[i]);
    if (sz(rm.d)<m)continue;
    i128 rT =
      (sz(rm.d)>m?i128(rm.d[m]) * BASE:0) + rm.d[m - 1];
    ll e = ll(min<i128>(BASE - 1, rT / yT));
    rm = bigSub(rm, bigMulSmall(y, e));
    while (rm.s<0)rm = bigAdd(rm, y), --e;
    q.d[i] = e;}
  q.s = a.s * b.s;
  q.trim();
  rm = bigDivModSmall(rm, sc).first;
  rm.s = a.s;
  rm.trim();
  return{q, rm};}

bigInt bigDiv(const bigInt & a, const bigInt & b) {
  return bigDivMod(a, b).first;}

bigInt bigMod(const bigInt & a, const bigInt & b) {
  return bigDivMod(a, b).second;}

bigInt bigPow(bigInt b, ll e) {
  bigInt r(1);
  for (; e>0; e >>= 1) {
    if (e & 1)r = bigMul(r, b);
    if (e>1)b = bigMul(b, b);}
  return r;}

bigInt bigGcd(bigInt a, bigInt b) {
  a = a.abs();
  b = b.abs();
  while (!b.isZero()) {
    bigInt r = bigMod(a, b);
    a = move(b);
    b = move(r);}
  return a;}

bigInt bigLcm(const bigInt & a, const bigInt & b) {
  if (a.isZero() || b.isZero())return bigInt(0);
  return bigMul(bigDiv(a.abs(), bigGcd(a, b)), b.abs());}

bigInt bigSqrt(const bigInt & a) {
  if (a.isZero())return bigInt(0);
  bigInt x;
  x.d.assign((sz(a.d) + 1) / 2, 0);
  x.d.back() = BASE - 1;
  while (1) {
    bigInt y = bigAdd(x, bigDiv(a, x));
    y.div2();
    if (bigLe(x, y))return x;
    x = move(y);}}
struct Fraction {
  bigInt num, den;

  Fraction(ll n = 0, ll d = 1):num(n), den(d) {norm();}

  Fraction(bigInt n, bigInt d = bigInt(1)):num(move(n)),
    den(move(d)) {
    norm();}

  void norm() {
    if (den.s<0)num = num.neg(), den = den.neg();
    if (num.isZero()) {
      den = bigInt(1);
      return;}
    bigInt g = bigGcd(num, den);
    if (!bigEq(g, bigInt(1)))
      num = bigDiv(num, g), den = bigDiv(den, g);}

  bool isZero()const {return num.isZero();}

  Fraction neg()const {return{num.neg(), den};}

  Fraction abs()const {return{num.abs(), den};}

  Fraction inv()const {return{den, num};}

  string toString()const {
    return bigEq(den,
      bigInt(1))?num.toString():
      num.toString() + "/" + den.toString();}

  string decimal(int p)const {
    auto[q,
      r] = bigDivMod(bigMul(num.abs(), bigPow(bigInt(10), p)),
      den);
    if (bigLe(den, bigMulSmall(r, 2)))q = bigAdd(q, bigInt(1));
    string s = q.toString();
    string sg = (num.s<0 && !q.isZero()?"-":"");
    if (!p)return sg + s;
    if (sz(s) <= p)s = string(p - sz(s) + 1, '0') + s;
    s.insert(end(s) - p, '.');
    return sg + s;}};

int fracCmp(const Fraction & a, const Fraction & b) {
  return bigCmp(bigMul(a.num, b.den), bigMul(b.num, a.den));}

Fraction fracAdd(const Fraction & a, const Fraction & b) {
  return{bigAdd(bigMul(a.num, b.den), bigMul(b.num, a.den)),
    bigMul(a.den, b.den)};}

Fraction fracSub(const Fraction & a, const Fraction & b) {
  return fracAdd(a, b.neg());}

Fraction fracMul(const Fraction & a, const Fraction & b) {
  return{bigMul(a.num, b.num), bigMul(a.den, b.den)};}

Fraction fracDiv(const Fraction & a, const Fraction & b) {
  return fracMul(a, b.inv());}
