inline v64 sliding_min(const v64& a, int k) {
  int n = static_cast<int>(a.size());
  if (k <= 0 || k > n) return {};
  v64 res;
  res.reserve(n - k + 1);
  deque<int> dq;
  for (int i = 0; i < n; ++i) {
    while (!dq.empty() && a[dq.back()] >= a[i]) dq.pop_back();
    dq.push_back(i);
    if (dq.front() <= i - k) dq.pop_front();
    if (i >= k - 1) res.push_back(a[dq.front()]);
  }
  return res;
}

inline v64 sliding_max(const v64& a, int k) {
  int n = static_cast<int>(a.size());
  if (k <= 0 || k > n) return {};
  v64 res;
  res.reserve(n - k + 1);
  deque<int> dq;
  for (int i = 0; i < n; ++i) {
    while (!dq.empty() && a[dq.back()] <= a[i]) dq.pop_back();
    dq.push_back(i);
    if (dq.front() <= i - k) dq.pop_front();
    if (i >= k - 1) res.push_back(a[dq.front()]);
  }
  return res;
}

inline vi prev_smaller(const v64& a) {
  int n = static_cast<int>(a.size());
  vi res(n, -1), st;
  for (int i = 0; i < n; ++i) {
    while (!st.empty() && a[st.back()] >= a[i]) st.pop_back();
    if (!st.empty()) res[i] = st.back();
    st.push_back(i);
  }
  return res;
}

inline vi next_smaller(const v64& a) {
  int n = static_cast<int>(a.size());
  vi res(n, n), st;
  for (int i = n - 1; i >= 0; --i) {
    while (!st.empty() && a[st.back()] >= a[i]) st.pop_back();
    if (!st.empty()) res[i] = st.back();
    st.push_back(i);
  }
  return res;
}

template <class T = i64>
struct ODT {
  struct Seg {
    i64 l, r;
    mutable T v;
    bool operator<(const Seg& o) const { return l < o.l; }
  };
  set<Seg> s;

  ODT() = default;
  ODT(i64 l, i64 r, const T& v = T{}) {
    if (l < r) s.insert({l, r, v});
  }

  auto split(i64 pos) {
    auto it = s.lower_bound({pos, 0, T{}});
    if (it != s.end() && it->l == pos) return it;
    if (it == s.begin()) return it;
    --it;
    if (it->r <= pos) return next(it);
    i64 l = it->l, r = it->r;
    T v = it->v;
    s.erase(it);
    s.insert({l, pos, v});
    return s.insert({pos, r, v}).first;
  }

  void assign(i64 l, i64 r, const T& v) {
    if (l >= r) return;
    auto itr = split(r), itl = split(l);
    s.erase(itl, itr);
    s.insert({l, r, v});
  }

  template <class F>
  void for_range(i64 l, i64 r, F&& f) {
    if (l >= r) return;
    auto itr = split(r), itl = split(l);
    for (auto it = itl; it != itr; ++it) f(it->l, it->r, it->v);
  }
};
