// Requires: geoBase.cpp
template <class T>
vector<P<T>> minkowski_sum(vector<P<T>> a, vector<P<T>> b) {
  int na = static_cast<int>(a.size()), nb = static_cast<int>(b.size());
  if (na == 0 || nb == 0) return {};
  auto reorder = [](vector<P<T>>& p) {
    auto it = min_element(all(p), [](const P<T>& u, const P<T>& v) {
      return sgn(u.y - v.y) ? u.y < v.y : sgn(u.x - v.x) < 0;
    });
    rotate(p.begin(), it, p.end());
  };
  reorder(a);
  reorder(b);
  vector<P<T>> res;
  res.reserve(na + nb);
  int i = 0, j = 0;
  while (i < na || j < nb) {
    res.push_back(a[i % na] + b[j % nb]);
    P<T> da = a[(i + 1) % na] - a[i % na];
    P<T> db = b[(j + 1) % nb] - b[j % nb];
    int c = (i < na && j < nb) ? sgn(da.cross(db)) : (i < na ? 1 : -1);
    if (c >= 0) ++i;
    if (c <= 0) ++j;
  }
  return res;
}

// O(log N) tangents from strictly exterior point p to strictly CCW convex poly (n >= 3).
// Returns {right_tan_idx, left_tan_idx}.
template <class T>
ai2 convex_tangents(const vector<P<T>>& poly, const P<T>& p) {
  int n = static_cast<int>(poly.size());
  auto right_better = [&](int a, int b) {
    int c = orient(p, poly[b], poly[a]);
    return c != 0 ? c < 0 : (poly[a] - p).dist2() < (poly[b] - p).dist2();
  };
  auto left_better = [&](int a, int b) {
    int c = orient(p, poly[b], poly[a]);
    return c != 0 ? c > 0 : (poly[a] - p).dist2() < (poly[b] - p).dist2();
  };

  int lo = 0, hi = n;
  while (hi - lo > 2) {
    int mid = (lo + hi) >> 1;
    int m = mid % n, l = lo % n;
    int ol = orient(p, poly[l], poly[(l + 1) % n]);
    int om = orient(p, poly[m], poly[(m + 1) % n]);
    if (ol < 0) {
      if (om > 0) hi = mid;
      else if (orient(p, poly[l], poly[m]) < 0) lo = mid;
      else hi = mid;
    } else {
      if (om < 0) lo = mid;
      else if (orient(p, poly[l], poly[m]) > 0) lo = mid;
      else hi = mid;
    }
  }
  int r_idx = lo % n;
  for (int i = lo + 1; i <= hi; ++i)
    if (right_better(i % n, r_idx)) r_idx = i % n;

  lo = 0, hi = n;
  while (hi - lo > 2) {
    int mid = (lo + hi) >> 1;
    int m = mid % n, l = lo % n;
    int ol = orient(p, poly[l], poly[(l + 1) % n]);
    int om = orient(p, poly[m], poly[(m + 1) % n]);
    if (ol > 0) {
      if (om < 0) hi = mid;
      else if (orient(p, poly[l], poly[m]) > 0) lo = mid;
      else hi = mid;
    } else {
      if (om > 0) lo = mid;
      else if (orient(p, poly[l], poly[m]) < 0) lo = mid;
      else hi = mid;
    }
  }
  int l_idx = lo % n;
  for (int i = lo + 1; i <= hi; ++i)
    if (left_better(i % n, l_idx)) l_idx = i % n;

  return {r_idx, l_idx};
}
