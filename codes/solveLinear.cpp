vvi matInv(vvi v);

vi matMulVec(vvi const&m,vi const&v){
  vi ans(size(m),0);
  for(int i=0;i<size(m);++i){
    for(int j=0;j<size(v);++j){
      ans[i]+=1LL*m[i][j]*v[j];
      ans[i]%=MOD;}
    ans[i]+=(ans[i]<0)*MOD;}
  return ans;}

vi solveLine(vvi const&D,vi const&C){
  vvi I=matInv(D);
  if(empty(I))return vi{};
  return matMulVec(I,C);}