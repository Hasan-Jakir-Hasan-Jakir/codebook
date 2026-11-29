// Requires: modint.cpp
constexpr int NTT_MOD=998244353;
constexpr int NTT_G=3;
using NttMint=ModInt<NTT_MOD>;

template<int M=NTT_MOD,int G=NTT_G>
void ntt(vector<ModInt<M>>&a,bool inv=false){
  using Z=ModInt<M>;
  int n=static_cast<int>(a.size());
  for(int i=1,j=0; i<n; ++i){
    int bit=n>>1;
    for(; j&bit; bit>>=1)j^=bit;
    j^=bit;
    if(i<j)swap(a[i],a[j]);}
  for(int len=2; len<=n; len<<=1){
    Z wlen=Z(G).pow((M-1)/len);
    if(inv)wlen=wlen.inv();
    for(int i=0; i<n; i+=len){
      Z w=1;
      int half=len>>1;
      for(int j=0; j<half; ++j){
        Z u=a[i+j],v=a[i+j+half]*w;
        a[i+j]=u+v;
        a[i+j+half]=u-v;
        w*=wlen;}}}
  if(inv){
    Z inv_n=Z(n).inv();
    for(Z&x:a)x*=inv_n;}}

template<int M=NTT_MOD,int G=NTT_G>
vector<ModInt<M>>poly_mul(vector<ModInt<M>>a,
  vector<ModInt<M>>b){
  if(a.empty()||b.empty())return{};
  int need=
    static_cast<int>(a.size()+b.size())-1;
  int n=1;
  while(n<need)n<<=1;
  a.resize(n);
  b.resize(n);
  ntt<M,G>(a,false);
  ntt<M,G>(b,false);
  for(int i=0; i<n; ++i)a[i]*=b[i];
  ntt<M,G>(a,true);
  a.resize(need);
  return a;}
