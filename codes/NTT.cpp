// Number Theoretic Transform & poly mul.
// O(n log n) time, O(n) space; n=2^k|(M-1).
constexpr ll NTT_MOD=998244353,NTT_G=3;

template<ll M=NTT_MOD,ll G=NTT_G>
void ntt(vll&a,bool invert=0){
  int n=sz(a);
  for(int i=1,j=0; i<n; ++i){
    int b=n>>1;
    for(; j&b; b>>=1)j^=b;
    j^=b;
    if(i<j)swap(a[i],a[j]);}
  for(int l=2; l<=n; l<<=1){
    ll wStep=pw(G,(M-1)/l,M);
    if(invert)wStep=inv(wStep,M);
    for(int i=0; i<n; i+=l){
      ll w=1;
      for(int j=0; j<l/2; ++j){
        ll u=a[i+j],v=mul(a[i+j+l/2],w,M);
        a[i+j]=add(u,v,M);
        a[i+j+l/2]=sub(u,v,M);
        w=mul(w,wStep,M);}}}
  if(invert){
    ll invN=inv(n,M);
    for(ll&x:a)x=mul(x,invN,M);}}

template<ll M=NTT_MOD,ll G=NTT_G>
vll polyMul(vll a,vll b){
  if(a.empty()||b.empty())return{};
  int m=sz(a)+sz(b)-1,n=1;
  while(n<m)n<<=1;
  a.resize(n); b.resize(n);
  ntt<M,G>(a,0); ntt<M,G>(b,0);
  for(int i=0; i<n; ++i)a[i]=mul(a[i],b[i],M);
  ntt<M,G>(a,1);
  a.resize(m);
  return a;}
