// Sliding window min & monotonic stack.
// O(n); slidingMin returns {} if k<=0 or k>n.
// Max: flip >= to <=.

vll slidingMin(const vll & a, int k) {
  int n = sz(a);
  if (k <= 0 || k>n)return{};
  vll res;
  deque<int>dq;
  for (int i = 0; i<n; ++i) {
    while (sz(dq) && a[dq.back()] >= a[i])dq.pop_back();
    dq.push_back(i);
    if (dq.front() <= i - k)dq.pop_front();
    if (i >= k - 1)res.push_back(a[dq.front()]);}
  return res;}
// Nearest j<i with a[j]<a[i], or -1.

vi prevSmaller(const vll & a) {
  int n = sz(a);
  vi res(n, - 1), stk;
  for (int i = 0; i<n; ++i) {
    while (sz(stk) && a[stk.back()] >= a[i])stk.pop_back();
    if (sz(stk))res[i] = stk.back();
    stk.push_back(i);}
  return res;}
// Nearest j>i with a[j]<a[i], or n.

vi nextSmaller(const vll & a) {
  int n = sz(a);
  vi res(n, n), stk;
  for (int i = n - 1; i >= 0; --i) {
    while (sz(stk) && a[stk.back()] >= a[i])stk.pop_back();
    if (sz(stk))res[i] = stk.back();
    stk.push_back(i);}
  return res;}
