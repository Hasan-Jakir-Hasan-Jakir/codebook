int modPow(i64 b,i64 e);

vvi matInv(vvi v){
  int n=size(v);
  vvi ans(n,vi(n,0));
  for(int i=0;i<n;++i)ans[i][i]=1;
  for(auto&w:v)
    for(int&i:w)
      if((i%=MOD)<0)i+=MOD;
  for(int i=0;i<n;++i){
    int j=i;
    while(j<n&&v[j][i]==0)++j;
    if(j==n)return{};
    swap(v[i],v[j]);
    swap(ans[i],ans[j]);
    i64 inv=modPow(v[i][i],MOD-2);
    for(int c=0;c<n;++c){
      v[i][c]=v[i][c]*inv%MOD;
      ans[i][c]=ans[i][c]*inv%MOD;}
    for(int r=0;r<n;++r){
      if(v[r][i]==0||r==i)continue;
      i64 f=v[r][i];
      v[r][i]=0;
      for(int c=i+1;c<n;++c){
        v[r][c]-=f*v[i][c];
        v[r][c]%=MOD;}
      for(int c=0;c<n;++c){
        ans[r][c]-=f*ans[i][c];
        ans[r][c]%=MOD;}}}
  for(auto&w:ans)
    for(int&i:w)
      if(i%=MOD<0)i+=MOD;
  return ans;}