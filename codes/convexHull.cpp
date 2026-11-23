// Requires: geoBase.cpp
template <class T>
vector<P<T>> convex_hull(vector<P<T>> pts, bool include_collinear = false) {
  sort(all(pts));
  pts.erase(unique(all(pts)), pts.end());
  int n = static_cast<int>(pts.size());
  if (n <= 2) return pts;
  vector<P<T>> h;
  int lim = include_collinear ? 0 : 1;
  for (int i = 0; i < n; ++i) {
    while (static_cast<int>(h.size()) >= 2 &&
           orient(h[h.size() - 2], h.back(), pts[i]) < lim) {
      h.pop_back();
    }
    h.push_back(pts[i]);
  }
  if (include_collinear && static_cast<int>(h.size()) == n) return h;
  size_t lower_sz = h.size();
  for (int i = n - 2; i >= 0; --i) {
    while (h.size() > lower_sz &&
           orient(h[h.size() - 2], h.back(), pts[i]) < lim) {
      h.pop_back();
    }
    h.push_back(pts[i]);
  }
  h.pop_back();
  return h;
}

// Rotating calipers on CCW convex hull: squared diameter.
template <class T>
T hull_diameter2(const vector<P<T>>& h) {
  int n = static_cast<int>(h.size());
  if (n <= 1) return 0;
  if (n == 2) return (h[0] - h[1]).dist2();
  T ans = 0;
  int j = 1;
  for (int i = 0; i < n; ++i) {
    int ni = (i + 1) % n;
    while (sgn((h[ni] - h[i]).cross(h[(j + 1) % n] - h[j])) > 0) j = (j + 1) % n;
    int nj = (j + 1) % n;
    ans = max({ans, (h[i] - h[j]).dist2(), (h[ni] - h[j]).dist2(),
               (h[i] - h[nj]).dist2(), (h[ni] - h[nj]).dist2()});
  }
  return ans;
}

template <class T>
double min_width(const vector<P<T>>& h) {
  int n = static_cast<int>(h.size());
  if (n <= 2) return 0.0;
  double ans = 1e100;
  int j = 1;
  for (int i = 0; i < n; ++i) {
    int ni = (i + 1) % n;
    while (sgn((h[ni] - h[i]).cross(h[(j + 1) % n] - h[j])) > 0) j = (j + 1) % n;
    double w = abs(static_cast<double>((h[ni] - h[i]).cross(h[j] - h[i]))) /
               (h[ni] - h[i]).dist();
    ans = min(ans, w);
  }
  return ans;
}
