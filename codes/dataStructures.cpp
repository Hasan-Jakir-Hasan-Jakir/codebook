struct BIT {
  int n; vector<i64> tree;

  BIT(vector<int> const &v){
    tree.assign(n=v.size()+1,0);
    for(int i=1; i<n; ++i){
      tree[i] += v[i-1];
      if(i+(i&-i)<n) tree[i+(i&-i)] += tree[i]; }}

  void upd(int i, int v){
    for(++i;i<n;i+=i&-i)tree[i]+=v;}

  i64 ask(int i)const{return i==0?0:tree[i]+ask(i&i-1);}
  i64 ask(int lo, int hi)const{return ask(hi)-ask(lo);}};

struct BIT2 {
  int r, c; vector<vector<i64>> tree;

  BIT2(vector<vector<int>> const &grid){
  // grid[0][0] exists
    r=grid.size()+1, c=grid[0].size()+1;
    tree.assign(r, vector<i64>(c, 0LL));
    for(int i=1;i<r;++i) for(int j=1;j<c;++j){
      tree[i][j]+=grid[i-1][j-1];
      if(j+(j&-j)<c)tree[i][j+(j&-j)] += tree[i][j];}
    for(int i=1; i<r; ++i) if(i+(i&-i)<r)
      for(int j=1;j<c;++j)tree[i+(i&-i)][j]+=tree[i][j];}

  void upd(int i, int j, int v) {// 0-based
    for(++i,++j;i<r;i+=i&-i)
      for(int k=j; k<c; k += k&-k) tree[i][k] += v;}

  i64 ask(int r, int c) const {// 1-based
    i64 ans=0;
    for(;r>0;r&=r-1)
      for(int i=c;i>0;i&=i-1)ans+=tree[r][i];
    return ans;}

  i64 ask(int r1, int c1, int r2, int c2)const{// 0-based
    ++r1, ++c1, ++r2, ++c2;
    return ask(r2, c2)-ask(r2, c1-1)
           -ask(r1-1, c2)+ask(r1-1, c1-1);}};

struct DST {
  int R, C; vector<vector<i64>> table;

  DST(vector<int> const &v) {// size(v) >= 2
    C=v.size(), R=32-__builtin_clz(int(C)-1);
    table.assign(R, vector<i64>(all(v)));
    for(int i=1, j=2;i<R;++i, j<<=1){
      for(int lo=0;lo<C;lo+=2*j){
        for(int j=min(C-2, lo+j-2);j >= lo; --j)
          table[i][j]=min(table[i][j], table[i][j+1]);
        for(int j=lo+(1<<i)+1; j<hi; ++j)
          table[i][j]=min(table[i][j], table[i][j-1]);}}}

  i64 ask(int lo, int hi){// 0-based [lo, hi)
    if(lo == --hi) return table[0][lo];
    int r=31-__builtin_clz(lo^hi);
    return min(table[r][lo], table[r][hi]);}};

struct Lazy {
  int n; vector<array<i64, 2>> tree;

  Lazy(vector<int> const &v){// v is non-empty
    tree.assign(2*(n=size(v))-1, {0, 0});
    build(0, 0, n, v);}

  void build(int i, int l, int r, vector<int> const &v){
    if(l+1 == r){ tree[i]={v[l], 0}; return; }
    build(i+1, l, l+r>>1, v);
    build(i+(r-l&~1), l+r>>1, r, v);
    tree[i][0]=tree[i+1][0]+tree[i+(r-l&~1)][0];}

  void push(int i, int l, int r){
    tree[i+1][0]+=(r-l>>1)*tree[i][1];
    tree[i+1][1]+=tree[i][1];
    tree[i+(r-l&~1)][0]+=(r-l+1>>1)*tree[i][1];
    tree[i+(r-l&~1)][1]+=tree[i][1];
    tree[i][1]=0;}

  void upd(int i, int l, int r, int lo, int hi, int v){
    if(hi<=l||r<=lo) return;
    if(lo<=l&&r<=hi){
      tree[i][0]+=i64(r-l)*v, tree[i][1]+=v; 
      return; }
    if(tree[i][1]) push(i, l, r);
    upd(i+1, l, l+r>>1, lo, hi, v);
    upd(i+(r-l&~1), l+r>>1, r, lo, hi, v);
    tree[i][0]=tree[i+1][0]+tree[i+(r-l&~1)][0];}

  i64 ask(int i, int l, int r, int lo, int hi){
    if(hi<=l || r<=lo) return 0;
    if(lo<=l && r<=hi) return tree[i][0];
    if(tree[i][1]) push(i, l, r);
    return ask(i+1, l, l+r>>1, lo, hi)
           +ask(i+(r-l&~1), l+r>>1, r, lo, hi); }

