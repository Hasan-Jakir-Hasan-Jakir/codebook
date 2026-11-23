// Requires: modint.cpp
constexpr int NTT_MOD = 998244353;
constexpr int NTT_G = 3;
using NttMint = ModInt<NTT_MOD>;

template <int M = NTT_MOD, int G = NTT_G>
void ntt(vector<ModInt<M>>& a, bool inv = false) {
  using Z = ModInt<M>;
  int n = static_cast<int>(a.size());
  for (int i = 1, j = 0; i < n; ++i) {
    int bit = n >> 1;
    for (; j & bit; bit >>= 1) j ^= bit;
    j ^= bit;
    if (i < j) swap(a[i], a[j]);
  }
  for (int len = 2; len <= n; len <<= 1) {
    Z wlen = Z(G).pow((M - 1) / len);
    if (inv) wlen = wlen.inv();
    for (int i = 0; i < n; i += len) {
      Z w = 1;
      int half = len >> 1;
      for (int j = 0; j < half; ++j) {
        Z u = a[i + j], v = a[i + j + half] * w;
        a[i + j] = u + v;
        a[i + j + half] = u - v;
        w *= wlen;
      }
    }
  }
  if (inv) {
    Z inv_n = Z(n).inv();
    for (Z& x : a) x *= inv_n;
  }
}

template <int M = NTT_MOD, int G = NTT_G>
vector<ModInt<M>> poly_mul(vector<ModInt<M>> a, vector<ModInt<M>> b) {
  if (a.empty() || b.empty()) return {};
  int need = static_cast<int>(a.size() + b.size()) - 1;
  int n = 1;
  while (n < need) n <<= 1;
  a.resize(n);
  b.resize(n);
  ntt<M, G>(a, false);
  ntt<M, G>(b, false);
  for (int i = 0; i < n; ++i) a[i] *= b[i];
  ntt<M, G>(a, true);
  a.resize(need);
  return a;
}

inline v64 poly_mul_mod(const v64& a, const v64& b, i64 mod) {
  if (a.empty() || b.empty()) return {};
  static constexpr int M1 = 998244353, M2 = 167772161, M3 = 469762049;
  auto conv = [&](auto tag) {
    constexpr int P = decltype(tag)::value;
    vector<ModInt<P>> fa(a.size()), fb(b.size());
    for (size_t i = 0; i < a.size(); ++i) fa[i] = a[i];
    for (size_t i = 0; i < b.size(); ++i) fb[i] = b[i];
    return poly_mul<P, 3>(move(fa), move(fb));
  };
  auto c1 = conv(integral_constant<int, M1>{});
  auto c2 = conv(integral_constant<int, M2>{});
  auto c3 = conv(integral_constant<int, M3>{});
  static const i64 inv12 = ModInt<M2>(M1).inv().val();
  static const i64 inv12_3 = (ModInt<M3>(M1) * M2).inv().val();
  i64 m12_mod = static_cast<i64>(__int128_t(M1 % mod) * (M2 % mod) % mod);
  v64 res(c1.size());
  for (size_t i = 0; i < c1.size(); ++i) {
    i64 r1 = c1[i].val(), r2 = c2[i].val(), r3 = c3[i].val();
    i64 k1 = (r2 - r1 % M2 + M2) % M2 * inv12 % M2;
    i64 x12 = r1 + k1 * M1;
    i64 k2 = (r3 - x12 % M3 + M3) % M3 * inv12_3 % M3;
    res[i] = static_cast<i64>(
        (x12 % mod + __int128_t(k2) * m12_mod) % mod);
  }
  return res;
}
