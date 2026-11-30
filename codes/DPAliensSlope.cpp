// Aliens Trick (WQS) & Slope Trick, convex f.
// O(T log R) Aliens; O(log n) SlopeTrick.
// Min f(tgt); fn(pen)={min(f(x)+pen*x),maxX}.
template<class F>
ll aliens(ll tgt,ll lo,ll hi,F&&fn){
  ll best=lo;
  while(lo<=hi){
    ll mid=lo+((hi-lo)>>1);
    if(fn(mid).second>=tgt)best=mid,lo=mid+1;
    else hi=mid-1;}
  return fn(best).first-best*tgt;}

// Piecewise-linear convex f(x) via two heaps.
// O(n) space; ops O(log n), O(1) shift/min.
struct SlopeTrick{
  ll minVal=0,offL=0,offR=0;
  priority_queue<ll>pqL;
  priority_queue<ll,vll,greater<>>pqR;
  ll qry()const{return minVal;}
  // Range [l,r] where f(x)==minVal.
  pll minRng()const{
    return{pqL.empty()?-INF:pqL.top()+offL,
      pqR.empty()?INF:pqR.top()+offR};}
  void addC(ll val){minVal+=val;}
  // Adds max(0,x-pos).
  void addR(ll pos){
    if(pqL.empty()||pos>=pqL.top()+offL)
      pqR.push(pos-offR);
    else{
      pqL.push(pos-offL);
      ll top=pqL.top()+offL;
      pqL.pop(),pqR.push(top-offR);
      minVal+=top-pos;}}
  // Adds max(0,pos-x).
  void addL(ll pos){
    if(pqR.empty()||pos<=pqR.top()+offR)
      pqL.push(pos-offL);
    else{
      pqR.push(pos-offR);
      ll top=pqR.top()+offR;
      pqR.pop(),pqL.push(top-offL);
      minVal+=pos-top;}}
  void addAbs(ll pos){addR(pos),addL(pos);}
  // Drops >0 slopes (prefix min).
  void clearR(){pqR={};}
  // Drops <0 slopes (suffix min).
  void clearL(){pqL={};}
  // g(x)=min_{t in [x-r,x-l]} f(t), l<=r.
  void shift(ll l,ll r){offL+=l,offR+=r;}};

// Adds b into a (small-to-large, clears b).
void merge(SlopeTrick&a,SlopeTrick&b){
  if(sz(a.pqL)+sz(a.pqR)<sz(b.pqL)+sz(b.pqR))
    swap(a,b);
  a.minVal+=b.minVal;
  while(sz(b.pqL))
    a.addL(b.pqL.top()+b.offL),b.pqL.pop();
  while(sz(b.pqR))
    a.addR(b.pqR.top()+b.offR),b.pqR.pop();}
