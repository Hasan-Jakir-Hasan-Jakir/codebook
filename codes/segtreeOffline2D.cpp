// Axis-aligned rectangle union area.
// Y-compressed sweep segtree: O(n log n) time,
// O(n) space. Rects {x1,y1,x2,y2}; skips empty.

ll rectArea(const vector<array<ll, 4>> & rects) {
  vll ys;
  struct Event {ll x, y1, y2; int d;};
  vector<Event>ev;
  for (auto[x1, y1, x2, y2]:rects) {
    if (x1 >= x2 || y1 >= y2)continue;
    ys.push_back(y1);
    ys.push_back(y2);
    ev.push_back({x1, y1, y2, 1});
    ev.push_back({x2, y1, y2, - 1});}
  if (ev.empty())return 0;
  sort(all(ys));
  ys.erase(unique(all(ys)), ys.end());
  int m = sz(ys) - 1;
  vi cnt(4 * m);
  vll cov(4 * m);
  auto upd = [ & ](auto & self, int u, int l, int r, int ql,
    int qr, int d)->void {
    if (ql >= r || qr <= l)return;
    if (ql <= l && r <= qr)cnt[u] += d;
    else {
      int mid = (l + r) / 2;
      self(self, 2 * u, l, mid, ql, qr, d);
      self(self, 2 * u + 1, mid, r, ql, qr, d);}
    cov[u] =
      cnt[u]?ys[r] - ys[l]:
      (r - l == 1?0:cov[2 * u] + cov[2 * u + 1]);};
  sort(all(ev), [](const Event & a,
    const Event & b){return a.x<b.x;});
  auto yIdx = [ & ](ll y) {
    return int(lower_bound(all(ys), y) - ys.begin());};
  ll ans = 0, prevX = ev[0].x;
  for (int i = 0; i<sz(ev);) {
    ll curX = ev[i].x;
    ans += (curX - prevX) * cov[1];
    prevX = curX;
    while (i<sz(ev) && ev[i].x == curX) {
      auto & e = ev[i++];
      int l = yIdx(e.y1), r = yIdx(e.y2);
      upd(upd, 1, 0, m, l, r, e.d);}}
  return ans;}
