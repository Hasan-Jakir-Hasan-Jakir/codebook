i64 crt(i64 a,i64 m,i64 b,i64 n){
  if(n>m)swap(a,b),swap(m,n);
  auto[x,y,g]=bezot(m,n);
  x=(b-a)%n*x%n/g*m+a;
  return x<0?x+m*n/g:x;}
