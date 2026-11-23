constexpr double EPS = 1e-9;
constexpr double PI = 3.14159265358979323846;

inline int sgn(double x) { return (x > EPS) - (x < -EPS); }
inline int sgn(i64 x) { return (x > 0) - (x < 0); }

template <class T>
struct P {
  T x{}, y{};

  P() = default;
  P(T x, T y) : x(x), y(y) {}

  P operator+(const P& o) const { return {x + o.x, y + o.y}; }
  P operator-(const P& o) const { return {x - o.x, y - o.y}; }
  P operator*(T k) const { return {x * k, y * k}; }
  P operator/(T k) const { return {x / k, y / k}; }
  P operator-() const { return {-x, -y}; }

  bool operator==(const P& o) const {
    if constexpr (is_floating_point_v<T>)
      return sgn(x - o.x) == 0 && sgn(y - o.y) == 0;
    else return x == o.x && y == o.y;
  }
  bool operator!=(const P& o) const { return !(*this == o); }
  bool operator<(const P& o) const {
    if constexpr (is_floating_point_v<T>)
      return sgn(x - o.x) ? x < o.x : sgn(y - o.y) < 0;
    else return x != o.x ? x < o.x : y < o.y;
  }

  T dot(const P& o) const { return x * o.x + y * o.y; }
  T cross(const P& o) const { return x * o.y - y * o.x; }
  T cross(const P& a, const P& b) const { return (a - *this).cross(b - *this); }
  T dist2() const { return x * x + y * y; }
  double dist() const { return sqrt(static_cast<double>(dist2())); }
  double angle() const {
    return atan2(static_cast<double>(y), static_cast<double>(x));
  }
  P perp() const { return {-y, x}; }
  P<double> unit() const {
    double d = dist();
    return {x / d, y / d};
  }
  P<double> rot(double a) const {
    double c = cos(a), s = sin(a);
    return {x * c - y * s, x * s + y * c};
  }
};

using Pt = P<double>;
using Pi = P<i64>;

template <class T>
int orient(const P<T>& a, const P<T>& b, const P<T>& c) {
  return sgn(a.cross(b, c));
}

template <class T>
bool upper_half(const P<T>& p) {
  return sgn(p.y) > 0 || (sgn(p.y) == 0 && sgn(p.x) > 0);
}

template <class T>
void polar_sort(vector<P<T>>& pts, const P<T>& orig = P<T>{}) {
  sort(all(pts), [&](const P<T>& a, const P<T>& b) {
    P<T> da = a - orig, db = b - orig;
    bool za = (sgn(da.x) == 0 && sgn(da.y) == 0);
    bool zb = (sgn(db.x) == 0 && sgn(db.y) == 0);
    if (za != zb) return za;
    if (za && zb) return false;
    bool ha = upper_half(da), hb = upper_half(db);
    if (ha != hb) return ha;
    int c = sgn(da.cross(db));
    return c != 0 ? c > 0 : da.dist2() < db.dist2();
  });
}
