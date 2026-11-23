inline uint64_t mul_u64(uint64_t a, uint64_t b, uint64_t m) {
  return static_cast<uint64_t>(__uint128_t(a) * b % m);
}

inline uint64_t pow_u64(uint64_t a, uint64_t e, uint64_t m) {
  uint64_t r = 1 % m;
  a %= m;
  while (e > 0) {
    if (e & 1) r = mul_u64(r, a, m);
    a = mul_u64(a, a, m);
    e >>= 1;
  }
  return r;
}

inline bool is_prime(uint64_t n) {
  if (n < 2) return false;
  if (n == 2 || n == 3) return true;
  if (n % 2 == 0 || n % 3 == 0) return false;
  static constexpr uint64_t A[] = {2, 325, 9375, 28178, 450775, 9780504, 1795265022};
  int s = __builtin_ctzll(n - 1);
  uint64_t d = (n - 1) >> s;
  for (uint64_t a : A) {
    if (a % n == 0) continue;
    uint64_t p = pow_u64(a, d, n);
    if (p == 1 || p == n - 1) continue;
    bool ok = false;
    for (int r = 1; r < s; ++r) {
      p = mul_u64(p, p, n);
      if (p == n - 1) {
        ok = true;
        break;
      }
    }
    if (!ok) return false;
  }
  return true;
}

inline uint64_t pollard(uint64_t n) {
  if ((n & 1) == 0) return 2;
  auto f = [n](uint64_t x) { return mul_u64(x, x, n) + 1; };
  uint64_t x = 0, y = 0, t = 30, prd = 2, i = 1, q;
  while (t++ % 40 || gcd(prd, n) == 1) {
    if (x == y) x = ++i, y = f(x);
    uint64_t diff = x > y ? x - y : y - x;
    if ((q = mul_u64(prd, diff, n))) prd = q;
    x = f(x);
    y = f(f(y));
  }
  return gcd(prd, n);
}

inline vector<uint64_t> factorize(uint64_t n) {
  if (n <= 1) return {};
  vector<uint64_t> res, st{n};
  while (!st.empty()) {
    uint64_t cur = st.back();
    st.pop_back();
    if (cur == 1) continue;
    if (is_prime(cur)) {
      res.push_back(cur);
      continue;
    }
    uint64_t d = pollard(cur);
    st.push_back(d);
    st.push_back(cur / d);
  }
  sort(all(res));
  return res;
}

inline vector<pair<uint64_t, int>> factorize_grouped(uint64_t n) {
  auto pf = factorize(n);
  vector<pair<uint64_t, int>> res;
  for (uint64_t p : pf) {
    if (res.empty() || res.back().first != p) res.push_back({p, 1});
    else ++res.back().second;
  }
  return res;
}

inline vector<uint64_t> all_divisors(uint64_t n) {
  vector<uint64_t> divs{1};
  for (auto [p, cnt] : factorize_grouped(n)) {
    size_t sz = divs.size();
    uint64_t pw = 1;
    for (int c = 0; c < cnt; ++c) {
      pw *= p;
      for (size_t i = 0; i < sz; ++i) divs.push_back(divs[i] * pw);
    }
  }
  sort(all(divs));
  return divs;
}
