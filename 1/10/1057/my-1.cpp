#include <cstdio>
#include <cstdlib>
using namespace std;
bool f[2005];int main(){int t,n,i,j,v;scanf("%d%d",&t,&n);for(i=1;i<=t;i++)f[i]=false;f[0]=true;for(i=1;i<=n;i++){scanf("%d",&v);for(j=t;j>=v;j--)if(f[j-v]==true)f[j]=true;}j=t;while(f[j]==false)j--;printf("%d",t-j);return 0;}