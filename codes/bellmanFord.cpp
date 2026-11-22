bool relax(bool neg,vvai2 const&adj,vi&d,vi&p){
  bool changed=false;
  for(int u=0; u<size(adj); ++u){
    if(d[u]==INF)continue;
    for(auto[v,w]:adj[u]){
      if(d[v]==-INF)continue;
      if(d[u]==-INF||d[u]+w<d[v]){
        d[v]=(neg||d[u]==-INF)?-INF:d[u]+w;
        if(!neg)p[v]=u;
        changed=true;}}}
  return changed;}

vi bellmanFord(vvai2 const&adj,int s,int t){
  vi dis(size(adj),INF),par(size(adj),-1);
  dis[s]=0;
  bool any=true;
  for(int i=0; i<size(adj)-1&&any; ++i)
    any=relax(false,adj,dis,par);
  for(int i=0; i<size(adj)&&any; ++i)
    any=relax(true,adj,dis,par);
  if(dis[t]==INF||dis[t]==-INF)return{};
  vi ans={t};
  while(ans.back()!=s)
    ans.push_back(par[ans.back()]);
  reverse(all(ans));
  return ans;}
