// Returns {sols, x} where sols = 0 (none), 1 (unique), 2 (infinite).
inline pair<int, vd> gauss_double(vector<vd> a, vd b) {
  int n = static_cast<int>(a.size());
  if (n == 0) return {1, {}};
  int m = static_cast<int>(a[0].size());
  if (m == 0) {
    for (int i = 0; i < n; ++i)
      if (abs(b[i]) > 1e-9) return {0, {}};
    return {1, {}};
  }
  vi where(m, -1);
  int row = 0;
  for (int col = 0; col < m && row < n; ++col) {
    int sel = row;
    for (int i = row; i < n; ++i)
      if (abs(a[i][col]) > abs(a[sel][col])) sel = i;
    if (abs(a[sel][col]) < 1e-11) continue;
    swap(a[sel], a[row]);
    swap(b[sel], b[row]);
    where[col] = row;
    for (int i = 0; i < n; ++i) {
      if (i == row) continue;
      double c = a[i][col] / a[row][col];
      for (int j = col; j < m; ++j) a[i][j] -= c * a[row][j];
      b[i] -= c * b[row];
    }
    ++row;
  }
  vd x(m, 0.0);
  for (int i = 0; i < m; ++i)
    if (where[i] != -1) x[i] = b[where[i]] / a[where[i]][i];
  for (int i = 0; i < n; ++i) {
    double sum = 0;
    for (int j = 0; j < m; ++j) sum += a[i][j] * x[j];
    if (abs(sum - b[i]) > 1e-9) return {0, {}};
  }
  for (int i = 0; i < m; ++i)
    if (where[i] == -1) return {2, x};
  return {1, x};
}

inline double det_double(vector<vd> a) {
  int n = static_cast<int>(a.size());
  double det = 1.0;
  for (int i = 0; i < n; ++i) {
    int sel = i;
    for (int j = i + 1; j < n; ++j)
      if (abs(a[j][i]) > abs(a[sel][i])) sel = j;
    if (abs(a[sel][i]) < 1e-11) return 0.0;
    if (sel != i) {
      swap(a[i], a[sel]);
      det = -det;
    }
    det *= a[i][i];
    for (int j = i + 1; j < n; ++j) {
      double f = a[j][i] / a[i][i];
      for (int k = i; k < n; ++k) a[j][k] -= f * a[i][k];
    }
  }
  return det;
}

inline i64 gauss_pow(i64 a, i64 e, i64 mod) {
  i64 r = 1 % mod;
  a = (a % mod + mod) % mod;
  while (e > 0) {
    if (e & 1) r = static_cast<i64>(__int128_t(r) * a % mod);
    a = static_cast<i64>(__int128_t(a) * a % mod);
    e >>= 1;
  }
  return r;
}

// Returns {sols, x} mod prime `mod`: sols = 0 (none), 1 (unique), 2 (infinite).
inline pair<int, v64> gauss_mod(vv64 a, v64 b, i64 mod = MOD) {
  int n = static_cast<int>(a.size());
  if (n == 0) return {1, {}};
  int m = static_cast<int>(a[0].size());
  for (int i = 0; i < n; ++i) {
    b[i] = (b[i] % mod + mod) % mod;
    for (int j = 0; j < m; ++j) a[i][j] = (a[i][j] % mod + mod) % mod;
  }
  if (m == 0) {
    for (int i = 0; i < n; ++i)
      if (b[i] != 0) return {0, {}};
    return {1, {}};
  }
  vi where(m, -1);
  int row = 0;
  for (int col = 0; col < m && row < n; ++col) {
    int sel = -1;
    for (int i = row; i < n; ++i) {
      if (a[i][col] != 0) {
        sel = i;
        break;
      }
    }
    if (sel == -1) continue;
    swap(a[sel], a[row]);
    swap(b[sel], b[row]);
    where[col] = row;
    i64 inv = gauss_pow(a[row][col], mod - 2, mod);
    for (int i = 0; i < n; ++i) {
      if (i == row || a[i][col] == 0) continue;
      i64 c = static_cast<i64>(__int128_t(a[i][col]) * inv % mod);
      for (int j = col; j < m; ++j)
        a[i][j] = (a[i][j] - static_cast<i64>(__int128_t(c) * a[row][j] % mod) + mod) % mod;
      b[i] = (b[i] - static_cast<i64>(__int128_t(c) * b[row] % mod) + mod) % mod;
    }
    ++row;
  }
  v64 x(m, 0);
  for (int i = 0; i < m; ++i) {
    if (where[i] != -1) {
      x[i] = static_cast<i64>(__int128_t(b[where[i]]) *
                              gauss_pow(a[where[i]][i], mod - 2, mod) % mod);
    }
  }
  for (int i = 0; i < n; ++i) {
    i64 sum = 0;
    for (int j = 0; j < m; ++j)
      sum = (sum + static_cast<i64>(__int128_t(a[i][j]) * x[j] % mod)) % mod;
    if (sum != b[i]) return {0, {}};
  }
  for (int i = 0; i < m; ++i)
    if (where[i] == -1) return {2, x};
  return {1, x};
}

