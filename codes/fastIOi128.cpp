using i128 = __int128_t;
using u128 = __uint128_t;

struct FastInput {
  static constexpr int BUF_SZ = 1 << 20;
  FILE* in;
  char buf[BUF_SZ];
  int idx = 0, len = 0;

  explicit FastInput(FILE* f = stdin) : in(f) {}

  inline char next_char() {
    if (idx >= len) {
      idx = 0;
      len = static_cast<int>(fread(buf, 1, BUF_SZ, in));
      if (len == 0) return '\0';
    }
    return buf[idx++];
  }

  template <class T>
  bool read(T& x) {
    char c = next_char();
    while (c != '\0' && c <= ' ') c = next_char();
    if (c == '\0') return false;
    bool neg = false;
    if (c == '-') {
      neg = true;
      c = next_char();
    }
    u128 ux = 0;
    while (c >= '0' && c <= '9') {
      ux = ux * 10 + static_cast<unsigned>(c - '0');
      c = next_char();
    }
    x = neg ? static_cast<T>(u128(0) - ux) : static_cast<T>(ux);
    return true;
  }
};

inline i128 read_i128() {
  string s;
  if (!(cin >> s)) return 0;
  bool neg = !s.empty() && s[0] == '-';
  u128 v = 0;
  for (size_t i = neg; i < s.size(); ++i) v = v * 10 + (s[i] - '0');
  return neg ? static_cast<i128>(u128(0) - v) : static_cast<i128>(v);
}

inline string i128_to_str(i128 x) {
  if (x == 0) return "0";
  bool neg = x < 0;
  u128 v = neg ? u128(0) - static_cast<u128>(x) : static_cast<u128>(x);
  string s;
  while (v > 0) {
    s.push_back(char('0' + static_cast<int>(v % 10)));
    v /= 10;
  }
  if (neg) s.push_back('-');
  reverse(all(s));
  return s;
}

inline void print_i128(i128 x, ostream& os = cout) {
  os << i128_to_str(x);
}
