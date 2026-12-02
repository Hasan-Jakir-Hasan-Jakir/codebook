// 3D geometry & triangle formulas; all O(1).
// Uses fixed 1e-9 / 1e-12 degeneracy epsilons.
struct Pt3 {
  double x = 0, y = 0, z = 0;

  Pt3 operator + (Pt3 o)const {
    return{x + o.x, y + o.y, z + o.z};}

  Pt3 operator - (Pt3 o)const {
    return{x - o.x, y - o.y, z - o.z};}

  Pt3 operator * (double k)const {return{x * k, y * k, z * k};}

  Pt3 operator / (double k)const {return{x / k, y / k, z / k};}

  Pt3 operator - ()const {return{ - x, - y, - z};}

  double dot(Pt3 o)const {return x * o.x + y * o.y + z * o.z;}

  Pt3 cross(Pt3 o)const {
    return{y * o.z - z * o.y, z * o.x - x * o.z,
      x * o.y - y * o.x};}

  double dist2()const {return dot(* this);}

  double dist()const {return sqrt(dist2());}};
// Line (a, b) & plane (p, n) inter;
// returns {0, {}} if parallel (< 1e-9).

pair<bool, Pt3>line_plane_inter(Pt3 a, Pt3 b, Pt3 p, Pt3 n) {
  Pt3 d = b - a;
  double den = d.dot(n);
  if (abs(den)<1e-9)return{0, {}};
  return{1, a + d * ((p - a).dot(n) / den)};}
// Distance from q to plane (p, n) (n != 0).

double dist_pt_plane(Pt3 q, Pt3 p, Pt3 n) {
  return abs((q - p).dot(n)) / n.dist();}
// Volume of tetrahedron (a, b, c, d).

double tetra_volume(Pt3 a, Pt3 b, Pt3 c, Pt3 d) {
  return abs((b - a).cross(c - a).dot(d - a)) / 6.0;}
// Triangle area from sides (a, b, c) via Heron.

double heron_area(double a, double b, double c) {
  double s = 0.5 * (a + b + c);
  return sqrt(max(0.0, s * (s - a) * (s - b) * (s - c)));}
// Circumradius R = abc/(4A); 0 if A <= 1e-12.

double circumradius(double a, double b, double c) {
  double area = heron_area(a, b, c);
  return area>1e-12?(a * b * c) / (4.0 * area):0.0;}
// Inradius r = A/s; 0 if semiperim s <= 1e-12.

double inradius(double a, double b, double c) {
  double s = 0.5 * (a + b + c);
  return s>1e-12?heron_area(a, b, c) / s:0.0;}
