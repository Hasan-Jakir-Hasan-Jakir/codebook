// Half-open [l, r) disjoint intervals with
// automatic coalescing (ODT / Chtholly tree).
template<class T=int>
struct IntervalSet{
  struct Seg{
    i64 l,r;
    mutable T v;

    bool operator<(const Seg&o)const{
      return l<o.l;}};
  set<Seg>st;
  IntervalSet()=default;

  IntervalSet(i64 l,i64 r,T v){
    if(l<r)st.insert({l,r,v});}

  auto split(i64 x){
    auto it=st.lower_bound({x,0,T{}});
    if(it!=st.end()&&it->l==x)return it;
    if(it==st.begin())return it;
    --it;
    if(it->r<=x)return next(it);
    i64 l=it->l,r=it->r;
    T v=it->v;
    st.erase(it);
    st.insert({l,x,v});
    return st.insert({x,r,v}).first;}

  template<class F>
  void assign(i64 l,i64 r,T v,F&&on_del){
    if(l>=r)return;
    auto R=split(r),L=split(l);
    for(auto it=L; it!=R; ++it)
      on_del(it->l,it->r,it->v);
    st.erase(L,R);
    auto it=st.insert({l,r,v}).first;
    if(it!=st.begin()){
      auto pv=prev(it);
      if(pv->r==it->l&&pv->v==it->v){
        i64 nl=pv->l;
        st.erase(pv);
        st.erase(it);
        it=st.insert({nl,r,v}).first;}}
    if(next(it)!=st.end()){
      auto nx=next(it);
      if(it->r==nx->l&&it->v==nx->v){
        i64 nl=it->l,nr=nx->r;
        st.erase(nx);
        st.erase(it);
        st.insert({nl,nr,v});}}}

  void assign(i64 l,i64 r,T v){
    assign(l,r,v,[](i64,i64,const T&){});}

  template<class F>
  void erase(i64 l,i64 r,F&&on_del){
    if(l>=r)return;
    auto R=split(r),L=split(l);
    for(auto it=L; it!=R; ++it)
      on_del(it->l,it->r,it->v);
    st.erase(L,R);}

  void erase(i64 l,i64 r){
    erase(l,r,[](i64,i64,const T&){});}

  template<class F>
  void apply(i64 l,i64 r,F&&f){
    if(l>=r)return;
    auto R=split(r),L=split(l);
    for(auto it=L; it!=R; ++it)
      f(it->l,it->r,it->v);}

  pair<bool,T>get(i64 x)const{
    auto it=st.upper_bound({x,0,T{}});
    if(it==st.begin())return{false,T{}};
    --it;
    if(x<it->r)return{true,it->v};
    return{false,T{}};}};