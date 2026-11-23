// Requires: geoBase.cpp
template <class T>
T poly_area2(const vector<P<T>>& p) {
  int n = static_cast<int>(p.size());
  T s = 0;
  for (int i = 0; i < n; ++i) s += p[i].cross(p[(i + 1) % n]);
  return s;
}

template <class T>
double poly_area(const vector<P<T>>& p) {
  return abs(static_cast<double>(poly_area2(p))) * 0.5;
}

inline Pt poly_centroid(const vector<Pt>& p) {
  int n = static_cast<int>(p.size());
  double a2 = 0;
  Pt c{0, 0};
  for (int i = 0; i < n; ++i) {
    int j = (i + 1) % n;
    double cr = p[i].cross(p[j]);
    a2 += cr;
    c = c + (p[i] + p[j]) * cr;
  }
  return c / (3.0 * a2);
}

// Winding number test: returns 1 (inside), 0 (boundary), -1 (outside).
template <class T>
int pip_winding(const vector<P<T>>& p, const P<T>& q) {
  int n = static_cast<int>(p.size()), wn = 0;
  for (int i = 0; i < n; ++i) {
    const auto& a = p[i];
    const auto& b = p[(i + 1) % n];
    if (orient(a, b, q) == 0 && sgn((q - a).dot(q - b)) <= 0) return 0;
    if (a.y <= q.y) {
      if (b.y > q.y && orient(a, b, q) > 0) ++wn;
    } else {
      if (b.y <= q.y && orient(a, b, q) < 0) --wn;
    }
  }
  return wn != 0 ? 1 : -1;
}

// O(log N) for CCW convex polygon (n >= 3): 1 (inside), 0 (boundary), -1 (outside).
template <class T>
int pip_convex(const vector<P<T>>& p, const P<T>& q) {
  int n = static_cast<int>(p.size());
  if (n < 3) return -1;
  int o1 = orient(p[0], p[1], q), o2 = orient(p[0], p[n - 1], q);
  if (o1 < 0 || o2 > 0) return -1;
  if (o1 == 0) return sgn((q - p[0]).dot(q - p[1])) <= 0 ? 0 : -1;
  if (o2 == 0) return sgn((q - p[0]).dot(q - p[n - 1])) <= 0 ? 0 : -1;
  int lo = 1, hi = n - 1;
  while (hi - lo > 1) {
    int mid = (lo + hi) >> 1;
    if (orient(p[0], p[mid], q) >= 0) lo = mid;
    else hi = mid;
  }
  return orient(p[lo], p[lo + 1], q);
}
