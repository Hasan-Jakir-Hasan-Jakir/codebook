// Static RMQ; swap min for max or gcd.
// Build O(N log N) time/mem, query O(1).
// 0-indexed [l, r); requires 0 <= l < r <= n.
template<class T>struct RMQ{
  vector<vector<T>>tab;
  RMQ(const vector<T>&a={}){init(a);}
  void init(const vector<T>&a){
    tab.clear();
    int n=sz(a);
    if(!n)return;
    int lg=32-__builtin_clz(n);
    tab.assign(lg,a);
    for(int k=1; k<lg; ++k)
      for(int i=0,half=1<<(k-1);
        i+2*half<=n; ++i)
        tab[k][i]=min(tab[k-1][i],
          tab[k-1][i+half]);}
  // Overlaps two 2^k blocks covering [l, r).
  T qry(int l,int r)const{
    int k=31-__builtin_clz(r-l);
    return min(tab[k][l],tab[k][r-(1<<k)]);}};
