// Manacher palindrome radii in O(n) time/space.
// odd[i]=k>=1 (len 2k-1 centered at i);
// even[i]=k>=0 (len 2k between i-1 and i).

pair<vi, vi>manacher(const string & s) {
  int n = sz(s);
  vi odd(n), even(n);
  for (int isEven = 0; isEven<2; ++isEven) {
    vi & rad = isEven?even:odd;
    for (int i = 0, l = 0, r = - 1; i<n; ++i) {
      int k = i>r?!isEven:min(rad[l + r - i + isEven],
        r - i + 1);
      while (i - k - isEven >= 0 && i + k<n &&
        s[i - k - isEven] == s[i + k])
        ++k;
      rad[i] = k--;
      if (i + k>r)l = i - k - isEven, r = i + k;}}
  return{odd, even};}
// O(1) check if half-open s[l..r) is pal.

bool isPal(const vi & odd, const vi & even, int l, int r) {
  if (l >= r)return 1;
  int len = r - l, mid = (l + r) / 2;
  return(len & 1?odd[mid]:even[mid]) >= (len + 1) / 2;}
