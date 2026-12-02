// XOR linear basis over GF(2) (BITS=62).
// add/can/maxXor O(BITS), kth/merge O(BITS^2).
// Expects 0 <= x < (1LL<<BITS).
struct XORBasis {
  static constexpr int BITS = 62;
  ll basis[BITS]{};
  int dim = 0;

  bool add(ll x) {
    for (int i = BITS - 1; i >= 0; --i)
      if ((x>>i) & 1) {
        if (!basis[i]) {
          basis[i] = x;
          ++dim;
          return 1;}
        x ^= basis[i];}
    return 0;}

  bool can(ll x)const {
    for (int i = BITS - 1; i >= 0; --i)
      if ((x>>i) & 1) {
        if (!basis[i])return 0;
        x ^= basis[i];}
    return 1;}
  // Min: flip > to <.

  ll maxXor(ll x = 0)const {
    for (int i = BITS - 1; i >= 0; --i)
      if (basis[i] && (x ^ basis[i])>x)x ^= basis[i];
    return x;}
  // 0-idx k-th XOR in span (-1 if OOB).

  ll kth(ll k, bool zero = 1)const {
    if (k<0 || k >= (1LL<<dim) - !zero)return - 1;
    if (!zero)++k;
    ll rref[BITS]{};
    vll vecs;
    for (int i = 0; i<BITS; ++i)
      if (basis[i]) {
        rref[i] = basis[i];
        for (int j = i - 1; j >= 0; --j)
          if (basis[j] && ((rref[i]>>j) & 1))
            rref[i] ^= rref[j];
        vecs.push_back(rref[i]);}
    ll ans = 0;
    for (int i = 0; i<dim; ++i)if ((k>>i) & 1)ans ^= vecs[i];
    return ans;}};

XORBasis merge(XORBasis a, const XORBasis & b) {
  for (ll x:b.basis)if (x)a.add(x);
  return a;}
