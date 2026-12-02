// O(n log n) Andrew's hull; O(n) calipers.
// CCW strictly convex (<=0 -> <0 keeps col).

vector<Pt>hull(vector<Pt>pts) {
  sort(all(pts), lt);
  pts.erase(unique(all(pts), eq), pts.end());
  int n = sz(pts);
  if (n <= 2)return pts;
  vector<Pt>res;
  for (int i = 0; i<n; ++i) {
    while (sz(res) >= 2 && orient(res[sz(res) - 2], res.back(),
      pts[i]) <= 0)
      res.pop_back();
    res.push_back(pts[i]);}
  int low = sz(res);
  for (int i = n - 2; i >= 0; --i) {
    while (sz(res)>low && orient(res[sz(res) - 2], res.back(),
      pts[i]) <= 0)
      res.pop_back();
    res.push_back(pts[i]);}
  res.pop_back();
  return res;}
// Max squared dist on CCW hull in O(n).

double diam2(const vector<Pt> & hl) {
  int n = sz(hl);
  if (n <= 1)return 0;
  double ans = 0;
  auto d2 = [ & ](int a, int b) {
    return sub(hl[a], hl[b]).norm();};
  for (int i = 0, j = 1; i<n; ++i) {
    int ni = (i + 1) % n;
    while (sgn(cross(sub(hl[ni], hl[i]),
      sub(hl[(j + 1) % n], hl[j])))>0)
      j = (j + 1) % n;
    int nj = (j + 1) % n;
    ans = max({ans, d2(i, j), d2(ni, j), d2(i, nj),
      d2(ni, nj)});}
  return ans;}
