// 2D line & segment ops; O(1), EPS = 1e-9.

bool onSeg(Pt p, Pt a, Pt b) {
  return!orient(a, b,
    p) && sgn(dot(sub(p, a), sub(p, b))) <= 0;}
// Line ab & cd inter; {0,{}} if parallel.

pair<bool, Pt>lineInter(Pt a, Pt b, Pt c, Pt d) {
  Pt ab = sub(b, a), cd = sub(d, c);
  double den = cross(ab, cd);
  if (!sgn(den))return{0, {}};
  return{1, add(a, ab.scale(cross(sub(c, a), cd) / den))};}
// Closed seg inter: {}, {pt}, or {end1,end2}.

vector<Pt>segInter(Pt a, Pt b, Pt c, Pt d) {
  double oa = cross(c, d, a), ob = cross(c, d, b);
  double oc = cross(a, b, c), od = cross(a, b, d);
  if (sgn(oa) * sgn(ob)<0 && sgn(oc) * sgn(od)<0)
    return{sub(a.scale(ob), b.scale(oa)).scale(1 / (ob - oa))};
  vector<Pt>pts;
  if (onSeg(a, c, d))pts.push_back(a);
  if (onSeg(b, c, d))pts.push_back(b);
  if (onSeg(c, a, b))pts.push_back(c);
  if (onSeg(d, a, b))pts.push_back(d);
  sort(all(pts), lt);
  pts.erase(unique(all(pts), eq), pts.end());
  return pts;}

double lineDist(Pt p, Pt a, Pt b) {
  return abs(cross(a, b, p)) / dist(a, b);}

double segDist(Pt p, Pt a, Pt b) {
  if (eq(a, b))return dist(p, a);
  Pt ab = sub(b, a);
  double t = clamp(dot(sub(p, a), ab) / ab.norm(), 0.0, 1.0);
  return dist(p, add(a, ab.scale(t)));}

Pt proj(Pt p, Pt a, Pt b) {
  Pt ab = sub(b, a);
  return add(a, ab.scale(dot(sub(p, a), ab) / ab.norm()));}

Pt refl(Pt p, Pt a, Pt b) {
  return sub(proj(p, a, b).scale(2), p);}
