// Monotonic Convex Hull Trick (O(1) amort add).
// Slopes: non-inc (MIN=1) or non-dec (MIN=0).
// Uses __int128; assumes hull is non-empty.
template<bool MIN=1>struct MonoCHT{
  struct Line{ll m,b;};
  deque<Line>hull;
  using i128=__int128;
  static i128 eval(Line ln,ll x){
    return i128(ln.m)*x+ln.b;}
  // True if l2 is redundant between l1 and l3.
  static bool bad(Line l1,Line l2,Line l3){
    return(i128(l2.b)-l1.b)*(i128(l2.m)-l3.m)>=
      (i128(l3.b)-l2.b)*(i128(l1.m)-l2.m);}
  void add(ll m,ll b){
    if constexpr(!MIN)m=-m,b=-b;
    if(!hull.empty()&&hull.back().m==m){
      if(b>=hull.back().b)return;
      hull.pop_back();}
    Line ln{m,b};
    while(sz(hull)>=2&&
      bad(hull[sz(hull)-2],hull.back(),ln))
      hull.pop_back();
    hull.push_back(ln);}
  // Min/max at x; O(1) amort for x non-dec.
  ll qry(ll x){
    while(sz(hull)>=2&&
      eval(hull[0],x)>=eval(hull[1],x))
      hull.pop_front();
    ll val=eval(hull[0],x);
    return MIN?val:-val;}
  // Min/max at arbitrary x in O(log n).
  ll qryBS(ll x)const{
    int lo=0,hi=sz(hull)-1;
    while(lo<hi){
      int mid=(lo+hi)>>1;
      if(eval(hull[mid],x)>=eval(hull[mid+1],x))
        lo=mid+1;
      else hi=mid;}
    ll val=eval(hull[lo],x);
    return MIN?val:-val;}};
