vi topoSort(const vvi&gr){
  vi in(size(gr)),q;
  for(auto&li:gr)
    for(int x:li)in[x]++;
  for(int i=0; i<size(gr); ++i)
    if(in[i]==0)q.push_back(i);
  for(int j=0; j<size(q); ++j)
    for(int x:gr[q[j]])
      if(--in[x]==0)q.push_back(x);
  return q;}
