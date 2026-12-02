// O(n log n) half-plane inter (S&I).
// Left of a->b; box>0 bounds [-box,box]^2.
// Returns CCW poly or {} if empty.
struct HalfPlane {
  Pt a, b;

  Pt dir()const {return sub(b, a);}

  bool out(Pt pt)const {return sgn(cross(a, b, pt))<0;}};

vector<Pt>halfPlaneInter(vector<HalfPlane>planes,
  double box = 1e9) {
  if (box>0) {
    planes.push_back({{ - box, - box}, {box, - box}});
    planes.push_back({{box, - box}, {box, box}});
    planes.push_back({{box, box}, { - box, box}});
    planes.push_back({{ - box, box}, { - box, - box}});}
  sort(all(planes), [](const HalfPlane & a,
    const HalfPlane & b){Pt dirA = a.dir(), dirB = b.dir();
    bool upA = dirA.upper(), upB = dirB.upper();
    if (upA != upB)return upA;int cr = sgn(cross(dirA, dirB));
    return cr?cr>0:cross(dirA, sub(b.a, a.a))<0;});
  auto inter = [](HalfPlane a, HalfPlane b) {
    return lineInter(a.a, a.b, b.a, b.b).second;};
  deque<HalfPlane>dq;
  for (int i = 0; i<sz(planes); ++i) {
    HalfPlane cur = planes[i];
    Pt dir = cur.dir();
    // Keep tightest among parallel planes.
    if (i && dir.upper() == planes[i - 1].dir().upper() &&
      !sgn(cross(dir, planes[i - 1].dir())))
      continue;
    while (sz(dq) >= 2 && cur.out(inter(dq[sz(dq) - 2],
      dq.back())))
      dq.pop_back();
    while (sz(dq) >= 2 && cur.out(inter(dq[0], dq[1])))
      dq.pop_front();
    // Opposite parallel & disjoint => empty.
    if (!dq.empty() && !sgn(cross(dir,
      dq.back().dir())) && dot(dir,
      dq.back().dir())<0 && cur.out(dq.back().a))
      return{};
    dq.push_back(cur);}
  while (sz(dq) >= 3 && dq[0].out(inter(dq[sz(dq) - 2],
    dq.back())))
    dq.pop_back();
  while (sz(dq) >= 3 && dq.back().out(inter(dq[0], dq[1])))
    dq.pop_front();
  if (sz(dq)<3)return{};
  vector<Pt>poly;
  int m = sz(dq);
  for (int i = 0; i<m; ++i) {
    HalfPlane cur = dq[i], nxt = dq[(i + 1) % m];
    if (sgn(cross(cur.dir(), nxt.dir())) <= 0)return{};
    poly.push_back(inter(cur, nxt));}
  return poly;}