  void upd(int lo, int hi, int v){ 
    upd(0, 0, n, lo, hi, v);}
  i64 ask(int lo, int hi){return ask(0, 0, n, lo, hi);}};

struct Seg {
  int n; vector<i64> tree;

  Seg(vector<int> const &v){
    tree.resize(2*(n=size(v))-1);
    build(0, 0, n, v);}

  void build(int i, int l, int r, vector<int> const &v){
    if(l+1 == r){ tree[i]=v[l]; return; }
    build(i+1, l, l+r>>1, v);
    build(i+(r-l&~1), l+r>>1, r, v);
    tree[i]=tree[L]+tree[R]; }

  void upd(int i, int l, int r, int j, int v){
    if(l+1 == r){ tree[i]=v; return; }
    if(j<l+r>>1) upd(i+1, l, i+(r-l&~1), j, v);
    else upd(i+(r-l&~1), l+r>>1, r, j, v);
    tree[i]=tree[i+1]+tree[i+(r-l&~1)]; }

  i64 ask(int i, int l, int r, int lo, int hi) const {
    if(hi<=l || r<=lo) return 0;
    if(lo<=l && r<=hi) return tree[i];
    return ask(i+1, l, l+r>>1, lo, hi)
           +ask(i+(r-l&~1), l+r>>1, r, lo, hi); }

  void upd(int j, int v){ upd(0, 0, n, j, v); }
  i64 ask(int lo, int hi){return ask(0, 0, n, lo, hi);}};

struct Seg2 {
  int R, C; vector<vector<i64>> tree;

  Seg2(vector<string> const &grid){// grid[0][0] exists
    R=grid.size(), C=grid[0].size();
    tree.assign(2*R-1, vector<i64>(2*C-1, 0LL));
    build2(0, 0, R, grid); }
    
  void build2(int i, int l, int r, 
              vector<string> const& grid){
    if(l+1 == r){ build(i, 0, 0, C, l, grid); return; }
    build2(i+1, l, l+r>>1, grid);
    build2(i+(r-l&~1), l+r>>1, r, grid);
    for(int j=0; j<tree[i].size(); ++j)
      tree[i][j]=tree[i+1][j]+tree[i+(r-l&~1)][j];}

  void build(int t, int i, int l, int r, int j,
             vector<string> const& grid){
    if(l+1 == r){ tree[t][i]=grid[j][l] == '*'; return; }
    build(t, i+1, l, l+r>>1, j, grid), 
    build(t, i+(r-l)&~1, (l+r>>1), r, j, grid);
    tree[t][i]=tree[t][i+1]+tree[t][i+(r-l&~1)]; }

  void pull2(int t, int tl, int tr, 
             int i, int l, int r, int j){
    tree[t][i]=tree[tl][i]+tree[tr][i];
    if(l+1 == r) return;
    if(j<l+r>>1) pull2(t, tl, tr, i+1, l, l+r>>1, j);
    else pull2(t, tl, tr, i+(r-l&~1), l+r>>1, r, j); }

  void upd2(int i, int l, int r, int x, int y){
    if(l+1 == r){ upd(i, 0, 0, C, y); return; }
    if(x<l+r>>1) upd2(i+1, l, l+r>>1, x, y);
    else upd2(i+(r-l&~1), l+r>>1, r, x, y);
    pull2(i, i+1, i+(r-l&~1), 0, 0, C, y); }

  void upd(int t, int i, int l, int r, int y){
    if(l+1 == r){ tree[t][i] ^= 1; return; }
    if(y<l+r>>1) upd(t, i+1, l, l+r>>1, y);
    else upd(t, i+(r-l&~1), (l+r>>1), r, y);
    tree[t][i]=tree[t][i+1]+tree[t][i+(r-l&~1)]; }

  i64 ask2(int i, int l, int r, 
           int r1, int c1, int r2, int c2) const {
    if(r2<=l || r<=r1) return 0;
    if(r1<=l && r<=r2) return ask(i, 0, 0, C, c1, c2);
    return ask2(i+1, l, l+r>>1, r1, c1, r2, c2) 
           +ask2(i+(r-l&~1), l+r>>1, r, r1, c1, r2, c2);}

  i64 ask(int t, int i, int l, int r, 
          int lo, int hi) const {
    if(hi<=l || r<=lo) return 0;
    if(lo<=l && r<=hi) return tree[t][i];
    return ask(t, i+1, l, l+r>>1, lo, hi)
           +ask(t, i+(r-l&~1), (l+r>>1), r, lo, hi); }
  
  void upd(int x, int y){ upd2(0, 0, R, x, y); }
  i64 ask(int r1, int c1, int r2, int c2) const {
    return ask2(0, 0, R, r1, c1, r2, c2); }};
