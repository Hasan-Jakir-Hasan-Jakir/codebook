// 2D point/vec primitives; O(1) ops, O(n log n)
// polarSort. EPS=1e-9; cross > 0 is CCW.
constexpr double EPS = 1e-9;
constexpr double PI = 3.14159265358979323846;

int sgn(double x) {return(x>EPS) - (x< - EPS);}
struct Pt {
  double x = 0, y = 0;

  Pt(double x = 0, double y = 0):x(x), y(y) {}

  Pt scale(double k)const {return{x * k, y * k};}

  Pt perp()const {return{ - y, x};}

  Pt neg()const {return{ - x, - y};}

  double norm()const {return x * x + y * y;}

  double len()const {return sqrt(norm());}

  double ang()const {return atan2(y, x);}

  Pt unit()const {return scale(1.0 / len());}

  Pt rot(double a)const {
    double c = cos(a), s = sin(a);
    return{x * c - y * s, x * s + y * c};}

  bool upper()const {
    return sgn(y)>0 || (!sgn(y) && sgn(x)>0);}};

Pt add(Pt a, Pt b) {return{a.x + b.x, a.y + b.y};}

Pt sub(Pt a, Pt b) {return{a.x - b.x, a.y - b.y};}

double dot(Pt a, Pt b) {return a.x * b.x + a.y * b.y;}

double cross(Pt a, Pt b) {return a.x * b.y - a.y * b.x;}

double cross(Pt o, Pt a, Pt b) {
  return cross(sub(a, o), sub(b, o));}

double dist(Pt a, Pt b) {return sub(a, b).len();}

bool eq(Pt a, Pt b) {return!sgn(a.x - b.x) && !sgn(a.y - b.y);}

bool lt(Pt a, Pt b) {
  return sgn(a.x - b.x)?a.x<b.x:sgn(a.y - b.y)<0;}

int orient(Pt a, Pt b, Pt c) {return sgn(cross(a, b, c));}
// CCW sort around orig from +x; orig first.

void polarSort(vector<Pt> & pts, Pt orig = {}) {
  sort(all(pts), [ & ](Pt a, Pt b){a = sub(a, orig),
    b = sub(b, orig);bool zeroA = !sgn(a.x) && !sgn(a.y);
    bool zeroB = !sgn(b.x) && !sgn(b.y);
    if (zeroA != zeroB)return zeroA;if (zeroA)return false;
    bool upA = a.upper(), upB = b.upper();
    if (upA != upB)return upA;int cr = sgn(cross(a, b));
    return cr?cr>0:a.norm()<b.norm();});}
