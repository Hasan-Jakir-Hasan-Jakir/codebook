struct LCA{
  int R,C,root,timer=0;
  v64 depth,in,out;
  vv64 up;

  LCA(const vv64&adj,int r=0){
    root=r;
    R=size(adj);
    C=32-__builin_clz(R);
    depth.assign(R,0);
    in.assign(R,0);
    out.assign(R,0);
    up.assign(R,v64(C,root));
    dfs(root,root,adj);
    for(int i=1; i<C; ++i)
      for(int j=0; j<R; ++j)
        up[j][i]=up[up[j][i-1]][i-1];}

  void dfs(int u,int p,const vv64&adj){
    in[u]=timer++;
    up[u][0]=p;
    for(int v:adj[u])
      if(v!=p){
        depth[v]=depth[u]+1;
        dfs(v,u,adj);}
    out[u]=timer-1;}

  bool isAnc(int u,int v)const{
    return in[u]<=in[v]&&in[v]<=out[u];}

  int lca(int u,int v)const{
    if(isAnc(u,v))return u;
    if(isAnc(v,u))return v;
    for(int i=C-1; i>=0; --i)
      if(!isAnc(up[u][i],v))u=up[u][i];
    return up[u][0];}

  int lca(int u,int v,int r)const{
    return lca(u,r)^lca(v,r)^lca(u,v);}

  int kth(int u,int k)const{
    if(k<0||k>depth[u])return-1;
    while(k){
      u=up[u][__builin_ctz(k)];
      k&=k-1;}
    return u;}

  int dist(int u,int v)const{
    return depth[u]+depth[v]-2*depth[lca(u,v)];}

  int jump(int u,int v,int k)const{
    if(k<0)return-1;
    int w=lca(u,v);
    int du=depth[u]-depth[w];
    if(k==du)return w;
    if(k<du)return kth(u,k);
    int dv=depth[v]-depth[w];
    if(k>du+dv)return-1;
    return kth(v,du+dv-k);}};
