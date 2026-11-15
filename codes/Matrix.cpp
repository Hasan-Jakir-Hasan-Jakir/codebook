using i64=long long; using vvi=vector<vector<int>>;
using vi=vector<int>; constexpr int MOD=1e9+7;
int modPow(i64 b, int e);
vvi matMul(vvi const &x, vvi const &y){
// x and y are non-empty and size(x[0])==size(y)
 vvi ans(size(x), vi(size(y[0])));
 for(int i=0;i<size(x);++i) 
 for(int k=0;k<size(y);++k)
   for(int j=0;j<size(y[0]);++j)
    ans[i][j]=(ans[i][j]+1LL*x[i][k]*y[k][j])%MOD;
 for(auto &&v:ans) for(auto &&i:v) if(i<0) i+=MOD;
  return ans; }
i64 matDet(vvi v){// v is non-empty and square
 int n=size(v); for(auto &&w:v) for(auto &&i:w){
  i %= MOD; if(i<0) i+=MOD; }
 i64 ans=1; for(int i=0; i<n; ++i){ int j=i;
  for(;j<n&&v[j][i]==0; ++j); if(j==n) return 0;
   if(j != i){ swap(v[i], v[j]); ans=MOD - ans; }
   ans=ans*v[i][i]%MOD; 
   i64 inv=modPow(v[i][i], MOD - 2);
   for(int r=i+1; r<n; ++r){ 
    if(v[r][i]==0) continue; 
    i64 factor=v[r][i]*inv%MOD;
     for(int c=i+1; c<n; ++c){
      v[r][c]=(v[r][c] - factor*v[i][c])%MOD;
      if(v[r][c]<0) v[r][c]+=MOD; }}}
 return ans; }
vvi matInv(vvi v){// v is non-empty and square;
 int n=size(v); vvi ans(n, vi(n, 0));
 for(int i=0; i<n; ++i) ans[i][i]=1;
 for(auto &&w:v) for(auto &&i:w){ 
  i %= MOD; if(i<0) i+=MOD; }
 for(int i=0;i<n;++i){ int j=i;
  for(;j<n&&v[j][i]==0;++j); if(j==n) return {};
  swap(v[i], v[j]); swap(ans[i], ans[j]);
  i64 inv=modPow(v[i][i], MOD - 2);
  for(int c=i;c<n;++c) v[i][c]=v[i][c]*inv%MOD;
  for(int c=0;c<n;++c) ans[i][c]=ans[i][c]*inv%MOD;
  for(int r=0;r<n;++r){ if(v[r][i]==0||r==i) 
   continue; for(int c=i+1; c<n; ++c) 
   v[r][c]=(v[r][c]-LL*v[r][i]*v[i][c])%MOD;
   for(int c=0; c<n; ++c)
    ans[r][c]=(ans[r][c]-LL*v[r][i]*ans[i][c])%MOD;
    v[r][i]=0; }
 }
 for(auto &&w:ans) for(auto &&i:w){ 
  i %= MOD; if(i<0) i+=MOD; } return ans; }
vi matMulVec(vvi const &m, vi const &v)
// both non-empty, size(m[0])==size(v)
{
  vi ans(size(m), 0);
  for(int i=0; i<size(m); ++i){
    for(int j=0; j<size(v); ++j)
      ans[i]=(ans[i]+1LL*m[i][j]*v[j])%MOD;
    if(ans[i]<0) ans[i]+=MOD;
  }
  return ans;
}
vi solveLinear(vvi const &data, vi const &con)
// both non-empty(), data is square and size(data) ==
// size(con)
{
  vvi inv=matInv(data);
  if(inv.empty()) return {};
  return matMulVec(inv, con);
}