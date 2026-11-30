// [l, r) disjoint intervals (ODT / Chtholly).
// Assign/erase O(log n) amort, get O(log n).
// T needs == (built-in types) to coalesce.
template<class T=int>
struct IntervalSet{
  map<ll,pair<ll,T>>segs;
  static void noop(ll,ll,const T&){}
  IntervalSet()=default;
  IntervalSet(ll l,ll r,T val){assign(l,r,val);}
  auto split(ll x){
    auto it=segs.lower_bound(x);
    if(it!=segs.end()&&it->first==x)return it;
    if(it==segs.begin())return it;
    --it;
    auto&[r,val]=it->second;
    if(r<=x)return next(it);
    ll oldR=r;
    r=x;
    return segs.emplace(
      x,pair{oldR,val}).first;}
  template<class F=void(*)(ll,ll,const T&)>
  void erase(ll l,ll r,F onDel=noop){
    if(l>=r)return;
    auto itR=split(r),itL=split(l);
    for(auto it=itL;it!=itR;++it)
      onDel(it->first,it->second.first,
            it->second.second);
    segs.erase(itL,itR);}
  template<class F=void(*)(ll,ll,const T&)>
  void assign(ll l,ll r,T val,F onDel=noop){
    if(l>=r)return;
    erase(l,r,onDel);
    auto it=segs.emplace(l,pair{r,val}).first;
    if(it!=segs.begin()){
      auto prv=prev(it);
      if(prv->second.first==l&&
         prv->second.second==val)
        prv->second.first=r,
        segs.erase(it),it=prv;}
    auto nxt=next(it);
    if(nxt!=segs.end()&&
       it->second.first==nxt->first&&
       val==nxt->second.second)
      it->second.first=nxt->second.first,
      segs.erase(nxt);}
  template<class F>
  void apply(ll l,ll r,F fn){
    if(l>=r)return;
    auto itR=split(r),itL=split(l);
    for(auto it=itL;it!=itR;++it)
      fn(it->first,it->second.first,
         it->second.second);}
  pair<bool,T>get(ll x)const{
    auto it=segs.upper_bound(x);
    if(it!=segs.begin()&&
       x<(--it)->second.first)
      return{1,it->second.second};
    return{0,{}};}};
