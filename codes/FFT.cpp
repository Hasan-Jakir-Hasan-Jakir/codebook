// Cooley-Tukey FFT & 2-in-1 integer poly mul.
// Time: O(n log n), Space: O(n).
// Precision: double (53-bit); safe |res|<1e14.
using cd=complex<double>;

// In-place DFT/IDFT; |poly| is a power of 2.
void fft(vector<cd>&poly,bool invert=0){
  int n=sz(poly);
  for(int i=1,j=0; i<n; ++i){
    int bit=n>>1;
    for(; j&bit; bit>>=1)j^=bit;
    j^=bit;
    if(i<j)swap(poly[i],poly[j]);}
  double pi=acos(-1);
  for(int len=2; len<=n; len<<=1){
    double ang=2*pi/len*(invert?-1:1);
    cd wStep(cos(ang),sin(ang));
    for(int i=0; i<n; i+=len){
      cd w=1;
      for(int j=0; j<len/2; ++j){
        cd lo=poly[i+j],hi=poly[i+j+len/2]*w;
        poly[i+j]=lo+hi;poly[i+j+len/2]=lo-hi;
        w*=wStep;}}}
  if(invert)
    for(cd&x:poly)x/=n;}

// 2-in-1 real FFT poly mul (uses llround).
vll conv(const vll&a,const vll&b){
  if(a.empty()||b.empty())return{};
  int m=sz(a)+sz(b)-1,n=1;
  while(n<m)n<<=1;
  vector<cd>in(n),out(n);
  for(int i=0; i<sz(a); ++i)in[i].real(a[i]);
  for(int i=0; i<sz(b); ++i)in[i].imag(b[i]);
  fft(in);
  for(int i=0; i<n; ++i){
    int j=(n-i)&(n-1);
    out[i]=(in[i]*in[i]-conj(in[j]*in[j]))
      *cd(0,-.25);}
  fft(out,1);
  vll res(m);
  for(int i=0; i<m; ++i)
    res[i]=llround(out[i].real());
  return res;}
