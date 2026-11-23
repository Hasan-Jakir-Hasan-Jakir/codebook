struct Pt3 {
  double x = 0, y = 0, z = 0;

  Pt3 operator+(const Pt3& o) const { return {x + o.x, y + o.y, z + o.z}; }
  Pt3 operator-(const Pt3& o) const { return {x - o.x, y - o.y, z - o.z}; }
  Pt3 operator*(double k) const { return {x * k, y * k, z * k}; }
  Pt3 operator/(double k) const { return {x / k, y / k, z / k}; }

  double dot(const Pt3& o) const { return x * o.x + y * o.y + z * o.z; }
  Pt3 cross(const Pt3& o) const {
    return {y * o.z - z * o.y, z * o.x - x * o.z, x * o.y - y * o.x};
  }
  double dist2() const { return dot(*this); }
  double dist() const { return sqrt(dist2()); }
};

inline pair<bool, Pt3> line_plane_inter(const Pt3& p0, const Pt3& p1,
                                        const Pt3& pl_pt, const Pt3& pl_norm) {
  Pt3 dir = p1 - p0;
  double den = dir.dot(pl_norm);
  if (abs(den) < 1e-9) return {false, {}};
  double t = (pl_pt - p0).dot(pl_norm) / den;
  return {true, p0 + dir * t};
}

inline double dist_point_plane(const Pt3& p, const Pt3& pl_pt,
                               const Pt3& pl_norm) {
  return abs((p - pl_pt).dot(pl_norm)) / pl_norm.dist();
}

inline double tetra_volume(const Pt3& a, const Pt3& b, const Pt3& c,
                           const Pt3& d) {
  return abs((b - a).cross(c - a).dot(d - a)) / 6.0;
}

inline double heron_area(double a, double b, double c) {
  double s = 0.5 * (a + b + c);
  return sqrt(max(0.0, s * (s - a) * (s - b) * (s - c)));
}

inline double circumradius(double a, double b, double c) {
  double area = heron_area(a, b, c);
  return area > 1e-12 ? (a * b * c) / (4.0 * area) : 0.0;
}

inline double inradius(double a, double b, double c) {
  double s = 0.5 * (a + b + c);
  return s > 1e-12 ? heron_area(a, b, c) / s : 0.0;
}
