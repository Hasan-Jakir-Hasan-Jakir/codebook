// Aho-Corasick automaton on 'a'..'z'.
// Build O(S*ALPHA), cntAll O(|txt|+S).
// Call build() after add() before queries.
struct AC{
  static constexpr int ALPHA=26;
  struct Node{
    array<int,ALPHA>nxt;
    int link=0;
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
      int c=ch-'a';
      if(trie[u].nxt[c]==-1){
        trie[u].nxt[c]=sz(trie);
        trie.emplace_back();}
      u=trie[u].nxt[c];}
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
      for(int c=0; c<ALPHA; ++c){
        int&v=trie[u].nxt[c];
        if(v!=-1)
          trie[v].link=trie[fail].nxt[c],
          ord.push_back(v);
        else v=trie[fail].nxt[c];}}}
  int step(int u,char ch)const{
    return trie[u].nxt[ch-'a'];}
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
