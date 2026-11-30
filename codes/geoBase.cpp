// 2D point/vec primitives; O(1) ops, O(n log n)
// polarSort. EPS=1e-9; cross > 0 is CCW.
constexpr double EPS=1e-9;
constexpr double PI=3.14159265358979323846;
int sgn(double x){return(x>EPS)-(x<-EPS);}
int sgn(ll x){return(x>0)-(x<0);}

template<class T>struct Point{
  T x=0,y=0;
  Point(T x=0,T y=0):x(x),y(y){}
  Point scale(T k)const{return{x*k,y*k};}
  Point perp()const{return{-y,x};}
  Point neg()const{return{-x,-y};}
  T norm()const{return x*x+y*y;}
  double len()const{
    return sqrt(double(norm()));}
  double ang()const{
    return atan2(double(y),double(x));}
  Point<double>unit()const{
    double d=len(); return{x/d,y/d};}
  Point<double>rot(double a)const{
    double c=cos(a),s=sin(a);
    return{x*c-y*s,x*s+y*c};}};
using Pt=Point<double>;
using Pi=Point<ll>;

template<class T>
Point<T>add(Point<T>a,Point<T>b){
  return{a.x+b.x,a.y+b.y};}

template<class T>
Point<T>sub(Point<T>a,Point<T>b){
  return{a.x-b.x,a.y-b.y};}

template<class T>
T dot(Point<T>a,Point<T>b){
  return a.x*b.x+a.y*b.y;}

template<class T>
T cross(Point<T>a,Point<T>b){
  return a.x*b.y-a.y*b.x;}

template<class T>
T cross(Point<T>o,Point<T>a,Point<T>b){
  return cross(sub(a,o),sub(b,o));}

template<class T>
double dist(Point<T>a,Point<T>b){
  return sub(a,b).len();}

template<class T>
bool eq(Point<T>a,Point<T>b){
  if constexpr(is_floating_point_v<T>)
    return!sgn(a.x-b.x)&&!sgn(a.y-b.y);
  else return a.x==b.x&&a.y==b.y;}

template<class T>
bool lt(Point<T>a,Point<T>b){
  if constexpr(is_floating_point_v<T>)
    return sgn(a.x-b.x)?a.x<b.x:sgn(a.y-b.y)<0;
  else return tie(a.x,a.y)<tie(b.x,b.y);}

template<class T>
int orient(Point<T>a,Point<T>b,Point<T>c){
  return sgn(cross(a,b,c));}

template<class T>bool upper(Point<T>p){
  return sgn(p.y)>0||(!sgn(p.y)&&sgn(p.x)>0);}

// CCW sort around orig from +x; orig first.
template<class T>
void polarSort(vector<Point<T>>&pts,
  Point<T>orig={}){
  sort(all(pts),[&](Point<T>a,Point<T>b){
    a=sub(a,orig),b=sub(b,orig);
    bool zeroA=!sgn(a.x)&&!sgn(a.y);
    bool zeroB=!sgn(b.x)&&!sgn(b.y);
    if(zeroA!=zeroB)return zeroA;
    if(zeroA)return false;
    bool upA=upper(a),upB=upper(b);
    if(upA!=upB)return upA;
    int cr=sgn(cross(a,b));
    return cr?cr>0:a.norm()<b.norm();});}
