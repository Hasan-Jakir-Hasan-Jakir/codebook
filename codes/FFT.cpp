// Cooley-Tukey FFT & integer polynomial mul.
// Time: O(n log n), Space: O(n).
// Precision: double (53-bit); safe |res|<1e14.
using cd = complex<double>;
// In-place DFT/IDFT; |poly| is a power of 2.

void fft(vector<cd> & poly, bool invert = 0) {
  int n = sz(poly);
  for (int i = 1, j = 0; i<n; ++i) {
    int bit = n / 2;
    for (; j & bit; bit /= 2)j ^= bit;
    j ^= bit;
    if (i<j)swap(poly[i], poly[j]);}
  double pi = acos(- 1);
  for (int len = 2; len <= n; len *= 2) {
    double ang = 2 * pi / len * (invert? - 1:1);
    cd wStep(cos(ang), sin(ang));
    for (int i = 0; i<n; i += len) {
      cd w = 1;
      for (int j = 0; j<len / 2; ++j) {
        cd lo = poly[i + j], hi = poly[i + j + len / 2] * w;
        poly[i + j] = lo + hi;
        poly[i + j + len / 2] = lo - hi;
        w *= wStep;}}}
  if (invert)
    for (cd & x:poly)x /= n;}
// Integer polynomial multiplication via 3-FFT.

vll conv(const vll & a, const vll & b) {
  if (a.empty() || b.empty())return{};
  int m = sz(a) + sz(b) - 1, n = 1;
  while (n<m)n *= 2;
  vector<cd>fa(all(a)), fb(all(b));
  fa.resize(n);
  fb.resize(n);
  fft(fa, 0);
  fft(fb, 0);
  for (int i = 0; i<n; ++i)fa[i] *= fb[i];
  fft(fa, 1);
  vll res(m);
  for (int i = 0; i<m; ++i)res[i] = llround(fa[i].real());
  return res;}
