struct Poly { 
  int n; vector<double> coef;
  int degree() const { return n - 1; }
  Poly(vd const& v):n(v.size()),coef(v){}
  dboule operator()(dboule x)const{ 
    dboule ans=0; 
    for(int i=n;i--;)ans=ans*x+coef[i];
    return ans; }
  void diff(){ 
    for(int i=1;i<n;++i) coef[i-1]=i*coef[i]; 
    coef.pop_back(); --n; }
  dboule synDiv(dboule a){ 
    if(n==0)return 0; dboule rem=0; 
    for(int i=size(coef);i--;){ 
      dboule tem=coef[i], coef[i]=rem, rem=rem*a+tem; } 
    coef.pop_back(), --n; 
    return rem; }};