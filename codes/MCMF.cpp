// Min-cost max-flow via Johnson + Dijkstra.
// O(F E log V), O(VE) SPFA init if neg.
// 0-indexed directed; no neg cycles from s.
struct MCMF{
  struct Edge{int to,rev; ll cap,cost;};
  int n=0;
  bool neg=0;
  vector<vector<Edge>>adj;
  vll pot,dist;
  vi parV,parE;
  MCMF(int n=0):n(n),adj(n),pot(n),dist(n),
    parV(n),parE(n){}
  void add(int u,int v,ll cap,ll cost){
    if(cost<0)neg=1;
    adj[u].push_back({v,sz(adj[v]),cap,cost});
    adj[v].push_back({u,sz(adj[u])-1,0,-cost});}
  // Up to maxFlow; stopPos halts if cost>0.
  pll flow(int s,int t,ll maxFlow=INF,
    bool stopPos=0){
    fill(all(pot),0);
    if(neg){
      // SPFA (SLF) initializes potentials.
      fill(all(pot),INF);
      pot[s]=0;
      vi inQue(n);
      deque<int>que{s};
      inQue[s]=1;
      while(sz(que)){
        int u=que.front();
        que.pop_front(),inQue[u]=0;
        for(auto&e:adj[u])
          if(e.cap>0&&
            pot[u]+e.cost<pot[e.to]){
            pot[e.to]=pot[u]+e.cost;
            if(!inQue[e.to]){
              inQue[e.to]=1;
              if(sz(que)&&
                pot[e.to]<pot[que.front()])
                que.push_front(e.to);
              else que.push_back(e.to);}}}}
    ll totFlow=0,totCost=0;
    while(totFlow<maxFlow){
      fill(all(dist),INF);
      dist[s]=0;
      priority_queue<pll,vpll,greater<>>pq;
      pq.push({0,s});
      while(sz(pq)){
        auto[distU,u]=pq.top();
        pq.pop();
        if(distU!=dist[u])continue;
        for(int i=0; i<sz(adj[u]); ++i){
          auto&e=adj[u][i];
          if(e.cap<=0)continue;
          ll newDist=
            distU+e.cost+pot[u]-pot[e.to];
          if(newDist<dist[e.to])
            dist[e.to]=newDist,parV[e.to]=u,
              parE[e.to]=i,
              pq.push({newDist,e.to});}}
      if(dist[t]==INF)break;
      // Update potentials; pot[t] = path cost.
      for(int i=0; i<n; ++i)
        if(dist[i]<INF)pot[i]+=dist[i];
      if(stopPos&&pot[t]>0)break;
      ll push=maxFlow-totFlow;
      for(int v=t; v!=s; v=parV[v])
        push=min(push,
          adj[parV[v]][parE[v]].cap);
      totFlow+=push,totCost+=push*pot[t];
      for(int v=t; v!=s; v=parV[v]){
        auto&e=adj[parV[v]][parE[v]];
        e.cap-=push,adj[v][e.rev].cap+=push;}}
    return{totFlow,totCost};}};
