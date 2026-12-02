// 2D circle ops; O(1), EPS=1e-9.
// Coincident/concentric inter returns {}.
struct Circle {Pt cen; double r = 0;};
// Circumcircle (min circle if collinear).

Circle circumcircle(Pt a, Pt b, Pt c) {
  Pt ab = sub(b, a), ac = sub(c, a);
  double d = 2 * cross(ab, ac);
  if (!sgn(d)) {
    if (sub(a, c).norm()>ab.norm())swap(b, c);
    if (sub(b, c).norm()>sub(a, b).norm())a = c;
    Pt mid = add(a, b).scale(0.5);
    return{mid, dist(a, mid)};}
  double b2 = ab.norm(), c2 = ac.norm();
  Pt cen = add(a,
    Pt{b2 * ac.y - c2 * ab.y,
    ab.x * c2 - ac.x * b2}.scale(1.0 / d));
  return{cen, dist(cen, a)};}
// Line ab & circle cir inter: 0, 1, or 2 pts.

vector<Pt>circleLine(Circle cir, Pt a, Pt b) {
  Pt ab = sub(b, a);
  double d2 = ab.norm();
  if (!sgn(d2))return{};
  Pt p = add(a, ab.scale(dot(sub(cir.cen, a), ab) / d2));
  double h2 = cir.r * cir.r - sub(p, cir.cen).norm();
  if (h2< - EPS)return{};
  if (h2 <= EPS)return{p};
  Pt off = ab.unit().scale(sqrt(h2));
  return{sub(p, off), add(p, off)};}
// Circle c1 & c2 inter: 0, 1, or 2 ({} same).

vector<Pt>circleInter(Circle c1, Circle c2) {
  if (eq(c1.cen, c2.cen) && !sgn(c1.r - c2.r))return{};
  Pt d = sub(c2.cen, c1.cen);
  double d2 = d.norm();
  if (!sgn(d2))return{};
  double len = sqrt(d2);
  if (len>c1.r + c2.r + EPS || len<abs(c1.r - c2.r) - EPS)
    return{};
  double p = (d2 + c1.r * c1.r - c2.r * c2.r) / (2 * d2);
  double h2 = c1.r * c1.r - p * p * d2;
  Pt mid = add(c1.cen, d.scale(p));
  if (h2 <= EPS)return{mid};
  Pt off = d.perp().scale(sqrt(h2 / d2));
  return{sub(mid, off), add(mid, off)};}
// Common tangents (inner/outer): {pt1, pt2}.

vector<pair<Pt,
  Pt>>circleTan(Circle c1, Circle c2, bool inner = 0) {
  Pt d = sub(c2.cen, c1.cen);
  double dr = inner?c1.r + c2.r:c1.r - c2.r;
  double d2 = d.norm(), h2 = d2 - dr * dr;
  if (!sgn(d2) || h2< - EPS)return{};
  double h = sqrt(max(0.0, h2));
  vector<pair<Pt, Pt>>res;
  for (double s:{ - 1.0, 1.0}) {
    Pt v = add(d.scale(dr),
      d.perp().scale(h * s)).scale(1.0 / d2);
    res.push_back({add(c1.cen, v.scale(c1.r)),
      add(c2.cen, v.scale(inner? - c2.r:c2.r))});
    if (h <= EPS)break;}
  return res;}
// Intersection area of circles c1 and c2.

double circleInterArea(Circle c1, Circle c2) {
  double d = dist(c1.cen, c2.cen);
  if (d >= c1.r + c2.r - EPS)return 0;
  if (d <= abs(c1.r - c2.r) + EPS) {
    double r = min(c1.r, c2.r);
    return PI * r * r;}
  double r1 = c1.r, r2 = c2.r;
  double a =
    2 * acos(clamp((d * d + r1 * r1 - r2 * r2) / (2 * d * r1),
    - 1.0, 1.0));
  double b =
    2 * acos(clamp((d * d + r2 * r2 - r1 * r1) / (2 * d * r2),
    - 1.0, 1.0));
  return 0.5 *
    (r1 * r1 * (a - sin(a)) + r2 * r2 * (b - sin(b)));}
