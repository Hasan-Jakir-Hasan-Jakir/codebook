// RNG, timer, anti-hack hash, stress loop.
// Time: O(1) per call; Space: O(1).
// Gotcha: rng(l,r) is inclusive [l,r].

mt19937_64 & rngEng() {
  static mt19937_64 eng(
    chrono::steady_clock::now().time_since_epoch().count());
  return eng;}

ll rng(ll l, ll r) {
  return uniform_int_distribution<ll>(l, r)(rngEng());}
struct Timer {
  using clk = chrono::steady_clock;
  clk::time_point start = clk::now();

  void reset() {start = clk::now();}

  ll ms()const {
    return chrono::duration_cast<chrono::milliseconds>
      (clk::now() - start).count();}

  double sec()const {
    return chrono::duration<double>
      (clk::now() - start).count();}};

ull splitmix64(ull x) {
  x += 0x9e3779b97f4a7c15ULL;
  x = (x ^ (x>>30)) * 0xbf58476d1ce4e5b9ULL;
  x = (x ^ (x>>27)) * 0x94d049bb133111ebULL;
  return x ^ (x>>31);}
// Per-run salt; use decltype(hash64) in map.
auto hash64 = [](ull x) {
  static const ull SALT =
    chrono::steady_clock::now().time_since_epoch().count();
  return size_t(splitmix64(x + SALT));};
/*
for ((i = 1; ; ++i)); do
  ./gen $i > in.txt
  ./sol < in.txt > out1.txt
  ./brute < in.txt > out2.txt
  diff -u out1.txt out2.txt || break
  echo "OK $i"
done
*/
