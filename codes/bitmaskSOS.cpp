template <class F>
void for_submasks(int mask, F&& f) {
  for (int s = mask;; s = (s - 1) & mask) {
    f(s);
    if (s == 0) break;
  }
}

template <class F>
void for_k_subsets(int n, int k, F&& f) {
  if (k < 0 || k > n) return;
  if (k == 0) {
    f(0);
    return;
  }
  i64 lim = 1LL << n;
  i64 s = (1LL << k) - 1;
  while (s < lim) {
    f(static_cast<int>(s));
    i64 c = s & -s;
    i64 r = s + c;
    s = (((r ^ s) >> 2) / c) | r;
  }
}

inline v64 sos_subsets(v64 f, int bits) {
  for (int i = 0; i < bits; ++i)
    for (int mask = 0; mask < (1 << bits); ++mask)
      if (mask & (1 << i)) f[mask] += f[mask ^ (1 << i)];
  return f;
}

inline v64 sos_subsets_inv(v64 f, int bits) {
  for (int i = 0; i < bits; ++i)
    for (int mask = 0; mask < (1 << bits); ++mask)
      if (mask & (1 << i)) f[mask] -= f[mask ^ (1 << i)];
  return f;
}

inline v64 sos_supersets(v64 f, int bits) {
  for (int i = 0; i < bits; ++i)
    for (int mask = 0; mask < (1 << bits); ++mask)
      if (!(mask & (1 << i))) f[mask] += f[mask | (1 << i)];
  return f;
}

inline v64 sos_supersets_inv(v64 f, int bits) {
  for (int i = 0; i < bits; ++i)
    for (int mask = 0; mask < (1 << bits); ++mask)
      if (!(mask & (1 << i))) f[mask] -= f[mask | (1 << i)];
  return f;
}
