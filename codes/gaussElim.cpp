// Gauss elim: double, prime mod, and GF(2).
// O(n*m*min(n,m)), GF(2) O(n*m*N/w).
// Free vars=0; sols: 0 none, 1 uniq, 2 inf.

pair<int, vd>gauss(vector<vd>mat, vd rhs) {
  int n = sz(mat), m = n?sz(mat[0]):0, row = 0;
  vi where(m, - 1);
  for (int col = 0; col<m && row<n; ++col) {
    int piv = row;
    for (int i = row; i<n; ++i)
      if (abs(mat[i][col])>abs(mat[piv][col]))piv = i;
    if (abs(mat[piv][col])<1e-11)continue;
    swap(mat[piv], mat[row]);
    swap(rhs[piv], rhs[row]);
    where[col] = row;
    for (int i = 0; i<n; ++i)
      if (i != row) {
        double fac = mat[i][col] / mat[row][col];
        for (int j = col; j<m; ++j)
          mat[i][j] -= fac * mat[row][j];
        rhs[i] -= fac * rhs[row];}
    ++row;}
  vd sol(m);
  for (int i = 0; i<m; ++i)
    if (where[i] != - 1)
      sol[i] = rhs[where[i]] / mat[where[i]][i];
  for (int i = 0; i<n; ++i) {
    double sum = 0;
    for (int j = 0; j<m; ++j)sum += mat[i][j] * sol[j];
    if (abs(sum - rhs[i])>1e-9)return{0, {}};}
  return{row<m?2:1, sol};}

double det(vector<vd>mat) {
  int n = sz(mat);
  double res = 1;
  for (int i = 0; i<n; ++i) {
    int piv = i;
    for (int j = i + 1; j<n; ++j)
      if (abs(mat[j][i])>abs(mat[piv][i]))piv = j;
    if (abs(mat[piv][i])<1e-11)return 0;
    if (piv != i)swap(mat[i], mat[piv]), res = - res;
    res *= mat[i][i];
    for (int j = i + 1; j<n; ++j) {
      double fac = mat[j][i] / mat[i][i];
      for (int k = i; k<n; ++k)mat[j][k] -= fac * mat[i][k];}}
  return res;}

pair<int, vll>gaussMod(vvll mat, vll rhs, ll mod = MOD) {
  int n = sz(mat), m = n?sz(mat[0]):0, row = 0;
  for (int i = 0; i<n; ++i) {
    rhs[i] = norm(rhs[i], mod);
    for (ll & val:mat[i])val = norm(val, mod);}
  vi where(m, - 1);
  for (int col = 0; col<m && row<n; ++col) {
    int piv = row;
    while (piv<n && !mat[piv][col])++piv;
    if (piv == n)continue;
    swap(mat[piv], mat[row]);
    swap(rhs[piv], rhs[row]);
    where[col] = row;
    ll pivInv = inv(mat[row][col], mod);
    for (int j = col; j<m; ++j)
      mat[row][j] = mul(mat[row][j], pivInv, mod);
    rhs[row] = mul(rhs[row], pivInv, mod);
    for (int i = 0; i<n; ++i)
      if (i != row && mat[i][col]) {
        ll fac = mat[i][col];
        for (int j = col; j<m; ++j)
          mat[i][j] = sub(mat[i][j],
            mul(fac, mat[row][j], mod), mod);
        rhs[i] = sub(rhs[i], mul(fac, rhs[row], mod), mod);}
    ++row;}
  for (int i = row; i<n; ++i)if (rhs[i])return{0, {}};
  vll sol(m);
  for (int i = 0; i<m; ++i)
    if (where[i] != - 1)sol[i] = rhs[where[i]];
  return{row<m?2:1, sol};}

ll detMod(vvll mat, ll mod = MOD) {
  int n = sz(mat);
  ll res = 1 % mod;
  for (auto & row:mat)
    for (ll & val:row)val = norm(val, mod);
  for (int i = 0; i<n; ++i) {
    int piv = i;
    while (piv<n && !mat[piv][i])++piv;
    if (piv == n)return 0;
    if (piv != i)
      swap(mat[i], mat[piv]), res = sub(0, res, mod);
    res = mul(res, mat[i][i], mod);
    ll pivInv = inv(mat[i][i], mod);
    for (int j = i + 1; j<n; ++j)
      if (mat[j][i]) {
        ll fac = mul(mat[j][i], pivInv, mod);
        for (int k = i; k<n; ++k)
          mat[j][k] = sub(mat[j][k], mul(fac, mat[i][k], mod),
            mod);}}
  return res;}
constexpr int MAXB = 512;

pair<int,
  bitset<MAXB>>gaussGF2(vector<bitset<MAXB>>mat, vi rhs,
  int m) {
  int n = sz(mat), row = 0;
  vi where(m, - 1);
  for (int col = 0; col<m && row<n; ++col) {
    int piv = row;
    while (piv<n && !mat[piv][col])++piv;
    if (piv == n)continue;
    swap(mat[piv], mat[row]);
    swap(rhs[piv], rhs[row]);
    where[col] = row;
    for (int i = 0; i<n; ++i)
      if (i != row && mat[i][col])
        mat[i] ^= mat[row], rhs[i] ^= rhs[row];
    ++row;}
  for (int i = row; i<n; ++i)if (rhs[i] & 1)return{0, {}};
  bitset<MAXB>sol;
  for (int i = 0; i<m; ++i)
    if (where[i] != - 1)sol[i] = rhs[where[i]] & 1;
  return{row<m?2:1, sol};}
