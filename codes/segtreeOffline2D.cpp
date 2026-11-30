// Axis-aligned rectangle union area/perimeter.
// Y-compressed sweep segtree: O(n log n) time,
// O(n) space. Rects {x1,y1,x2,y2}; skips empty.
ll rectSweep(const vector<array<ll,4>>&rects,
  bool perim){
  vll ys;
  struct Event{ll x,y1,y2; int delta;};
  vector<Event>events;
  for(auto[x1,y1,x2,y2]:rects){
    if(x1>=x2||y1>=y2)continue;
    ys.push_back(y1),ys.push_back(y2);
    events.push_back({x1,y1,y2,1});
    events.push_back({x2,y1,y2,-1});}
  if(events.empty())return 0;
  sort(all(ys));
  ys.erase(unique(all(ys)),ys.end());
  int m=sz(ys)-1;
  vi cnt(4*m);
  vll covLen(4*m);
  auto upd=[&](auto&self,int u,int l,int r,
    int ql,int qr,int delta)->void{
    if(ql>=r||qr<=l)return;
    if(ql<=l&&r<=qr)cnt[u]+=delta;
    else{
      int mid=(l+r)>>1;
      self(self,u<<1,l,mid,ql,qr,delta);
      self(self,u<<1|1,mid,r,ql,qr,delta);}
    covLen[u]=cnt[u]?ys[r]-ys[l]:
      (r-l==1?0:covLen[u<<1]+covLen[u<<1|1]);};
  // +1 before -1 so touching edges merge.
  sort(all(events),
    [](const Event&a,const Event&b){
      return a.x!=b.x?a.x<b.x:
        a.delta>b.delta;});
  auto yIdx=[&](ll y){return int(
    lower_bound(all(ys),y)-ys.begin());};
  ll ans=0,prevX=events[0].x;
  int i=0,n=sz(events);
  auto step=[&](){
    auto&ev=events[i++];
    upd(upd,1,0,m,yIdx(ev.y1),yIdx(ev.y2),
      ev.delta);};
  while(i<n){
    ll curX=events[i].x;
    if(!perim){
      ans+=(curX-prevX)*covLen[1],prevX=curX;
      while(i<n&&events[i].x==curX)step();
    }else{
      ll before=covLen[1];
      while(i<n&&events[i].x==curX&&
        events[i].delta==1)step();
      ll after=covLen[1];
      ans+=after-before;
      while(i<n&&events[i].x==curX)step();
      ans+=after-covLen[1];}}
  return ans;}

ll rectArea(const vector<array<ll,4>>&rects){
  return rectSweep(rects,0);}

ll rectPerim(const vector<array<ll,4>>&rects){
  vector<array<ll,4>>flipped;
  flipped.reserve(sz(rects));
  for(auto[x1,y1,x2,y2]:rects)
    flipped.push_back({y1,x1,y2,x2});
  return rectSweep(rects,1)+
    rectSweep(flipped,1);}
