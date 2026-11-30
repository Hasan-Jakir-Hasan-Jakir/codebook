// Aho-Corasick on [BASE, BASE+ALPHA).
// Build O(S*ALPHA), match O(|T|+occ),
// cntAll O(|T|+S). Call build() first.
template<int ALPHA=26,char BASE='a'>
struct AC{
  struct Node{
    array<int,ALPHA>nxt;
    int link=0,exitLink=0,cnt=0;
    vi out;
    Node(){nxt.fill(-1);}};
  vector<Node>trie{1};
  vi ord;
  int numPat=0;
  // Auto id if -1; returns end node.
  int add(const string&s,int id=-1){
    if(id==-1)id=numPat++;
    else numPat=max(numPat,id+1);
    int u=0;
    for(char ch:s){
      int c=ch-BASE;
      if(trie[u].nxt[c]==-1){
        trie[u].nxt[c]=sz(trie);
        trie.emplace_back();}
      u=trie[u].nxt[c];}
    ++trie[u].cnt;
    trie[u].out.push_back(id);
    return u;}
  void build(){
    ord.clear();
    for(int c=0; c<ALPHA; ++c)
      if(trie[0].nxt[c]!=-1)
        ord.push_back(trie[0].nxt[c]);
      else trie[0].nxt[c]=0;
    for(int i=0; i<sz(ord); ++i){
      int u=ord[i],fail=trie[u].link;
      trie[u].exitLink=trie[fail].cnt
        ?fail:trie[fail].exitLink;
      for(int c=0; c<ALPHA; ++c){
        int&v=trie[u].nxt[c];
        if(v!=-1)
          trie[v].link=trie[fail].nxt[c],
          ord.push_back(v);
        else v=trie[fail].nxt[c];}}}
  int step(int u,char ch)const{
    return trie[u].nxt[ch-BASE];}
  // Calls fn(end_idx, id) per match.
  template<class F>
  void match(const string&txt,F&&fn)const{
    for(int i=0,u=0; i<sz(txt); ++i){
      u=step(u,txt[i]);
      for(int v=trie[u].cnt?u:trie[u].exitLink;
        v; v=trie[v].exitLink)
        for(int id:trie[v].out)fn(i,id);}}
  // Total matches per id in O(|txt|+S).
  vll cntAll(const string&txt)const{
    vll hits(sz(trie));
    int u=0;
    for(char ch:txt)++hits[u=step(u,ch)];
    for(int i=sz(ord)-1; i>=0; --i)
      hits[trie[ord[i]].link]+=hits[ord[i]];
    vll ans(numPat);
    for(int v=1; v<sz(trie); ++v)
      for(int id:trie[v].out)ans[id]+=hits[v];
    return ans;}};
