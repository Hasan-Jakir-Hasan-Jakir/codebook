// Mo's algorithm: Hilbert order & 3D updates.
// Hilbert O(n sqrt q), 3D Mo O(n^(5/3)) moves.
// 0-indexed [l,r); needs 0<=x,y<2^bits.
ll hilbert(int x,int y,int bits=21,int rot=0){
  if(!bits)return 0;
  int half=1<<(bits-1);
  int seg=(x<half?(y<half?0:3):(y<half?1:2));
  seg=(seg+rot)&3;
  static constexpr int rotDelta[4]={3,0,0,1};
  int nx=x&(x^half),ny=y&(y^half);
  int nextRot=(rot+rotDelta[seg])&3;
  ll sub=1LL<<(2*bits-2),base=seg*sub;
  ll subOrd=hilbert(nx,ny,bits-1,nextRot);
  ll off=(seg==1||seg==2?subOrd:sub-subOrd-1);
  return base+off;}

// Hooks: add(i), rem(i), get(qIdx).
template<class Add,class Rem,class Get>
auto runMo(int n,const vpii&queries,Add&&add,
  Rem&&rem,Get&&get){
  using Ans=decay_t<decltype(get(0))>;
  int numQ=sz(queries),bits=1;
  while((1<<bits)<=n)++bits;
  vector<pair<ll,int>>ord(numQ);
  for(int i=0;i<numQ;++i){
    auto[l,r]=queries[i];
    ord[i]={hilbert(l,r,bits),i};}
  sort(all(ord));
  vector<Ans>ans(numQ);
  int curL=0,curR=0;
  for(auto[_,idx]:ord){
    auto[l,r]=queries[idx];
    while(curL>l)add(--curL);
    while(curR<r)add(curR++);
    while(curL<l)rem(curL++);
    while(curR>r)rem(--curR);
    ans[idx]=get(idx);}
  return ans;}

// Queries {l, r, t}: [l, r) after t updates.
// Hooks: add(i), rem(i), get(qIdx),
// upd(tIdx,curL,curR), undo(tIdx,curL,curR).
template<class Add,class Rem,class Upd,
  class Undo,class Get>
auto runMoUpd(int n,
  const vector<array<int,3>>&queries,
  Add&&add,Rem&&rem,Upd&&upd,Undo&&undo,
  Get&&get){
  using Ans=decay_t<decltype(get(0))>;
  int numQ=sz(queries);
  int blk=max(1,int(cbrt(2.0*n*n)));
  vi ord(numQ);
  iota(all(ord),0);
  auto key=[&](int i){
    auto[l,r,t]=queries[i];
    int blkL=l/blk,blkR=r/blk;
    return tuple{blkL,blkL&1?-blkR:blkR,
      blkR&1?-t:t};};
  sort(all(ord),[&](int i,int j){
    return key(i)<key(j);});
  vector<Ans>ans(numQ);
  int curL=0,curR=0,curT=0;
  for(int idx:ord){
    auto[l,r,t]=queries[idx];
    while(curL>l)add(--curL);
    while(curR<r)add(curR++);
    while(curL<l)rem(curL++);
    while(curR>r)rem(--curR);
    while(curT<t)upd(curT++,curL,curR);
    while(curT>t)undo(--curT,curL,curR);
    ans[idx]=get(idx);}
  return ans;}
