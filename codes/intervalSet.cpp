// [l, r) disjoint intervals (ODT / Chtholly).
// Assign/erase O(log n) amort, get O(log n).
struct IntervalSet {
  map<ll, pair<ll, ll>>segs;
  IntervalSet() = default;

  IntervalSet(ll l, ll r, ll val) {assign(l, r, val);}

  auto split(ll x) {
    auto it = segs.lower_bound(x);
    if (it != segs.end() && it->first == x)return it;
    if (it == segs.begin())return it;
    --it;
    auto & [r, val] = it->second;
    if (r <= x)return next(it);
    ll oldR = r;
    r = x;
    return segs.emplace(x, pll{oldR, val}).first;}

  void erase(ll l, ll r) {
    if (l >= r)return;
    auto itR = split(r), itL = split(l);
    // Handle old [l,r,val] in [itL,itR) here.
    segs.erase(itL, itR);}

  void assign(ll l, ll r, ll val) {
    if (l >= r)return;
    erase(l, r);
    auto it = segs.emplace(l, pll{r, val}).first;
    if (it != segs.begin()) {
      auto prv = prev(it);
      if (prv->second.first == l &&
        prv->second.second == val) {
        prv->second.first = r;
        segs.erase(it);
        it = prv;}}
    auto nxt = next(it);
    if (nxt != segs.end() && it->second.first == nxt->first &&
      val == nxt->second.second) {
      it->second.first = nxt->second.first;
      segs.erase(nxt);}}

  pair<bool, ll>get(ll x)const {
    auto it = segs.upper_bound(x);
    if (it != segs.begin() && x<(--it)->second.first)
      return{1, it->second.second};
    return{0, 0};}};
