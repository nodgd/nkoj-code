#include <stdio.h>
#define C *(s=s==t?t=r+fread(r,1,99999,stdin),r:s)++
#define I(t) {for(;c<48;c=C);for(t=0;47<c;c=C)t=t*10+c-48;}
char r[99999],*s=r,*t=r,c;int n,x,y,a,b;main(){I(n)I(x)for(y=x&-x;n--;b^=a&y?a:0)I(a)b=b<(b^x)?b:b^x;printf("%d %d",b,b^x);}