//Mod is not a pain in the ass anymore
struct Mint{
  i64 val;

  Mint(i64 v):val(v){}

  Mint operator+(Mint b){
    return Mint((val+b.val)%MOD);}

  Mint operator-(Mint b){
    b.val=(val-b.val)%MOD:b.val+=(b.val<0)*MOD;
    return b;}

  Mint operator*(Mint b){
    return Mint(val*b.val%MOD);}

  Mint operator/(Mint b){
    //TS log(MOD)
    return Mint(val*modPOw(b,MOD-2)%MOD);}
  //a^b mod MOD

  Mint operator^(Mint b){
    //TS log(b)
    return Mint(modPow(val,b));}};
