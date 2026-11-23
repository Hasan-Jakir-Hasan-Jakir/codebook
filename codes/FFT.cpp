using cd = complex<double>;

inline void fft(vector<cd>& a, bool inv = false) {
  int n = static_cast<int>(a.size());
  for (int i = 1, j = 0; i < n; ++i) {
    int bit = n >> 1;
    for (; j & bit; bit >>= 1) j ^= bit;
    j ^= bit;
    if (i < j) swap(a[i], a[j]);
  }
  static const double PI_VAL = acos(-1.0);
  for (int len = 2; len <= n; len <<= 1) {
    double ang = 2.0 * PI_VAL / len * (inv ? -1.0 : 1.0);
    cd wlen(cos(ang), sin(ang));
    int half = len >> 1;
    for (int i = 0; i < n; i += len) {
      cd w(1.0, 0.0);
      for (int j = 0; j < half; ++j) {
        cd u = a[i + j], v = a[i + j + half] * w;
        a[i + j] = u + v;
        a[i + j + half] = u - v;
        w *= wlen;
      }
    }
  }
  if (inv) {
    for (cd& x : a) x /= static_cast<double>(n);
  }
}

// 2-in-1 complex FFT polynomial multiplication with llround.
inline v64 fft_mul(const v64& a, const v64& b) {
  if (a.empty() || b.empty()) return {};
  int need = static_cast<int>(a.size() + b.size()) - 1;
  int n = 1;
  while (n < need) n <<= 1;
  vector<cd> fa(n), fb(n);
  for (size_t i = 0; i < a.size(); ++i) fa[i].real(static_cast<double>(a[i]));
  for (size_t i = 0; i < b.size(); ++i) fa[i].imag(static_cast<double>(b[i]));
  fft(fa, false);
  for (int i = 0; i < n; ++i) {
    int j = (n - i) & (n - 1);
    fb[i] = (fa[i] * fa[i] - conj(fa[j] * fa[j])) * cd(0.0, -0.25);
  }
  fft(fb, true);
  v64 res(need);
  for (int i = 0; i < need; ++i) res[i] = llround(fb[i].real());
  return res;
}