inline int rank_mod(vv64 a, i64 mod = MOD) {
  int n = static_cast<int>(a.size());
  if (n == 0) return 0;
  int m = static_cast<int>(a[0].size());
  int rk = 0;
  for (int col = 0; col < m && rk < n; ++col) {
    int sel = -1;
    for (int i = rk; i < n; ++i) {
      a[i][col] = (a[i][col] % mod + mod) % mod;
      if (a[i][col] != 0) {
        sel = i;
        break;
      }
    }
    if (sel == -1) continue;
    swap(a[rk], a[sel]);
    i64 inv = gauss_pow(a[rk][col], mod - 2, mod);
    for (int i = rk + 1; i < n; ++i) {
      i64 v = (a[i][col] % mod + mod) % mod;
      if (v == 0) continue;
      i64 c = static_cast<i64>(__int128_t(v) * inv % mod);
      for (int j = col; j < m; ++j)
        a[i][j] = ((a[i][j] - static_cast<i64>(__int128_t(c) * a[rk][j] % mod)) % mod + mod) % mod;
    }
    ++rk;
  }
  return rk;
}

inline i64 det_mod(vv64 a, i64 mod = MOD) {
  int n = static_cast<int>(a.size());
  i64 det = 1 % mod;
  for (int i = 0; i < n; ++i)
    for (int j = 0; j < n; ++j) a[i][j] = (a[i][j] % mod + mod) % mod;
  for (int i = 0; i < n; ++i) {
    int sel = -1;
    for (int j = i; j < n; ++j) {
      if (a[j][i] != 0) {
        sel = j;
        break;
      }
    }
    if (sel == -1) return 0;
    if (sel != i) {
      swap(a[i], a[sel]);
      det = (mod - det) % mod;
    }
    det = static_cast<i64>(__int128_t(det) * a[i][i] % mod);
    i64 inv = gauss_pow(a[i][i], mod - 2, mod);
    for (int j = i + 1; j < n; ++j) {
      if (a[j][i] == 0) continue;
      i64 c = static_cast<i64>(__int128_t(a[j][i]) * inv % mod);
      for (int k = i; k < n; ++k)
        a[j][k] = (a[j][k] - static_cast<i64>(__int128_t(c) * a[i][k] % mod) + mod) % mod;
    }
  }
  return det;
}

// GF(2) solver for m variables (m <= MAXC). Returns {sols, x} (0/1/2).
template <int MAXC>
pair<int, bitset<MAXC>> gauss_gf2(vector<bitset<MAXC>> a, vi b, int m) {
  int n = static_cast<int>(a.size());
  vi where(m, -1);
  int row = 0;
  for (int col = 0; col < m && row < n; ++col) {
    int sel = -1;
    for (int i = row; i < n; ++i) {
      if (a[i][col]) {
        sel = i;
        break;
      }
    }
    if (sel == -1) continue;
    swap(a[sel], a[row]);
    swap(b[sel], b[row]);
    where[col] = row;
    for (int i = 0; i < n; ++i) {
      if (i != row && a[i][col]) {
        a[i] ^= a[row];
        b[i] ^= b[row];
      }
    }
    ++row;
  }
  bitset<MAXC> x;
  for (int i = 0; i < m; ++i)
    if (where[i] != -1) x[i] = b[where[i]] & 1;
  for (int i = 0; i < n; ++i)
    if ((static_cast<int>((a[i] & x).count()) & 1) != (b[i] & 1))
      return {0, {}};
  for (int i = 0; i < m; ++i)
    if (where[i] == -1) return {2, x};
  return {1, x};
}
