// O(n+m) Minkowski sum, O(log n) hull tangents.
// Expect CCW hulls; polyTan needs strictly
// convex hull (n>=3) with pt strictly outside.

vector<Pt>minkSum(vector<Pt>a, vector<Pt>b) {
  int n = sz(a), m = sz(b);
  auto rotMin = [](vector<Pt> & pts) {
    auto it = min_element(all(pts), [](Pt x,
      Pt y){return sgn(x.y - y.y)?x.y<y.y:sgn(x.x - y.x)<0;});
    rotate(begin(pts), it, end(pts));};
  rotMin(a);
  rotMin(b);
  vector<Pt>res;
  for (int i = 0, j = 0; i<n || j<m;) {
    res.push_back(add(a[i % n], b[j % m]));
    Pt da = sub(a[(i + 1) % n], a[i % n]);
    Pt db = sub(b[(j + 1) % m], b[j % m]);
    int cr = i<n && j<m?sgn(cross(da, db)):(i<n?1: - 1);
    if (cr >= 0)++i;
    if (cr <= 0)++j;}
  return res;}
// Returns {rightIdx, leftIdx} from pt;
// collinear ties pick nearest vertex to pt.

pii polyTan(const vector<Pt> & hull, Pt pt) {
  int n = sz(hull);
  auto find = [ & ](int sign) {
    auto better = [ & ](int a, int b) {
      int ori = orient(pt, hull[b], hull[a]) * sign;
      return ori?ori>0:sub(hull[a], pt).norm()<sub(hull[b],
        pt).norm();};
    auto dir = [ & ](int i) {
      int nxt = (i + 1) % n;
      int ori = orient(pt, hull[i], hull[nxt]) * sign;
      if (ori)return ori;
      bool away = sgn(dot(sub(hull[nxt], hull[i]),
        sub(hull[i], pt)))>0;
      return(sign<0) != away?1:0;};
    int lo = 0, hi = n;
    while (hi - lo>2) {
      int mid = (lo + hi) / 2, iLo = lo % n, iMid = mid % n;
      int oLo = dir(iLo), oMid = dir(iMid);
      if (!oLo)return sign<0?iLo:(iLo + 1) % n;
      if (!oMid)return sign<0?iMid:(iMid + 1) % n;
      int ori = orient(pt, hull[iLo], hull[iMid]) * sign;
      if (oLo>0?oMid>0 && ori >= 0:oMid>0 || ori<0)lo = mid;
      else hi = mid;}
    int best = lo % n;
    for (int i = lo + 1; i <= hi; ++i)
      if (better(i % n, best))best = i % n;
    return best;};
  return{find(- 1), find(1)};}
