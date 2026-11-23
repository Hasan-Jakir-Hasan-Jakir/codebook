inline i64 rect_union_area(const vector<array<i64, 4>>& rects) {
  v64 ys;
  struct Ev {
    i64 x;
    i64 y1, y2;
    int tp;
  };
  vector<Ev> evs;
  for (auto [x1, y1, x2, y2] : rects) {
    if (x1 >= x2 || y1 >= y2) continue;
    ys.push_back(y1);
    ys.push_back(y2);
    evs.push_back({x1, y1, y2, 1});
    evs.push_back({x2, y1, y2, -1});
  }
  if (evs.empty()) return 0;
  sort(all(ys));
  ys.erase(unique(all(ys)), ys.end());
  int m = static_cast<int>(ys.size()) - 1;
  vi cnt(4 * m);
  v64 len(4 * m);

  auto pull = [&](int u, int l, int r) {
    if (cnt[u] > 0) len[u] = ys[r] - ys[l];
    else len[u] = (r - l == 1) ? 0 : len[u << 1] + len[u << 1 | 1];
  };
  auto upd = [&](auto& self, int u, int l, int r, int ql, int qr, int d) -> void {
    if (ql >= r || qr <= l) return;
    if (ql <= l && r <= qr) {
      cnt[u] += d;
      pull(u, l, r);
      return;
    }
    int mid = (l + r) >> 1;
    self(self, u << 1, l, mid, ql, qr, d);
    self(self, u << 1 | 1, mid, r, ql, qr, d);
    pull(u, l, r);
  };

  sort(all(evs), [](const Ev& a, const Ev& b) {
    return a.x != b.x ? a.x < b.x : a.tp > b.tp;
  });
  i64 area = 0, prev_x = evs[0].x;
  for (const auto& e : evs) {
    area += (e.x - prev_x) * len[1];
    prev_x = e.x;
    int l = static_cast<int>(lower_bound(all(ys), e.y1) - ys.begin());
    int r = static_cast<int>(lower_bound(all(ys), e.y2) - ys.begin());
    upd(upd, 1, 0, m, l, r, e.tp);
  }
  return area;
}

inline i64 rect_union_perimeter(const vector<array<i64, 4>>& rects) {
  auto sweep = [](const vector<array<i64, 4>>& rs) -> i64 {
    v64 ys;
    struct Ev {
      i64 x, y1, y2;
      int tp;
    };
    vector<Ev> evs;
    for (auto [x1, y1, x2, y2] : rs) {
      if (x1 >= x2 || y1 >= y2) continue;
      ys.push_back(y1);
      ys.push_back(y2);
      evs.push_back({x1, y1, y2, 1});
      evs.push_back({x2, y1, y2, -1});
    }
    if (evs.empty()) return 0;
    sort(all(ys));
    ys.erase(unique(all(ys)), ys.end());
    int m = static_cast<int>(ys.size()) - 1;
    vi cnt(4 * m);
    v64 len(4 * m);

    auto pull = [&](int u, int l, int r) {
      if (cnt[u] > 0) len[u] = ys[r] - ys[l];
      else len[u] = (r - l == 1) ? 0 : len[u << 1] + len[u << 1 | 1];
    };
    auto upd = [&](auto& self, int u, int l, int r, int ql, int qr, int d) -> void {
      if (ql >= r || qr <= l) return;
      if (ql <= l && r <= qr) {
        cnt[u] += d;
        pull(u, l, r);
        return;
      }
      int mid = (l + r) >> 1;
      self(self, u << 1, l, mid, ql, qr, d);
      self(self, u << 1 | 1, mid, r, ql, qr, d);
      pull(u, l, r);
    };

    sort(all(evs), [](const Ev& a, const Ev& b) {
      return a.x != b.x ? a.x < b.x : a.tp > b.tp;
    });
    i64 perim = 0;
    size_t i = 0;
    while (i < evs.size()) {
      i64 cur_x = evs[i].x;
      i64 before = len[1];
      while (i < evs.size() && evs[i].x == cur_x && evs[i].tp == 1) {
        int l = static_cast<int>(lower_bound(all(ys), evs[i].y1) - ys.begin());
        int r = static_cast<int>(lower_bound(all(ys), evs[i].y2) - ys.begin());
        upd(upd, 1, 0, m, l, r, 1);
        ++i;
      }
      i64 after_add = len[1];
      perim += after_add - before;
      while (i < evs.size() && evs[i].x == cur_x) {
        int l = static_cast<int>(lower_bound(all(ys), evs[i].y1) - ys.begin());
        int r = static_cast<int>(lower_bound(all(ys), evs[i].y2) - ys.begin());
        upd(upd, 1, 0, m, l, r, -1);
        ++i;
      }
      perim += after_add - len[1];
    }
    return perim;
  };

  vector<array<i64, 4>> swapped;
  swapped.reserve(rects.size());
  for (auto [x1, y1, x2, y2] : rects) swapped.push_back({y1, x1, y2, x2});
  return sweep(rects) + sweep(swapped);
}
