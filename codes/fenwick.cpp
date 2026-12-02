// Fenwick Tree (BIT) & Range-Add/Sum BIT.
// 0-indexed, [0,r) and [l,r).
// O(N) build, O(log N) ops, O(N) space.
struct BIT {
  int n = 0;
  vll bit;

  BIT(int n = 0):n(n), bit(n + 1, 0) {}

  BIT(const vll & a):n(sz(a)), bit(n + 1, 0) {
    for (int i = 1; i <= n; ++i) {
      bit[i] += a[i - 1];
      int j = i + (i & - i);
      if (j <= n)bit[j] += bit[i];}}

  void add(int i, ll v) {
    for (++i; i <= n; i += i & - i)bit[i] += v;}

  ll sum(int r)const {
    ll res = 0;
    for (; r>0; r -= r & - r)res += bit[r];
    return res;}

  ll sum(int l, int r)const {return sum(r) - sum(l);}
  // First i: sum(i+1)>=k, or n (vals>=0).

  int lowerBound(ll k)const {
    if (k <= 0)return 0;
    int pos = 0, step = 1;
    while (step * 2 <= n)step *= 2;
    for (; step>0; step /= 2)
      if (pos + step <= n && bit[pos + step]<k)
        pos += step, k -= bit[pos];
    return pos;}};
struct RangeBIT {
  BIT bit1, bit2;

  RangeBIT(int n = 0):bit1(n + 1), bit2(n + 1) {}

  void add(int l, int r, ll v) {
    bit1.add(l, v), bit1.add(r, - v);
    bit2.add(l, v * l), bit2.add(r, - v * r);}

  ll sum(int r)const {return bit1.sum(r) * r - bit2.sum(r);}

  ll sum(int l, int r)const {return sum(r) - sum(l);}};
