vvi matMul(vvi const&x,vvi const&y){
  vvi ans(size(x),vi(size(y[0]),0));
  for(int i=0; i<size(x); ++i)
    for(int k=0; k<size(y); ++k)
      for(int j=0; j<size(y[0]); ++j){
        ans[i][j]+=1LL*x[i][k]*y[k][j];
        ans[i][j]%=MOD;}
  for(auto&v:ans)
    for(int&i:v)i+=(i<0)*MOD;
  return ans;}
