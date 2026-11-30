// Functional graph (out-deg 1, 0-indexed).
// Build O(N log maxK), jump/jumpSum O(log k).
// Optional wt[u] for u->nxt[u]; tail cycId=-1.
struct FuncGraph{
  int n=0,lg=0;
  // dist = steps to cycle (0 on cycle).
  vi nxt,cycId,cycPos,dist,root;
  vvi cycles,up;
  vvll sum;
  bool hasWt=0;
  FuncGraph(){}
  FuncGraph(const vi&to,const vll&wt={},
    ll maxK=1LL<<30){build(to,wt,maxK);}
  void build(const vi&to,const vll&wt={},
    ll maxK=1LL<<30){
    nxt=to,n=sz(nxt),hasWt=!wt.empty();
    vi inDeg(n,0),que;
    for(int u=0;u<n;++u)++inDeg[nxt[u]];
    for(int u=0;u<n;++u)
      if(!inDeg[u])que.push_back(u);
    for(int i=0;i<sz(que);++i)
      if(!--inDeg[nxt[que[i]]])
        que.push_back(nxt[que[i]]);
    cycId=cycPos=root=vi(n,-1);
    dist.assign(n,0);
    cycles.clear();
    for(int u=0;u<n;++u)
      if(inDeg[u]&&cycId[u]==-1){
        int id=sz(cycles);
        vi cyc;
        for(int v=u;cycId[v]==-1;v=nxt[v])
          cycId[v]=id,cycPos[v]=sz(cyc),
          root[v]=v,cyc.push_back(v);
        cycles.push_back(move(cyc));}
    for(int i=sz(que)-1;i>=0;--i){
      int u=que[i];
      dist[u]=dist[nxt[u]]+1;
      root[u]=root[nxt[u]];}
    lg=64-__builtin_clzll(max(1LL,maxK));
    up.assign(lg,nxt);
    if(hasWt)sum.assign(lg,wt);
    else sum.clear();
    for(int k=1;k<lg;++k)
      for(int u=0;u<n;++u){
        int mid=up[k-1][u];
        up[k][u]=up[k-1][mid];
        if(hasWt)sum[k][u]=
          sum[k-1][u]+sum[k-1][mid];}}
  int jump(int u,ll k)const{
    for(int bit=0;k>0&&bit<lg;++bit,k>>=1)
      if(k&1)u=up[bit][u];
    return u;}
  ll jumpSum(int u,ll k)const{
    if(!hasWt)return 0;
    ll res=0;
    for(int bit=0;k>0&&bit<lg;++bit,k>>=1)
      if(k&1)res+=sum[bit][u],u=up[bit][u];
    return res;}};
