// Polygon ops: O(n) area/centroid/winding PIP,
// O(log n) convex PIP. polyArea2 is signed
// (+CCW, -CW).

double polyArea2(const vector<Pt> & poly) {
  int n = sz(poly);
  double area2 = 0;
  for (int i = 0; i<n; ++i)
    area2 += cross(poly[i], poly[(i + 1) % n]);
  return area2;}

double polyArea(const vector<Pt> & poly) {
  return abs(polyArea2(poly)) * 0.5;}
// Centroid of simple polygon (area != 0).

Pt polyCentroid(const vector<Pt> & poly) {
  int n = sz(poly);
  double area2 = 0;
  Pt cen;
  for (int i = 0; i<n; ++i) {
    int j = (i + 1) % n;
    double cr = cross(poly[i], poly[j]);
    area2 += cr;
    cen = add(cen, add(poly[i], poly[j]).scale(cr));}
  return cen.scale(1.0 / (3.0 * area2));}
// O(n) winding PIP: 1 in, 0 on, -1 out.

int pipWinding(const vector<Pt> & poly, Pt qry) {
  int n = sz(poly), wind = 0;
  for (int i = 0; i<n; ++i) {
    Pt a = poly[i], b = poly[(i + 1) % n];
    if (!orient(a, b,
      qry) && sgn(dot(sub(qry, a), sub(qry, b))) <= 0)
      return 0;
    if (a.y <= qry.y) {
      if (b.y>qry.y && orient(a, b, qry)>0)++wind;
    }else if (b.y <= qry.y && orient(a, b, qry)<0)--wind;}
  return wind?1: - 1;}
// O(log n) PIP on CCW convex poly (n>=3, no
// collinear at poly[0]): 1 in, 0 on, -1 out.

int pipConvex(const vector<Pt> & poly, Pt qry) {
  int n = sz(poly);
  if (n<3)return - 1;
  int ori1 = orient(poly[0], poly[1], qry);
  int ori2 = orient(poly[0], poly[n - 1], qry);
  if (ori1<0 || ori2>0)return - 1;
  if (!ori1)
    return sgn(dot(sub(qry, poly[0]),
      sub(qry, poly[1]))) <= 0?0: - 1;
  if (!ori2)
    return sgn(dot(sub(qry, poly[0]),
      sub(qry, poly[n - 1]))) <= 0?0: - 1;
  int lo = 1, hi = n - 1;
  while (hi - lo>1) {
    int mid = (lo + hi) / 2;
    if (orient(poly[0], poly[mid], qry) >= 0)lo = mid;
    else hi = mid;}
  return orient(poly[lo], poly[lo + 1], qry);}
