#include <cstdio>
#include <cstdlib>
using namespace std;
int f[505][505],x[505],y[505];
int main()
{
int a,b,i,j,t=0;
scanf("%d%d",&a,&b);
for(i=1;i<=a;i++)scanf("%d",&x[i]);
for(i=1;i<=b;i++)scanf("%d",&y[i]);
for(i=1;i<=a;i++)
for(j=1;j<=b;j++)
{
if(x[i]==y[j])f[i][j]=f[i-1][j-1]+1;
if(f[i][j]>t)t=f[i][j];
}
printf("%d",t);
return 0;
}