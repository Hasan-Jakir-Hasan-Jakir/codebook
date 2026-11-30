// Closest pair O(n log n) & Pick's O(n) on Pi.
// closestPair needs n>=2; picks needs n>=3.
pair<Pi,Pi>closestPair(vector<Pi>pts){
  sort(all(pts),lt<ll>);
  for(int i=0;i+1<sz(pts);++i)
    if(eq(pts[i],pts[i+1]))
      return{pts[i],pts[i+1]};
  using i128=__int128;
  auto dist2=[](Pi a,Pi b){
    Pi dif=sub(a,b);
    return i128(dif.x)*dif.x+
      i128(dif.y)*dif.y;};
  set<pll>active;
  i128 best=i128(1)<<125;
  pair<Pi,Pi>ans{pts[0],pts[1]};
  ll lim=INF;
  for(int i=0,j=0;i<sz(pts);++i){
    while(j<i&&pts[i].x-pts[j].x>=lim)
      active.erase({pts[j].y,pts[j].x}),++j;
    auto it=
      active.lower_bound({pts[i].y-lim,-INF});
    for(;it!=active.end()&&
        it->first<=pts[i].y+lim;++it){
      Pi cur{it->second,it->first};
      i128 d2=dist2(pts[i],cur);
      if(d2<best){
        best=d2;ans={cur,pts[i]};
        lim=ll(ceil(
          sqrt((long double)best)))+1;}}
    active.insert({pts[i].y,pts[i].x});}
  return ans;}

// Returns {interior, boundary} lattice pts.
pll picks(const vector<Pi>&poly){
  int n=sz(poly);
  ll area2=0,bnd=0;
  for(int i=0;i<n;++i){
    Pi nxt=poly[(i+1)%n];
    area2+=cross(poly[i],nxt);
    Pi dif=sub(nxt,poly[i]);
    bnd+=gcd(dif.x,dif.y);}
  area2=abs(area2);
  return{(area2-bnd+2)/2,bnd};}
