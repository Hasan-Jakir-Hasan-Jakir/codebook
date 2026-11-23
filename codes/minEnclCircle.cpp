// Requires: geoBase.cpp, geoCircles.cpp
inline Circle min_enclosing_circle(vector<Pt> pts) {
  if (pts.empty()) return {{0, 0}, 0};
  mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
  shuffle(all(pts), rng);
  Circle c{pts[0], 0};
  int n = static_cast<int>(pts.size());
  auto inside = [&](const Circle& cir, const Pt& p) {
    return (p - cir.c).dist() <= cir.r + EPS;
  };
  for (int i = 1; i < n; ++i) {
    if (inside(c, pts[i])) continue;
    c = {pts[i], 0};
    for (int j = 0; j < i; ++j) {
      if (inside(c, pts[j])) continue;
      c = {(pts[i] + pts[j]) * 0.5, (pts[i] - pts[j]).dist() * 0.5};
      for (int k = 0; k < j; ++k) {
        if (!inside(c, pts[k])) c = circumcircle(pts[i], pts[j], pts[k]);
      }
    }
  }
  return c;
}
