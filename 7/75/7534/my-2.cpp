#include<cstdio>
#define _(x) scanf("%d",&x)
main(){int T,N,A,a,j;for(_(T);T--;puts(A>2||N>2||A&N&2?"yes":"no"))for(j=A=!_(N);j++<N;_(a),A=A<a?a:A);}