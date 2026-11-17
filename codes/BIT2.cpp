struct BIT2{
  int r,c;vv64 tree;

  i64 ask(int x,int y)const{
    i64 ans=0;
    for(;x>0;x&=x-1)
      for(int j=y;j>0;j&=j-1)ans+=tree[x][j];
    return ans;}

  BIT2(vvi const&grid){
    r=grid.size()+1,c=grid[0].size()+1;
    tree.assign(r,v64(c,0));
    for(int i=1;i<r;++i)
      for(int j=1;j<c;++j){
        tree[i][j]+=grid[i-1][j-1];
        int p=j+(j&-j);
        if(p<c)tree[i][p]+=tree[i][j];}
    for(int i=1;i<r;++i)
      if(i+(i&-i)<r)
        for(int j=1;j<c;++j)
          tree[i+(i&-i)][j]+=tree[i][j];}

  void upd(int i,int j,int v){
    for(++i,++j;i<r;i+=i&-i)
      for(int k=j;k<c;k+=k&-k)tree[i][k]+=v;}

  i64 ask(int r1,int c1,int r2,int c2)const{
    return ask(r2+1,c2+1)-ask(r2+1,c1)
      -ask(r1,c2+1)+ask(r1,c1);}};
  BIT2(vvi const&grid){
    r=grid.size()+1,c=grid[0].size()+1;
    tree.assign(r,v64(c,0));
    for(int i=1;i<r;++i)
      for(int j=1;j<c;++j){
        tree[i][j]+=grid[i-1][j-1];
        int p=j+(j&-j);
        if(p<c)tree[i][p]+=tree[i][j];}
    for(int i=1;i<r;++i)
      if(i+(i&-i)<r)
        for(int j=1;j<c;++j)
          tree[i+(i&-i)][j]+=tree[i][j];}

  void upd(int i,int j,int v){
    for(++i,++j;i<r;i+=i&-i)
      for(int k=j;k<c;k+=k&-k)tree[i][k]+=v;}

  i64 ask(int r1,int c1,int r2,int c2)const{
    return ask(r2+1,c2+1)-ask(r2+1,c1)
      -ask(r1,c2+1)+ask(r1,c1);}};
