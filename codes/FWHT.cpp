// Requires: modint.cpp
template <int M = MOD>
void fwht_xor(vector<ModInt<M>>& a, bool inv = false) {
  int n = static_cast<int>(a.size());
  for (int len = 1; len < n; len <<= 1) {
    for (int i = 0; i < n; i += len << 1) {
      for (int j = 0; j < len; ++j) {
        auto u = a[i + j], v = a[i + j + len];
        a[i + j] = u + v;
        a[i + j + len] = u - v;
      }
    }
  }
  if (inv) {
    ModInt<M> inv_n = ModInt<M>(n).inv();
    for (auto& x : a) x *= inv_n;
  }
}

template <int M = MOD>
void fwht_and(vector<ModInt<M>>& a, bool inv = false) {
  int n = static_cast<int>(a.size());
  for (int len = 1; len < n; len <<= 1) {
    for (int i = 0; i < n; i += len << 1) {
      for (int j = 0; j < len; ++j) {
        auto u = a[i + j], v = a[i + j + len];
        if (!inv) a[i + j] = u + v;
        else a[i + j] = u - v;
      }
    }
  }
}

template <int M = MOD>
void fwht_or(vector<ModInt<M>>& a, bool inv = false) {
  int n = static_cast<int>(a.size());
  for (int len = 1; len < n; len <<= 1) {
    for (int i = 0; i < n; i += len << 1) {
      for (int j = 0; j < len; ++j) {
        auto u = a[i + j], v = a[i + j + len];
        if (!inv) a[i + j + len] = u + v;
        else a[i + j + len] = v - u;
      }
    }
  }
}

template <int M = MOD>
vector<ModInt<M>> conv_xor(vector<ModInt<M>> a, vector<ModInt<M>> b) {
  if (a.empty() || b.empty()) return {};
  int n = 1;
  while (n < static_cast<int>(max(a.size(), b.size()))) n <<= 1;
  a.resize(n);
  b.resize(n);
  fwht_xor(a, false);
  fwht_xor(b, false);
  for (int i = 0; i < n; ++i) a[i] *= b[i];
  fwht_xor(a, true);
  return a;
}

template <int M = MOD>
vector<ModInt<M>> conv_and(vector<ModInt<M>> a, vector<ModInt<M>> b) {
  if (a.empty() || b.empty()) return {};
  int n = 1;
  while (n < static_cast<int>(max(a.size(), b.size()))) n <<= 1;
  a.resize(n);
  b.resize(n);
  fwht_and(a, false);
  fwht_and(b, false);
  for (int i = 0; i < n; ++i) a[i] *= b[i];
  fwht_and(a, true);
  return a;
}

template <int M = MOD>
vector<ModInt<M>> conv_or(vector<ModInt<M>> a, vector<ModInt<M>> b) {
  if (a.empty() || b.empty()) return {};
  int n = 1;
  while (n < static_cast<int>(max(a.size(), b.size()))) n <<= 1;
  a.resize(n);
  b.resize(n);
  fwht_or(a, false);
  fwht_or(b, false);
  for (int i = 0; i < n; ++i) a[i] *= b[i];
  fwht_or(a, true);
  return a;
}
