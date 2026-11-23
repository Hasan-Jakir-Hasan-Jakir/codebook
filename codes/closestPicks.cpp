// Requires: geoBase.cpp
// O(N log N) sweep-line closest pair of integer points (requires >= 2 points).
inline pair<Pi, Pi> closest_pair(vector<Pi> pts) {
  sort(all(pts));
  for (size_t i = 0; i + 1 < pts.size(); ++i)
    if (pts[i] == pts[i + 1]) return {pts[i], pts[i + 1]};
  struct CmpY {
    bool operator()(const Pi& a, const Pi& b) const {
      return a.y != b.y ? a.y < b.y : a.x < b.x;
    }
  };
  set<Pi, CmpY> s;
  __int128_t best = __int128_t(1) << 120;
  pair<Pi, Pi> ans{pts[0], pts[1]};
  auto dist2_128 = [](const Pi& a, const Pi& b) -> __int128_t {
    __int128_t dx = a.x - b.x, dy = a.y - b.y;
    return dx * dx + dy * dy;
  };
  i64 d = INF;
  size_t j = 0;
  for (size_t i = 0; i < pts.size(); ++i) {
    while (j < i && pts[i].x - pts[j].x >= d) s.erase(pts[j++]);
    auto it = s.lower_bound({-INF, pts[i].y - d});
    while (it != s.end() && it->y <= pts[i].y + d) {
      __int128_t d2 = dist2_128(pts[i], *it);
      if (d2 < best) {
        best = d2;
        ans = {*it, pts[i]};
        d = static_cast<i64>(ceil(sqrt(static_cast<long double>(best)))) + 1;
      }
      ++it;
    }
    s.insert(pts[i]);
  }
  return ans;
}

// Pick's Theorem for simple integer polygon: returns {interior, boundary}.
inline a64_2 picks_lattice(const vector<Pi>& poly) {
  int n = static_cast<int>(poly.size());
  if (n == 0) return {0, 0};
  i64 area2 = 0, boundary = 0;
  for (int i = 0; i < n; ++i) {
    int j = (i + 1) % n;
    area2 += poly[i].cross(poly[j]);
    boundary += gcd(abs(poly[j].x - poly[i].x), abs(poly[j].y - poly[i].y));
  }
  area2 = abs(area2);
  if (n < 3) return {0, boundary};
  return {(area2 - boundary + 2) / 2, boundary};
}
