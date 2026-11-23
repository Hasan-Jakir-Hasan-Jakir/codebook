// Requires: geoBase.cpp
struct Circle {
  Pt c;
  double r = 0;
};

inline Circle circumcircle(const Pt& a, const Pt& b, const Pt& c) {
  Pt ab = b - a, ac = c - a;
  double d = 2.0 * ab.cross(ac);
  if (sgn(d) == 0) {
    Pt p1 = a, p2 = b;
    if ((a - c).dist2() > (p1 - p2).dist2()) p1 = a, p2 = c;
    if ((b - c).dist2() > (p1 - p2).dist2()) p1 = b, p2 = c;
    Pt mid = (p1 + p2) * 0.5;
    return {mid, (p1 - mid).dist()};
  }
  Pt center = a + Pt{ab.dist2() * ac.y - ac.dist2() * ab.y,
                     ab.x * ac.dist2() - ac.x * ab.dist2()} / d;
  return {center, (center - a).dist()};
}

inline vector<Pt> circle_line_inter(const Circle& cir, const Pt& a,
                                    const Pt& b) {
  Pt ab = b - a;
  double d2_ab = ab.dist2();
  if (sgn(d2_ab) == 0) return {};
  Pt p = a + ab * ((cir.c - a).dot(ab) / d2_ab);
  double h2 = cir.r * cir.r - (p - cir.c).dist2();
  if (h2 < -EPS) return {};
  if (h2 <= EPS) return {p};
  Pt off = ab.unit() * sqrt(h2);
  return {p - off, p + off};
}

inline vector<Pt> circle_circle_inter(const Circle& a, const Circle& b) {
  if (a.c == b.c && sgn(a.r - b.r) == 0) return {};
  Pt d = b.c - a.c;
  double d2 = d.dist2();
  if (sgn(d2) == 0) return {};
  double dist = sqrt(d2);
  if (dist > a.r + b.r + EPS || dist < abs(a.r - b.r) - EPS) return {};
  double p = (d2 + a.r * a.r - b.r * b.r) / (2.0 * d2);
  double h2 = a.r * a.r - p * p * d2;
  Pt mid = a.c + d * p;
  if (h2 <= EPS) return {mid};
  Pt per = d.perp() * sqrt(h2 / d2);
  return {mid - per, mid + per};
}

inline vector<Pt> point_circle_tangents(const Circle& c, const Pt& p) {
  Pt v = p - c.c;
  double d2 = v.dist2(), r2 = c.r * c.r;
  if (d2 < r2 - EPS) return {};
  if (abs(d2 - r2) <= EPS) return {c.c + v.unit() * c.r};
  double l = r2 / d2, h = c.r * sqrt(d2 - r2) / d2;
  return {c.c + v * l + v.perp() * h, c.c + v * l - v.perp() * h};
}

// Returns {point_on_a, point_on_b} tangent pairs (inner or outer).
inline vector<pair<Pt, Pt>> circle_circle_tangents(const Circle& a,
                                                   const Circle& b,
                                                   bool inner) {
  Pt d = b.c - a.c;
  double dr = inner ? (a.r + b.r) : (a.r - b.r);
  double d2 = d.dist2(), h2 = d2 - dr * dr;
  if (sgn(d2) == 0 || h2 < -EPS) return {};
  double h = sqrt(max(0.0, h2));
  vector<pair<Pt, Pt>> res;
  for (double sign : {-1.0, 1.0}) {
    Pt v = (d * dr + d.perp() * (h * sign)) / d2;
    res.push_back({a.c + v * a.r, b.c + v * (inner ? -b.r : b.r)});
    if (h <= EPS) break;
  }
  return res;
}

inline double circle_circle_area(const Circle& a, const Circle& b) {
  double d = (a.c - b.c).dist();
  if (d >= a.r + b.r - EPS) return 0.0;
  if (d <= abs(a.r - b.r) + EPS) {
    double mn = min(a.r, b.r);
    return PI * mn * mn;
  }
  double alpha = 2.0 * acos(clamp(
      (d * d + a.r * a.r - b.r * b.r) / (2.0 * d * a.r), -1.0, 1.0));
  double beta = 2.0 * acos(clamp(
      (d * d + b.r * b.r - a.r * a.r) / (2.0 * d * b.r), -1.0, 1.0));
  return 0.5 * (a.r * a.r * (alpha - sin(alpha)) +
                b.r * b.r * (beta - sin(beta)));
}

inline double circle_poly_area(const Circle& c, const vector<Pt>& poly) {
  int n = static_cast<int>(poly.size());
  double r2 = c.r * c.r;
  auto tri = [&](Pt p, Pt q) -> double {
    if (p == q) return 0.0;
    Pt d = q - p;
    double d2 = d.dist2();
    double a = d.dot(p) / d2, b = (p.dist2() - r2) / d2;
    double det = a * a - b;
    if (det <= 0) return atan2(p.cross(q), p.dot(q)) * r2 * 0.5;
    double s = sqrt(det);
    auto arg = [&](double t) { return p + d * clamp(t, 0.0, 1.0); };
    Pt p1 = arg(-a - s), p2 = arg(-a + s);
    return (atan2(p.cross(p1), p.dot(p1)) * r2 + p1.cross(p2) +
            atan2(p2.cross(q), p2.dot(q)) * r2) * 0.5;
  };
  double ans = 0;
  for (int i = 0; i < n; ++i)
    ans += tri(poly[i] - c.c, poly[(i + 1) % n] - c.c);
  return abs(ans);
}
