inline mt19937_64& rng_engine() {
  static mt19937_64 eng(
      chrono::steady_clock::now().time_since_epoch().count());
  return eng;
}

inline i64 rng(i64 l, i64 r) {
  return uniform_int_distribution<i64>(l, r)(rng_engine());
}

struct Timer {
  chrono::steady_clock::time_point t0 = chrono::steady_clock::now();
  void reset() { t0 = chrono::steady_clock::now(); }
  i64 ms() const {
    return chrono::duration_cast<chrono::milliseconds>(
               chrono::steady_clock::now() - t0)
        .count();
  }
  double sec() const {
    return chrono::duration<double>(chrono::steady_clock::now() - t0).count();
  }
};

struct SplitMix64 {
  static uint64_t splitmix64(uint64_t x) {
    x += 0x9e3779b97f4a7c15ULL;
    x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
    x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
    return x ^ (x >> 31);
  }
  size_t operator()(uint64_t x) const {
    static const uint64_t FIXED_RANDOM =
        chrono::steady_clock::now().time_since_epoch().count();
    return splitmix64(x + FIXED_RANDOM);
  }
};

/*
for ((i = 1; ; ++i)); do
  ./gen $i > in.txt
  ./sol < in.txt > out1.txt
  ./brute < in.txt > out2.txt
  diff -u out1.txt out2.txt || break
  echo "OK $i"
done
*/
