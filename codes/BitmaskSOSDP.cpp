/* Description: Sum Over Subsets (SOS / Zeta) DP and inverse
 *   (Mobius) transform on arrays of size n = 2^B (or n = 0).
 *   sos_sub: a'[m] = sum_{s sub m} a[s]; inv=1 inverts it.
 *   sos_sup: a'[m] = sum_{m sub s} a[s]; inv=1 inverts it.
 *   sos_mod: same modulo M (0 <= a[i] < M <= 4e18).
 *   each_sub / each_sup: iterate all submasks / supermasks.
 *   Requires template.cpp.
 * Usage: V<ll> a(1 << B); sos_sub(a); sos_sub(a, 1);
 *   OR-conv: sos_sub(a); sos_sub(b); a[i]*=b[i]; sos_sub(a,1);
 *   AND-conv: same with sos_sup.
 *   Idiom (submasks of m, incl. 0):
 *     for (int s = m; ; s = (s-1)&m) { ... if (!s) break; }
 *   Non-empty: for (int s = m; s; s = (s-1)&m) { ... }
 * Time: O(B * 2^B) per transform; O(3^B) all submasks total.
 * Space: O(1) auxiliary (in-place). */
template<class T> void sos_sub(V<T>& a, bool inv = false) {
  int n = sz(a);
  for (int b = 1; b < n; b <<= 1)
    for (int i = 0; i < n; i += b << 1)
      rep(j, i, i + b) {
        if (inv) a[j | b] -= a[j];
        else a[j | b] += a[j];
      }
}
template<class T> void sos_sup(V<T>& a, bool inv = false) {
  int n = sz(a);
  for (int b = 1; b < n; b <<= 1)
    for (int i = 0; i < n; i += b << 1)
      rep(j, i, i + b) {
        if (inv) a[j] -= a[j | b];
        else a[j] += a[j | b];
      }
}
void sos_mod(V<ll>& a, bool sup, bool inv, ll M = MOD) {
  int n = sz(a);
  for (int b = 1; b < n; b <<= 1)
    for (int i = 0; i < n; i += b << 1)
      rep(j, i, i + b) {
        ll& x = sup ? a[j] : a[j | b];
        ll y = sup ? a[j | b] : a[j];
        if (inv) { if ((x -= y) < 0) x += M; }
        else { if ((x += y) >= M) x -= M; }
      }
}
template<class F> void each_sub(int m, F&& f) {
  for (int s = m; ; s = (s - 1) & m) {
    f(s);
    if (!s) break;
  }
}
template<class F> void each_sup(int m, int n, F&& f) {
  for (int s = m; s < n; s = (s + 1) | m) f(s);
}
