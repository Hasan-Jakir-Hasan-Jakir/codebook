void floydWarshall(vv64&m){
  for(int i=0; i<size(m); ++i)
    if(m[i][i]>0)m[i][i]=0;
  for(int k=0; k<size(m); ++k)
    for(int i=0; i<size(m); ++i)
      for(int j=0; j<size(m); ++j)
        if(m[i][k]!=INF&&m[k][j]!=INF){
          i64 tem=m[i][k]+m[k][j];
          m[i][j]=min(m[i][j],max(tem,-INF));}
  for(int k=0; k<size(m); ++k)
    if(m[k][k]<0)
      for(int i=0; i<size(m); ++i)
        for(int j=0; j<size(m); ++j)
          if(m[i][k]!=INF&&m[k][j]!=INF)
            m[i][j]=-INF;}
