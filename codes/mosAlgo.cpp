// Mo's Algo: offline range queries (sum cnt[x]^2 * x)
// TS:(N+Q)sqrtN, max(v)+Q; req: 0-idx [lo, hi), v>=0
using i3 = array<int, 3>;

i64 push(i64 x, vector<int> &cnt) {
  return (2 * ++cnt[x] - 1) * x; }

i64 pop(i64 x, vector<int> &cnt) {
  return -(2 * --cnt[x] + 1) * x; }

// Answer queries {lo, hi, id} on [lo, hi); sorts q
// TS:(N+Q)sqrtN, max(v)+Q; req: N>=1, 0<=lo<=hi<=N
vector<i64> mosAlgo(vector<i3> &query,
                    vector<int> const &v) {
  const int B = max(1, int(sqrt(size(v))));
  sort(all(query), [B](i3 x, i3 y) {
    int bx = x[0] / B, by = y[0] / B;
    if (bx != by) return bx < by;
    return (bx & 1) ? x[1] > y[1] : x[1] < y[1]; });
  vector<int> cnt(*max_element(all(v)) + 1, 0);
  vector<i64> ans(query.size());
  int L = 0, R = 0;
  i64 ask = 0;
  for (auto [lo, hi, id] : query) {
    while (L > lo) ask += push(v[--L], cnt);
    while (R < hi) ask += push(v[R++], cnt);
    while (L < lo) ask += pop(v[L++], cnt);
    while (R > hi) ask += pop(v[--R], cnt);
    ans[id] = ask; }
  return ans; }
