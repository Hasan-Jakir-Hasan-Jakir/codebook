constexpr int MOD = 1e9 + 7;

int modPow(i64 b, i64 e) {
  int a = 1;
  for (b = (b % MOD + MOD) % MOD; e; e >>= 1) {
    if (e & 1) a = a * b % MOD;
    b = b * b % MOD; }
  return a; }
