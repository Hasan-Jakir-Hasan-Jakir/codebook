// Binary trie multiset for x in [0, 2^BITS).
// Ops O(BITS) time, O(n*BITS) space (root=0).
// Keep 1 <= BITS <= 62 (avoids overflow).
template<int BITS=30>struct BinTrie{
  struct Node{int child[2]{},cnt=0;};
  vector<Node>trie{1};
  // delta=1 inserts, -1 erases (x must exist).
  void add(ll x,int delta=1){
    int u=0;
    trie[u].cnt+=delta;
    for(int pos=BITS-1; pos>=0; --pos){
      int bit=(x>>pos)&1;
      if(!trie[u].child[bit]){
        trie[u].child[bit]=sz(trie);
        trie.push_back({});}
      u=trie[u].child[bit];
      trie[u].cnt+=delta;}}
  ll bestXor(ll x,bool wantMax)const{
    if(!trie[0].cnt)return -1;
    int u=0;
    ll ans=0;
    for(int pos=BITS-1; pos>=0; --pos){
      int bit=((x>>pos)&1)^wantMax;
      int v=trie[u].child[bit];
      if(v&&trie[v].cnt>0){
        if(wantMax)ans|=1LL<<pos;
        u=v;
      }else{
        if(!wantMax)ans|=1LL<<pos;
        u=trie[u].child[bit^1];}}
    return ans;}
  // Max/min (y ^ x) over stored y, -1 if empty.
  ll maxXor(ll x)const{return bestXor(x,1);}
  ll minXor(ll x)const{return bestXor(x,0);}
  // Count of stored y with (y ^ x) < k.
  int cntLess(ll x,ll k)const{
    if(k<=0||!trie[0].cnt)return 0;
    if(k>=(1LL<<BITS))return trie[0].cnt;
    int u=0,ans=0;
    for(int pos=BITS-1; pos>=0; --pos){
      int bitX=(x>>pos)&1,bitK=(k>>pos)&1;
      // If bitK=1, bit bitX keeps prefix < k.
      if(bitK){
        if(trie[u].child[bitX])
          ans+=trie[trie[u].child[bitX]].cnt;
        u=trie[u].child[bitX^1];
      }else u=trie[u].child[bitX];
      if(!u)break;}
    return ans;}};
