// Binary exp: returns b^e mod MOD (handles b < 0)
// TS:loge, 1; req: e >= 0, MOD >= 1
constexpr int MOD = 1e9 + 7;

int modPow(i64 b, i64 e) {
  int a = 1;
  for (b = (b % MOD + MOD) % MOD; e; e >>= 1) {
    if (e & 1) a = a * b % MOD;
    b = b * b % MOD; }
  return a; }
