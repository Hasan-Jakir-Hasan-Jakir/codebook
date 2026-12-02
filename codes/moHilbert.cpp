// Mo's algorithm: distinct count in [l, r).
// Static O((n+q)sqrt(n)) & updates O(n^(5/3)).
// 0-indexed [l, r), values in [0, maxVal].

vi moDistinct(const vi & arr, const vpii & queries) {
  int n = sz(arr), q = sz(queries);
  if (!q)return{};
  int mx = 0;
  for (int x:arr)mx = max(mx, x);
  int blk = max(1, int(sqrt(n)));
  vi ord(q), cnt(mx + 1), ans(q);
  iota(all(ord), 0);
  sort(all(ord), [ & ](int i, int j){auto[l1, r1] = queries[i];
    auto[l2, r2] = queries[j];int bl = l1 / blk, br = l2 / blk;
    if (bl != br)return bl<br;return bl & 1?r1<r2:r1>r2;});
  int curL = 0, curR = 0, curAns = 0;
  auto add = [ & ](int idx) {
    if (++cnt[arr[idx]] == 1)++curAns;};
  auto rem = [ & ](int idx) {
    if (--cnt[arr[idx]] == 0)--curAns;};
  for (int i:ord) {
    auto[l, r] = queries[i];
    while (curL>l)add(--curL);
    while (curR<r)add(curR++);
    while (curL<l)rem(curL++);
    while (curR>r)rem(--curR);
    ans[i] = curAns;}
  return ans;}
// Queries {l, r, t}: [l, r) after t updates.
// upds[k] = {pos, newVal}.

vi moUpdDistinct(vi arr, vpii upds, const vector<array<int,
  3>> & queries) {
  int n = sz(arr), q = sz(queries);
  if (!q)return{};
  int mx = 0;
  for (int x:arr)mx = max(mx, x);
  for (auto[p, v]:upds)mx = max(mx, v);
  int blk = max(1, int(cbrt(2.0 * n * n)));
  vi ord(q), cnt(mx + 1), ans(q);
  iota(all(ord), 0);
  sort(all(ord), [ & ](int i,
    int j){auto[l1, r1, t1] = queries[i];
    auto[l2, r2, t2] = queries[j];
    int bl1 = l1 / blk, bl2 = l2 / blk;
    if (bl1 != bl2)return bl1<bl2;
    int br1 = r1 / blk, br2 = r2 / blk;
    if (br1 != br2)return bl1 & 1?br1<br2:br1>br2;
    return br1 & 1?t1<t2:t1>t2;});
  int curL = 0, curR = 0, curT = 0, curAns = 0;
  auto add = [ & ](int idx) {
    if (++cnt[arr[idx]] == 1)++curAns;};
  auto rem = [ & ](int idx) {
    if (--cnt[arr[idx]] == 0)--curAns;};
  auto toggle = [ & ](int t) {
    auto & [pos, val] = upds[t];
    bool in = curL <= pos && pos<curR;
    if (in)rem(pos);
    swap(arr[pos], val);
    if (in)add(pos);};
  for (int i:ord) {
    auto[l, r, t] = queries[i];
    while (curL>l)add(--curL);
    while (curR<r)add(curR++);
    while (curL<l)rem(curL++);
    while (curR>r)rem(--curR);
    while (curT<t)toggle(curT++);
    while (curT>t)toggle(--curT);
    ans[i] = curAns;}
  return ans;}
