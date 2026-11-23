// Returns {g, x, y} with a*x + b*y = g = gcd(|a|, |b|) >= 0.
inline array<i64, 3> extgcd(i64 a, i64 b) {
  i64 x = 1, y = 0, x1 = 0, y1 = 1;
  while (b != 0) {
    i64 q = a / b;
    tie(x, x1) = pair(x1, x - q * x1);
    tie(y, y1) = pair(y1, y - q * y1);
    tie(a, b) = pair(b, a - q * b);
  }
  if (a < 0) a = -a, x = -x, y = -y;
  return {a, x, y};
}

inline bool linear_diophantine(i64 a, i64 b, i64 c, i64& x, i64& y, i64& g) {
  if (a == 0 && b == 0) {
    g = 0;
    if (c != 0) return false;
    x = y = 0;
    return true;
  }
  auto [g0, xg, yg] = extgcd(a, b);
  g = g0;
  if (c % g != 0) return false;
  if (b == 0) {
    x = c / a;
    y = 0;
  } else {
    i64 step = abs(b / g);
    x = static_cast<i64>((__int128_t(xg) * (c / g) % step + step) % step);
    y = static_cast<i64>((__int128_t(c) - __int128_t(a) * x) / b);
  }
  return true;
}

// Solves x === r1 (mod m1), x === r2 (mod m2). Returns {r, lcm} or {0, -1}.
inline a64_2 crt(i64 r1, i64 m1, i64 r2, i64 m2) {
  r1 = (r1 % m1 + m1) % m1;
  r2 = (r2 % m2 + m2) % m2;
  auto [g, p, q] = extgcd(m1, m2);
  if ((r2 - r1) % g != 0) return {0, -1};
  __int128_t lcm = static_cast<__int128_t>(m1) / g * m2;
  __int128_t k = static_cast<__int128_t>(r2 - r1) / g * p % (m2 / g);
  __int128_t r = (r1 + k * m1) % lcm;
  if (r < 0) r += lcm;
  return {static_cast<i64>(r), static_cast<i64>(lcm)};
}

inline a64_2 crt_all(const v64& r, const v64& m) {
  i64 cur_r = 0, cur_m = 1;
  for (size_t i = 0; i < r.size(); ++i) {
    auto [nr, nm] = crt(cur_r, cur_m, r[i], m[i]);
    if (nm == -1) return {0, -1};
    cur_r = nr;
    cur_m = nm;
  }
  return {cur_r, cur_m};
}
