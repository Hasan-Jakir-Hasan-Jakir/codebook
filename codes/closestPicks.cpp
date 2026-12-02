// Closest pair O(n log n) & Pick's O(n).
// closestPair needs n>=2; picks needs n>=3.

pair<Pt, Pt>closestPair(vector<Pt>pts) {
  sort(all(pts), lt);
  for (int i = 0; i + 1<sz(pts); ++i)
    if (eq(pts[i], pts[i + 1]))return{pts[i], pts[i + 1]};
  set<pair<double, double>>active;
  double best = 1e100;
  pair<Pt, Pt>ans{pts[0], pts[1]};
  for (int i = 0, j = 0; i<sz(pts); ++i) {
    while (j<i && pts[i].x - pts[j].x >= best)
      active.erase({pts[j].y, pts[j].x}), ++j;
    auto it = active.lower_bound({pts[i].y - best, - 1e100});
    for (;
      it != active.end() &&
      it->first <= pts[i].y + best; ++it) {
      Pt cur{it->second, it->first};
      double d = dist(pts[i], cur);
      if (d<best)best = d, ans = {cur, pts[i]};}
    active.insert({pts[i].y, pts[i].x});}
  return ans;}
// Returns {interior, boundary} lattice pts.

pll picks(const vpll & poly) {
  int n = sz(poly);
  ll area2 = 0, bnd = 0;
  for (int i = 0; i<n; ++i) {
    auto[x1, y1] = poly[i];
    auto[x2, y2] = poly[(i + 1) % n];
    area2 += x1 * y2 - y1 * x2;
    bnd += gcd(x2 - x1, y2 - y1);}
  area2 = abs(area2);
  return{(area2 - bnd + 2) / 2, bnd};}
