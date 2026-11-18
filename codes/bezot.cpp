constexpr int MOD=998244353;

ai3 bezot(int a,int b){
  int x=1,y=a/b,g=a-y*b;
  while(g!=0){
    int k=-b/g;
    x*=k;
    y=1+y*k;
    g=b-k*g;}
  return{g,x,y};}

int modInv(int a,int m){
  auto[x,y,g]=bezot(a,m);
  return g==1?x:0;}
