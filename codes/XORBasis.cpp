template <int BITS = 60>
struct XorBasis {
  i64 basis[BITS]{};
  int rk = 0;

  bool insert(i64 x) {
    for (int b = BITS - 1; b >= 0; --b) {
      if (!((x >> b) & 1)) continue;
      if (!basis[b]) {
        basis[b] = x;
        ++rk;
        return true;
      }
      x ^= basis[b];
    }
    return false;
  }

  bool in_span(i64 x) const {
    for (int b = BITS - 1; b >= 0; --b) {
      if (!((x >> b) & 1)) continue;
      if (!basis[b]) return false;
      x ^= basis[b];
    }
    return true;
  }

  i64 max_xor(i64 x = 0) const {
    for (int b = BITS - 1; b >= 0; --b)
      if (basis[b] && (x ^ basis[b]) > x) x ^= basis[b];
    return x;
  }

  i64 min_xor(i64 x = 0) const {
    for (int b = BITS - 1; b >= 0; --b)
      if (basis[b] && (x ^ basis[b]) < x) x ^= basis[b];
    return x;
  }

  // 0-indexed k-th smallest XOR in span; returns -1 if k is out of range.
  i64 kth_xor(i64 k, bool include_zero = true) const {
    if (!include_zero) ++k;
    if (k < 0 || (rk < 62 && k >= (i64(1) << rk))) return -1;
    i64 tmp[BITS];
    v64 vecs;
    vecs.reserve(rk);
    for (int i = 0; i < BITS; ++i) {
      tmp[i] = basis[i];
      if (!tmp[i]) continue;
      for (int j = i - 1; j >= 0; --j)
        if (tmp[j] && ((tmp[i] >> j) & 1)) tmp[i] ^= tmp[j];
      vecs.push_back(tmp[i]);
    }
    i64 ans = 0;
    for (int i = 0; i < rk; ++i)
      if ((k >> i) & 1) ans ^= vecs[i];
    return ans;
  }

  void merge(const XorBasis& o) {
    for (int b = 0; b < BITS; ++b)
      if (o.basis[b]) insert(o.basis[b]);
  }
};
