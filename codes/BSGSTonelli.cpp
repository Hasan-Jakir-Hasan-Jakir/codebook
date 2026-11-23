inline i64 bsgs_pow(i64 a, i64 e, i64 m) {
  a %= m;
  if (a < 0) a += m;
  i64 r = 1 % m;
  while (e > 0) {
    if (e & 1) r = static_cast<i64>(__int128_t(r) * a % m);
    a = static_cast<i64>(__int128_t(a) * a % m);
    e >>= 1;
  }
  return r;
}

// Smallest x >= 0 with a^x === b (mod m), or -1 if none.
inline i64 discrete_log(i64 a, i64 b, i64 m) {
  a = (a % m + m) % m;
  b = (b % m + m) % m;
  if (m == 1 || b == 1) return 0;
  i64 k = 1, add = 0;
  while (true) {
    i64 g = gcd(a, m);
    if (g == 1) break;
    if (b == k) return add;
    if (b % g != 0) return -1;
    b /= g;
    m /= g;
    k = static_cast<i64>(__int128_t(k) * (a / g) % m);
    ++add;
  }
  if (b == k) return add;
  i64 n = static_cast<i64>(sqrt(static_cast<long double>(m))) + 1;
  unordered_map<i64, i64> mp;
  mp.reserve(static_cast<size_t>(n) + 1);
  i64 cur = b;
  for (i64 q = 0; q < n; ++q) {
    mp[cur] = q;
    cur = static_cast<i64>(__int128_t(cur) * a % m);
  }
  i64 step = bsgs_pow(a, n, m);
  cur = k;
  for (i64 p = 1; p <= n; ++p) {
    cur = static_cast<i64>(__int128_t(cur) * step % m);
    auto it = mp.find(cur);
    if (it != mp.end()) return add + p * n - it->second;
  }
  return -1;
}

// Primitive root modulo prime p.
inline i64 primitive_root(i64 p) {
  if (p == 2) return 1;
  i64 phi = p - 1, tmp = phi;
  v64 pf;
  for (i64 d = 2; d * d <= tmp; ++d) {
    if (tmp % d == 0) {
      pf.push_back(d);
      while (tmp % d == 0) tmp /= d;
    }
  }
  if (tmp > 1) pf.push_back(tmp);
  for (i64 g = 2; g < p; ++g) {
    bool ok = true;
    for (i64 q : pf) {
      if (bsgs_pow(g, phi / q, p) == 1) {
        ok = false;
        break;
      }
    }
    if (ok) return g;
  }
  return -1;
}

// Tonelli-Shanks: x with x^2 === a (mod p) for prime p, or -1 if non-residue.
inline i64 mod_sqrt(i64 a, i64 p) {
  a = (a % p + p) % p;
  if (a == 0) return 0;
  if (p == 2) return a;
  if (bsgs_pow(a, (p - 1) / 2, p) != 1) return -1;
  if (p % 4 == 3) return bsgs_pow(a, (p + 1) / 4, p);
  i64 q = p - 1;
  int s = 0;
  while ((q & 1) == 0) q >>= 1, ++s;
  i64 z = 2;
  while (bsgs_pow(z, (p - 1) / 2, p) != p - 1) ++z;
  int m = s;
  i64 c = bsgs_pow(z, q, p);
  i64 t = bsgs_pow(a, q, p);
  i64 r = bsgs_pow(a, (q + 1) / 2, p);
  while (t != 1) {
    int i = 1;
    i64 tt = static_cast<i64>(__int128_t(t) * t % p);
    while (tt != 1) {
      tt = static_cast<i64>(__int128_t(tt) * tt % p);
      ++i;
    }
    i64 b = bsgs_pow(c, i64(1) << (m - i - 1), p);
    m = i;
    c = static_cast<i64>(__int128_t(b) * b % p);
    t = static_cast<i64>(__int128_t(t) * c % p);
    r = static_cast<i64>(__int128_t(r) * b % p);
  }
  return r;
}
