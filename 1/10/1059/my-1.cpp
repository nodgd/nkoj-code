#include <cstdio>
#include <cstdlib>
using namespace std;
int f[2005],v[1005],w[1005];
int main(){int t,n,i,j;scanf("%d%d",&t,&n);for(i=0;i<=t;i++)f[i]=0;for(i=1;i<=n;i++)scanf("%d",&v[i]);for(i=1;i<=n;i++){scanf("%d",&w[i]);for(j=t;j>=v[i];j--)if(f[j-v[i]]+w[i]>f[j])f[j]=f[j-v[i]]+w[i];}i=0;for(j=t;j>=0;j--)if(f[j]>i)i=f[j];printf("%d",i);return 0;}