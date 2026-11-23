// Requires: geoBase.cpp, geoLines.cpp
// Half-plane is the left side of directed line a -> b.
struct HalfPlane {
  Pt a, b;
  Pt dir() const { return b - a; }
  bool out(const Pt& p) const { return dir().cross(p - a) < -EPS; }
};

inline vector<Pt> half_plane_inter(vector<HalfPlane> hps, double box = 1e9) {
  if (box > 0) {
    hps.push_back({{-box, -box}, {box, -box}});
    hps.push_back({{box, -box}, {box, box}});
    hps.push_back({{box, box}, {-box, box}});
    hps.push_back({{-box, box}, {-box, -box}});
  }
  sort(all(hps), [](const HalfPlane& x, const HalfPlane& y) {
    Pt dx = x.dir(), dy = y.dir();
    bool hx = upper_half(dx), hy = upper_half(dy);
    if (hx != hy) return hx;
    int c = sgn(dx.cross(dy));
    if (c != 0) return c > 0;
    return dx.cross(y.a - x.a) < 0;
  });

  auto inter = [](const HalfPlane& h1, const HalfPlane& h2) {
    return line_inter(h1.a, h1.b, h2.a, h2.b).second;
  };

  deque<HalfPlane> dq;
  for (size_t i = 0; i < hps.size(); ++i) {
    if (i > 0 && upper_half(hps[i].dir()) == upper_half(hps[i - 1].dir()) &&
        sgn(hps[i].dir().cross(hps[i - 1].dir())) == 0) {
      continue;
    }
    while (dq.size() >= 2 && hps[i].out(inter(dq[dq.size() - 2], dq.back())))
      dq.pop_back();
    while (dq.size() >= 2 && hps[i].out(inter(dq[0], dq[1]))) dq.pop_front();
    if (!dq.empty() && sgn(hps[i].dir().cross(dq.back().dir())) == 0) {
      if (hps[i].dir().dot(dq.back().dir()) < 0 && hps[i].out(dq.back().a))
        return {};
    }
    dq.push_back(hps[i]);
  }
  while (dq.size() >= 3 && dq[0].out(inter(dq[dq.size() - 2], dq.back())))
    dq.pop_back();
  while (dq.size() >= 3 && dq.back().out(inter(dq[0], dq[1]))) dq.pop_front();
  if (dq.size() < 3) return {};

  vector<Pt> res;
  int m = static_cast<int>(dq.size());
  for (int i = 0; i < m; ++i) {
    const auto& h1 = dq[i];
    const auto& h2 = dq[(i + 1) % m];
    if (sgn(h1.dir().cross(h2.dir())) == 0) return {};
    res.push_back(inter(h1, h2));
  }
  return res;
}
