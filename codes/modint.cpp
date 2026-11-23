inline i64 mul_mod(i64 a, i64 b, i64 m) {
  i64 r = static_cast<i64>(__int128_t(a) * b % m);
  return r < 0 ? r + m : r;
}

inline i64 pow_mod(i64 a, i64 e, i64 m) {
  a %= m;
  if (a < 0) a += m;
  i64 r = 1 % m;
  while (e > 0) {
    if (e & 1) r = mul_mod(r, a, m);
    a = mul_mod(a, a, m);
    e >>= 1;
  }
  return r;
}

template <int M = MOD>
struct ModInt {
  int v = 0;

  ModInt() = default;
  ModInt(i64 x) {
    x %= M;
    if (x < 0) x += M;
    v = static_cast<int>(x);
  }

  static constexpr int mod() { return M; }
  int val() const { return v; }

  ModInt& operator+=(const ModInt& o) {
    v += o.v;
    if (v >= M) v -= M;
    return *this;
  }
  ModInt& operator-=(const ModInt& o) {
    v -= o.v;
    if (v < 0) v += M;
    return *this;
  }
  ModInt& operator*=(const ModInt& o) {
    v = static_cast<int>(i64(v) * o.v % M);
    return *this;
  }
  ModInt& operator/=(const ModInt& o) { return *this *= o.inv(); }

  ModInt operator+() const { return *this; }
  ModInt operator-() const { return ModInt(v ? M - v : 0); }
  friend ModInt operator+(ModInt a, const ModInt& b) { return a += b; }
  friend ModInt operator-(ModInt a, const ModInt& b) { return a -= b; }
  friend ModInt operator*(ModInt a, const ModInt& b) { return a *= b; }
  friend ModInt operator/(ModInt a, const ModInt& b) { return a /= b; }
  friend bool operator==(const ModInt& a, const ModInt& b) { return a.v == b.v; }
  friend bool operator!=(const ModInt& a, const ModInt& b) { return a.v != b.v; }

  ModInt pow(i64 e) const {
    ModInt res(1), b(*this);
    while (e > 0) {
      if (e & 1) res *= b;
      b *= b;
      e >>= 1;
    }
    return res;
  }

  ModInt inv() const {
    i64 a = v, b = M, x = 1, y = 0;
    while (b) {
      i64 q = a / b;
      a -= q * b;
      swap(a, b);
      x -= q * y;
      swap(x, y);
    }
    return ModInt(x);
  }

  friend istream& operator>>(istream& is, ModInt& x) {
    i64 t;
    is >> t;
    x = ModInt(t);
    return is;
  }
  friend ostream& operator<<(ostream& os, const ModInt& x) { return os << x.v; }
};

using Mint = ModInt<MOD>;

struct DynModInt {
  inline static int M = MOD;
  int v = 0;

  static void set_mod(int m) { M = m; }
  static int mod() { return M; }

  DynModInt() = default;
  DynModInt(i64 x) {
    x %= M;
    if (x < 0) x += M;
    v = static_cast<int>(x);
  }

  int val() const { return v; }

  DynModInt& operator+=(const DynModInt& o) {
    v += o.v;
    if (v >= M) v -= M;
    return *this;
  }
  DynModInt& operator-=(const DynModInt& o) {
    v -= o.v;
    if (v < 0) v += M;
    return *this;
  }
  DynModInt& operator*=(const DynModInt& o) {
    v = static_cast<int>(i64(v) * o.v % M);
    return *this;
  }
  DynModInt& operator/=(const DynModInt& o) { return *this *= o.inv(); }

  DynModInt operator-() const { return DynModInt(v ? M - v : 0); }
  friend DynModInt operator+(DynModInt a, const DynModInt& b) { return a += b; }
  friend DynModInt operator-(DynModInt a, const DynModInt& b) { return a -= b; }
  friend DynModInt operator*(DynModInt a, const DynModInt& b) { return a *= b; }
  friend DynModInt operator/(DynModInt a, const DynModInt& b) { return a /= b; }
  friend bool operator==(const DynModInt& a, const DynModInt& b) {
    return a.v == b.v;
  }
  friend bool operator!=(const DynModInt& a, const DynModInt& b) {
    return a.v != b.v;
  }

  DynModInt pow(i64 e) const {
    DynModInt res(1), b(*this);
    while (e > 0) {
      if (e & 1) res *= b;
      b *= b;
      e >>= 1;
    }
    return res;
  }

  DynModInt inv() const {
    i64 a = v, b = M, x = 1, y = 0;
    while (b) {
      i64 q = a / b;
      a -= q * b;
      swap(a, b);
      x -= q * y;
      swap(x, y);
    }
    return DynModInt(x);
  }
};
