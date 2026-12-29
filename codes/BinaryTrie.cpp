/* Description: Bitwise trie (multiset) for integers in
 * [0, 2^B). Supports insert, erase, min/max XOR query, and
 * counting elements x with (x ^ val) < k.
 * Usage:
 *  BinaryTrie<ll, 60> bt(n); // default <int, 30>, reserve n
 *  bt.insert(x); bt.erase(x); // false if x is absent
 *  bt.min_xor(x); bt.max_xor(x); // requires bt.size() > 0
 *  bt.count_less(val, k); // # of x with (x ^ val) < k
 * Time: O(B) per operation. Space: O(N B). */
template<class T = int, int B = 30>
struct BinaryTrie {
  using U = make_unsigned_t<T>;
  static_assert(B >= 1 && B <= numeric_limits<U>::digits);
  struct Node { int c[2]{}, cnt = 0; };
  V<Node> t;
  explicit BinaryTrie(int n = 0) : t(1) {
    if (n > 0) t.reserve(size_t(n) * B + 1);
  }
  int size() const { return t[0].cnt; }
  void insert(T x, int d = 1) {
    int u = 0;
    U v = x;
    t[0].cnt += d;
    for (int i = B - 1; i >= 0; --i) {
      int b = (v >> i) & 1;
      if (!t[u].c[b])
        t[u].c[b] = int(t.size()), t.emplace_back();
      u = t[u].c[b];
      t[u].cnt += d;
    }
  }
  int count(T x) const {
    int u = 0;
    U v = x;
    for (int i = B - 1; i >= 0; --i) {
      u = t[u].c[(v >> i) & 1];
      if (!u || !t[u].cnt) return 0;
    }
    return t[u].cnt;
  }
  bool erase(T x) {
    if (!count(x)) return false;
    insert(x, -1);
    return true;
  }
  T xor_opt(T x, int want) const {
    int u = 0;
    U v = x, res = 0;
    for (int i = B - 1; i >= 0; --i) {
      int b = ((v >> i) & 1) ^ want;
      if (!t[u].c[b] || !t[t[u].c[b]].cnt) b ^= 1;
      u = t[u].c[b];
      res |= U(b) << i;
    }
    return T(res ^ v);
  }
  T min_xor(T x) const { return xor_opt(x, 0); }
  T max_xor(T x) const { return xor_opt(x, 1); }
  int count_less(T val, T k) const {
    if constexpr (is_signed_v<T>) if (k <= 0) return 0;
    U v = val, lim = k;
    if constexpr (B < numeric_limits<U>::digits)
      if (lim >= (U(1) << B)) return t[0].cnt;
    int u = 0, res = 0;
    for (int i = B - 1; i >= 0; --i) {
      int vb = (v >> i) & 1, kb = (lim >> i) & 1;
      if (kb) {
        if (int s = t[u].c[vb]) res += t[s].cnt;
        u = t[u].c[vb ^ 1];
      } else u = t[u].c[vb];
      if (!u || !t[u].cnt) break;
    }
    return res;
  }
};
