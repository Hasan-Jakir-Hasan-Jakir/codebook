// Divide & Conquer DP: k parts of [0,n).
// O(kn log n) time, O(n) space; QI cost(l,r).
// Returns dp[0..n] (INF if i<k).
template<class Fn>
vll dncDP(int k,int n,Fn&&cost){
  vll cur(n+1,INF),nxt(n+1,INF);
  cur[0]=0;
  for(int step=1; step<=k; ++step){
    fill(all(nxt),INF);
    auto rec=[&](auto&self,int l,int r,int lo,
      int hi)->void{
      if(l>r)return;
      int mid=(l+r)>>1,opt=lo;
      ll best=INF;
      for(int j=lo; j<=min(mid-1,hi); ++j)
        if(cur[j]<INF){
          ll val=cur[j]+cost(j,mid);
          if(val<best)best=val,opt=j;}
      nxt[mid]=best;
      self(self,l,mid-1,lo,opt);
      self(self,mid+1,r,opt,hi);};
    rec(rec,step,n,step-1,n-1);
    swap(cur,nxt);}
  return cur;}

// Knuth DP on [0,n); cost(l,r) QI + mono.
// dp[l][r]=min(dp[l][m]+dp[m][r])+cost(l,r).
// O(n^2) time/space; returns {dp[0][n],opt}.
template<class Fn>
pair<ll,vvi>knuthDP(int n,Fn&&cost){
  vvll dp(n+1,vll(n+1));
  vvi opt(n+1,vi(n+1));
  for(int i=0; i<n; ++i)opt[i][i+1]=i;
  for(int len=2; len<=n; ++len)
    for(int l=0; l+len<=n; ++l){
      int r=l+len;
      ll&best=dp[l][r];
      best=INF;
      int lo=max(l+1,opt[l][r-1]);
      int hi=min(r-1,opt[l+1][r]);
      ll base=cost(l,r);
      for(int mid=lo; mid<=hi; ++mid){
        ll val=dp[l][mid]+dp[mid][r]+base;
        if(val<best)best=val,opt[l][r]=mid;}}
  return{dp[0][n],opt};}
