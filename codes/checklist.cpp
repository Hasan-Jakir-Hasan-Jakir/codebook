template <class F>
i64 ternary_search_min_int(i64 l, i64 r, F&& f) {
  while (r - l > 2) {
    i64 m1 = l + (r - l) / 3, m2 = r - (r - l) / 3;
    if (f(m1) > f(m2)) l = m1;
    else r = m2;
  }
  i64 best = l;
  for (i64 x = l + 1; x <= r; ++x)
    if (f(x) < f(best)) best = x;
  return best;
}

template <class F>
i64 ternary_search_max_int(i64 l, i64 r, F&& f) {
  while (r - l > 2) {
    i64 m1 = l + (r - l) / 3, m2 = r - (r - l) / 3;
    if (f(m1) < f(m2)) l = m1;
    else r = m2;
  }
  i64 best = l;
  for (i64 x = l + 1; x <= r; ++x)
    if (f(x) > f(best)) best = x;
  return best;
}

template <class F>
double ternary_search_min_real(double l, double r, F&& f, int iters = 100) {
  for (int it = 0; it < iters; ++it) {
    double m1 = l + (r - l) / 3.0, m2 = r - (r - l) / 3.0;
    if (f(m1) > f(m2)) l = m1;
    else r = m2;
  }
  return 0.5 * (l + r);
}

template <class F>
double ternary_search_max_real(double l, double r, F&& f, int iters = 100) {
  for (int it = 0; it < iters; ++it) {
    double m1 = l + (r - l) / 3.0, m2 = r - (r - l) / 3.0;
    if (f(m1) < f(m2)) l = m1;
    else r = m2;
  }
  return 0.5 * (l + r);
}

inline double safe_acos(double x) { return acos(clamp(x, -1.0, 1.0)); }
inline double safe_asin(double x) { return asin(clamp(x, -1.0, 1.0)); }
inline double safe_sqrt(double x) { return sqrt(max(0.0, x)); }

inline i64 safe_mod(i64 a, i64 m) {
  a %= m;
  return a < 0 ? a + m : a;
}

inline i64 floor_div(i64 a, i64 b) {
  return a / b - ((a ^ b) < 0 && a % b != 0);
}

inline i64 ceil_div(i64 a, i64 b) {
  return a / b + ((a ^ b) > 0 && a % b != 0);
}
