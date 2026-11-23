inline i64 gilbert_order(int x, int y, int pow = 21, int rotate = 0) {
  if (pow == 0) return 0;
  int hpow = 1 << (pow - 1);
  int seg = (x < hpow) ? ((y < hpow) ? 0 : 3) : ((y < hpow) ? 1 : 2);
  seg = (seg + rotate) & 3;
  static constexpr int rot_delta[4] = {3, 0, 0, 1};
  int nx = x & (x ^ hpow), ny = y & (y ^ hpow);
  int nrot = (rotate + rot_delta[seg]) & 3;
  i64 sub_sz = i64(1) << (2 * pow - 2);
  i64 ans = seg * sub_sz;
  i64 add = gilbert_order(nx, ny, pow - 1, nrot);
  ans += (seg == 1 || seg == 2) ? add : (sub_sz - add - 1);
  return ans;
}

// Queries are 0-indexed [l, r).
template <class Add, class Rem, class GetAns>
auto run_mo(int n, const vai2& queries, Add&& add, Rem&& rem, GetAns&& get_ans) {
  using Ans = decay_t<decltype(get_ans(0))>;
  int q = static_cast<int>(queries.size());
  int pw = 1;
  while ((1 << pw) < max(2, n + 1)) ++pw;
  vector<pair<i64, int>> ord(q);
  for (int i = 0; i < q; ++i)
    ord[i] = {gilbert_order(queries[i][0], queries[i][1], pw), i};
  sort(all(ord));
  vector<Ans> ans(q);
  int cl = 0, cr = 0;
  for (auto [_, idx] : ord) {
    auto [l, r] = queries[idx];
    while (cl > l) add(--cl);
    while (cr < r) add(cr++);
    while (cl < l) rem(cl++);
    while (cr > r) rem(--cr);
    ans[idx] = get_ans(idx);
  }
  return ans;
}

// Queries: {l, r, t} (0-indexed [l, r) after first t updates).
template <class Add, class Rem, class ApplyUpd, class UndoUpd, class GetAns>
auto run_mo_updates(int n, const vai3& queries, Add&& add, Rem&& rem,
                    ApplyUpd&& apply_upd, UndoUpd&& undo_upd,
                    GetAns&& get_ans) {
  using Ans = decay_t<decltype(get_ans(0))>;
  int q = static_cast<int>(queries.size());
  int B = max(1, static_cast<int>(cbrt(2.0 * max(1, n) * max(1, n))));
  vi ord(q);
  iota(all(ord), 0);
  sort(all(ord), [&](int i, int j) {
    int bi = queries[i][0] / B, bj = queries[j][0] / B;
    if (bi != bj) return bi < bj;
    int ri = queries[i][1] / B, rj = queries[j][1] / B;
    if (ri != rj) return (bi & 1) ? (ri > rj) : (ri < rj);
    return (ri & 1) ? (queries[i][2] > queries[j][2])
                    : (queries[i][2] < queries[j][2]);
  });
  vector<Ans> ans(q);
  int cl = 0, cr = 0, ct = 0;
  for (int idx : ord) {
    auto [l, r, t] = queries[idx];
    while (cl > l) add(--cl);
    while (cr < r) add(cr++);
    while (cl < l) rem(cl++);
    while (cr > r) rem(--cr);
    while (ct < t) apply_upd(ct++, cl, cr);
    while (ct > t) undo_upd(--ct, cl, cr);
    ans[idx] = get_ans(idx);
  }
  return ans;
}
