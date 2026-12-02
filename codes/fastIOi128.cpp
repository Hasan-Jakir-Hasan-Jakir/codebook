// Buffered int reader & __int128 I/O.
// FastInput::read O(digits), 1 MiB buf.
// Gotcha: don't mix FastInput with cin/scanf.
using i128 = __int128;
using u128 = unsigned __int128;
struct FastInput {
  static constexpr int BUF = 1<<20;
  FILE * fp;
  char buf[BUF];
  int pos = 0, len = 0;

  FastInput(FILE * file = stdin):fp(file) {}

  char getCh() {
    if (pos >= len) {
      pos = 0, len = int(fread(buf, 1, BUF, fp));
      if (!len)return 0;}
    return buf[pos++];}

  bool read(ll & x) {
    char c = getCh();
    while (c && c <= ' ')c = getCh();
    if (!c)return 0;
    bool neg = 0;
    if (c == '-')neg = 1, c = getCh();
    u128 val = 0;
    while (c >= '0' && c <= '9')
      val = val * 10 + (c - '0'), c = getCh();
    // Negate in u128 to avoid signed overflow.
    x = neg?ll(u128(0) - val):ll(val);
    return 1;}};
// Reads one i128 from cin; 0 on EOF.

i128 read128() {
  string s;
  if (!(cin>>s))return 0;
  bool neg = s[0] == '-';
  u128 val = 0;
  for (int i = neg; i<sz(s); ++i)val = val * 10 + (s[i] - '0');
  return neg?i128(u128(0) - val):i128(val);}

string toStr(i128 x) {
  if (!x)return"0";
  bool neg = x<0;
  u128 val = neg?u128(0) - u128(x):u128(x);
  string s;
  while (val) {
    s += char('0' + int(val % 10));
    val /= 10;}
  if (neg)s += '-';
  reverse(all(s));
  return s;}

void print128(i128 x, ostream & os = cout) {os<<toStr(x);}
