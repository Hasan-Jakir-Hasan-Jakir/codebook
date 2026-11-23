struct RollingHash {
  static constexpr i64 M1 = 1000000007, M2 = 1000000009;

  static a64_2 init_bases() {
    mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
    return {uniform_int_distribution<i64>(256, 1000000000)(rng),
            uniform_int_distribution<i64>(256, 1000000000)(rng)};
  }

  inline static const a64_2 BASES = init_bases();
  inline static v64 p1{1}, p2{1};

  static void ensure_pow(int n) {
    while (static_cast<int>(p1.size()) <= n) {
      p1.push_back(p1.back() * BASES[0] % M1);
      p2.push_back(p2.back() * BASES[1] % M2);
    }
  }

  v64 h1, h2;

  RollingHash() = default;
  explicit RollingHash(const string& s) { init(s); }

  void init(const string& s) {
    int n = static_cast<int>(s.size());
    ensure_pow(n);
    h1.assign(n + 1, 0);
    h2.assign(n + 1, 0);
    for (int i = 0; i < n; ++i) {
      i64 c = static_cast<unsigned char>(s[i]) + 1;
      h1[i + 1] = (h1[i] * BASES[0] + c) % M1;
      h2[i + 1] = (h2[i] * BASES[1] + c) % M2;
    }
  }

  // Hash of s[l..r) (0-indexed half-open).
  a64_2 get(int l, int r) const {
    i64 x1 = (h1[r] - h1[l] * p1[r - l] % M1 + M1) % M1;
    i64 x2 = (h2[r] - h2[l] * p2[r - l] % M2 + M2) % M2;
    return {x1, x2};
  }

  int lcp(int i, int j) const { return lcp(*this, i, *this, j); }

  static int lcp(const RollingHash& a, int i, const RollingHash& b, int j) {
    int n1 = static_cast<int>(a.h1.size()) - 1 - i;
    int n2 = static_cast<int>(b.h1.size()) - 1 - j;
    int lo = 0, hi = min(n1, n2);
    while (lo < hi) {
      int mid = (lo + hi + 1) >> 1;
      if (a.get(i, i + mid) == b.get(j, j + mid)) lo = mid;
      else hi = mid - 1;
    }
    return lo;
  }

  static int cmp_sub(const RollingHash& a, const string& sa, int l1, int r1,
                     const RollingHash& b, const string& sb, int l2, int r2) {
    int len = min({r1 - l1, r2 - l2, lcp(a, l1, b, l2)});
    if (len < r1 - l1 && len < r2 - l2)
      return sa[l1 + len] < sb[l2 + len] ? -1 : 1;
    if (r1 - l1 == r2 - l2) return 0;
    return (r1 - l1) < (r2 - l2) ? -1 : 1;
  }
};
