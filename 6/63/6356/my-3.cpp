#include <bits/stdc++.h>
#define M 2005
__int64 N,X,Y,i,j,k,x[M],y[M],d[M],f[M],v[M],t;
main() {
scanf("%lld%lld%lld",&X,&Y,&N);
for(i=1;i<=N;i++)scanf("%lld%lld",&x[i],&y[i]),t=x[i]>Y-y[i]?Y-y[i]:x[i],t=4*t*t,f[i]=d[i]=t;
for(d[i=0]=1e18;;i++) {
for(j=N,t=1e18;~j;j--)!v[j]&&t>d[j]?t=d[k=j]:0;
if(!k)exit(printf("%.2lf",sqrt(f[0])/2));
v[k]=1,t=y[k]>X-x[k]?X-x[k]:y[k],t=4*t*t,d[0]>t?d[0]=t,f[0]=f[k]<t?t:f[k]:0;
for(j=N;j;j--)t=(x[k]-x[j])*(x[k]-x[j])+(y[k]-y[j])*(y[k]-y[j]),!v[j]&&d[j]>t?d[j]=t,f[j]=f[k]<t?t:f[k]:0;
}}