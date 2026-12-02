// Min Convex Hull Trick, non-increasing slopes.
// O(1) amort add & non-dec qry; O(log n) qryBS.
// Uses __int128; assumes hull is non-empty.
using i128 = __int128;
struct Line {
  ll m, b;

  i128 eval(ll x)const {return i128(m) * x + b;}};

bool bad(Line a, Line b, Line c) {
  return(i128(b.b) - a.b) * (i128(b.m) - c.m) >=
    (i128(c.b) - b.b) * (i128(a.m) - b.m);}
struct MonoCHT {
  deque<Line>hull;

  void add(ll m, ll b) {
    if (!hull.empty() && hull.back().m == m) {
      if (b >= hull.back().b)return;
      hull.pop_back();}
    Line ln{m, b};
    while (sz(hull) >= 2 && bad(hull[sz(hull) - 2],
      hull.back(), ln))
      hull.pop_back();
    hull.push_back(ln);}

  ll qry(ll x) {
    while (sz(hull) >= 2 && hull[0].eval(x) >= hull[1].eval(x))
      hull.pop_front();
    return ll(hull[0].eval(x));}

  ll qryBS(ll x)const {
    int lo = 0, hi = sz(hull) - 1;
    while (lo<hi) {
      int mid = (lo + hi) / 2;
      if (hull[mid].eval(x) >= hull[mid + 1].eval(x))
        lo = mid + 1;
      else hi = mid;}
    return ll(hull[lo].eval(x));}};
