// Requires: geoBase.cpp
template <class T>
bool on_segment(const P<T>& p, const P<T>& a, const P<T>& b) {
  return orient(a, b, p) == 0 && sgn((p - a).dot(p - b)) <= 0;
}

inline pair<bool, Pt> line_inter(const Pt& a, const Pt& b, const Pt& c,
                                 const Pt& d) {
  double den = (b - a).cross(d - c);
  if (sgn(den) == 0) return {false, {}};
  double t = (c - a).cross(d - c) / den;
  return {true, a + (b - a) * t};
}

inline vector<Pt> seg_inter(const Pt& a, const Pt& b, const Pt& c, const Pt& d) {
  double oa = c.cross(d, a), ob = c.cross(d, b);
  double oc = a.cross(b, c), od = a.cross(b, d);
  if (sgn(oa) * sgn(ob) < 0 && sgn(oc) * sgn(od) < 0)
    return {(a * ob - b * oa) / (ob - oa)};
  vector<Pt> res;
  if (on_segment(a, c, d)) res.push_back(a);
  if (on_segment(b, c, d)) res.push_back(b);
  if (on_segment(c, a, b)) res.push_back(c);
  if (on_segment(d, a, b)) res.push_back(d);
  sort(all(res));
  res.erase(unique(all(res)), res.end());
  return res;
}

inline Pt proj_line(const Pt& p, const Pt& a, const Pt& b) {
  Pt ab = b - a;
  return a + ab * ((p - a).dot(ab) / ab.dist2());
}

inline Pt refl_line(const Pt& p, const Pt& a, const Pt& b) {
  return proj_line(p, a, b) * 2.0 - p;
}

inline double dist_point_line(const Pt& p, const Pt& a, const Pt& b) {
  return abs((b - a).cross(p - a)) / (b - a).dist();
}

inline double dist_point_seg(const Pt& p, const Pt& a, const Pt& b) {
  if (a == b) return (p - a).dist();
  Pt ab = b - a;
  double t = clamp((p - a).dot(ab) / ab.dist2(), 0.0, 1.0);
  return (p - (a + ab * t)).dist();
}

inline double dist_seg_seg(const Pt& a, const Pt& b, const Pt& c, const Pt& d) {
  if (!seg_inter(a, b, c, d).empty()) return 0.0;
  return min({dist_point_seg(a, c, d), dist_point_seg(b, c, d),
              dist_point_seg(c, a, b), dist_point_seg(d, a, b)});
}
