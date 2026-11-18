struct DST{
  int R,C;
  vv64 table;

  DST(vi const&v){
    C=v.size();
    R=C>1?32-__builtin_clz(C-1):1;
    table.assign(R,v64(all(v)));
    for(int i=1; i<R; ++i){
      int len=1<<i;
      auto&t=table[i];
      for(int lo=0; lo<C; lo+=2*len){
        int mid=min(C-2,lo+len-2);
        for(int j=mid; j>=lo; --j)
          t[j]=min(t[j],t[j+1]);
        int hi=min(C,lo+2*len);
        for(int j=lo+len+1; j<hi; ++j)
          t[j]=min(t[j],t[j-1]);}}}

  i64 ask(int lo,int hi)const{
    if(lo==--hi)return table[0][lo];
    int r=31-__builtin_clz(lo^hi);
    return min(table[r][lo],table[r][hi]);}};
