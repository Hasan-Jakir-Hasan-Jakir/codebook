// SOS DP (O(bits*2^bits)) & Gosper k-subset.
// Submasks loop: for(int s=m; s; s=(s-1)&m)
// Superset: flip ((mask>>b)&1) to !(...)

vll sosSum(vll dp, int bits) {
  for (int b = 0; b<bits; ++b)
    for (int mask = 0; mask<(1<<bits); ++mask)
      if ((mask>>b) & 1)dp[mask] += dp[mask ^ (1<<b)];
  return dp;}
// Mobius inverse of sosSum on subset lattice.

vll sosInv(vll dp, int bits) {
  for (int b = 0; b<bits; ++b)
    for (int mask = 0; mask<(1<<bits); ++mask)
      if ((mask>>b) & 1)dp[mask] -= dp[mask ^ (1<<b)];
  return dp;}
// Gosper's hack: next mask with same popcnt>0.

ll nextKSub(ll mask) {
  ll lsb = mask & - mask, carry = mask + lsb;
  return(((carry ^ mask)>>2) / lsb) | carry;}
