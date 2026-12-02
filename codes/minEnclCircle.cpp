// Welzl's min enclosing circle; O(n) exp.
// Assumes non-empty pts.

Circle minEnclCircle(vector<Pt>pts) {
  mt19937_64 rng(
    chrono::steady_clock::now().time_since_epoch().count());
  shuffle(all(pts), rng);
  auto in = [](Circle cir, Pt pt) {
    return dist(pt, cir.cen) <= cir.r + EPS;};
  Circle mec{pts[0], 0};
  for (int i = 1; i<sz(pts); i++) {
    if (in(mec, pts[i]))continue;
    mec = {pts[i], 0};
    for (int j = 0; j<i; j++) {
      if (in(mec, pts[j]))continue;
      mec = {add(pts[i], pts[j]).scale(0.5),
        dist(pts[i], pts[j]) * 0.5};
      for (int k = 0; k<j; k++)
        if (!in(mec, pts[k]))
          mec = circumcircle(pts[i], pts[j], pts[k]);}}
  return mec;}
