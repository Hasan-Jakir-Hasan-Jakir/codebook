// O(n log n) Andrew's hull; O(n) calipers.
// CCW from min (x,y); keepCol=1 keeps edges.
template<class T>
vector<Point<T>>hull(vector<Point<T>>pts,
  bool keepCol=0){
  sort(all(pts),lt<T>);
  pts.erase(unique(all(pts),eq<T>),pts.end());
  int n=sz(pts),lim=keepCol?0:1;
  if(n<=2)return pts;
  vector<Point<T>>res;
  for(int i=0; i<n; ++i){
    while(sz(res)>=2&&orient(
      res[sz(res)-2],res.back(),pts[i])<lim)
      res.pop_back();
    res.push_back(pts[i]);}
  if(keepCol&&sz(res)==n)return res;
  int low=sz(res);
  for(int i=n-2; i>=0; --i){
    while(sz(res)>low&&orient(
      res[sz(res)-2],res.back(),pts[i])<lim)
      res.pop_back();
    res.push_back(pts[i]);}
  res.pop_back();
  return res;}

// Max squared dist on CCW hull in O(n).
template<class T>
T diam2(const vector<Point<T>>&hl){
  int n=sz(hl);
  if(n<=1)return 0;
  T ans=0;
  auto d2=[&](int a,int b){
    return sub(hl[a],hl[b]).norm();};
  for(int i=0,j=1; i<n; ++i){
    int ni=(i+1)%n;
    while(sgn(cross(sub(hl[ni],hl[i]),
      sub(hl[(j+1)%n],hl[j])))>0)j=(j+1)%n;
    int nj=(j+1)%n;
    ans=max({ans,d2(i,j),d2(ni,j),
      d2(i,nj),d2(ni,nj)});}
  return ans;}
