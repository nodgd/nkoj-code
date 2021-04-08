#include<algorithm>
#include<cstdio>
#include<cmath>
#define eps 1e-12
#define MaxN 100500
using namespace std;
const double Pi=acos(-1);
inline int read()
{
  register int X=0;
  register char ch=0;
  while(ch<48||ch>57)ch=getchar();
  while(ch>=48&&ch<=57)X=X*10+(ch^48),ch=getchar();
  return X;
}
int n,cnt,r,x[MaxN];
double mid,f[MaxN],tc[MaxN];
inline double calc(int b,int a)
{
  if (x[b]-x[a]>=r+r)return f[a]+mid+Pi*r*r;
  return f[a]+mid+tc[x[b]-x[a]];
}
int query(int i,int j)
{
  int l=max(i,j),_r=min(n,l+r),mid;
  while(l<_r){
  	mid=(l+_r)>>1;
  	if (calc(mid,i)>calc(mid,j)+eps)_r=mid;
  	else l=mid+1;
  }if (_r==n)return n+(calc(n,i)<calc(n,j)+eps);
  return _r;
}
int k[MaxN],stk[MaxN],p[MaxN];
double ans;
int check()
{
  int l=1,r=1;stk[1]=0;
  for (int i=1;i<=n;i++){
  	while(l<r&&k[l+1]<=i)l++;
  	f[i]=calc(i,stk[l]);p[i]=stk[l];
  	while(l<r&&k[r]>=query(i,stk[r]))r--;
    stk[++r]=i;k[r]=query(i,stk[r-1]);
  }int tp=n,tot=0;
  while(tp){tp=p[tp];tot++;}
  ans=f[n];
  return tot;
}
int main()
{
  n=read();cnt=read();r=read();
  for (int i=1;i<=r+r;i++)
    tc[i]=(Pi-acos(0.5*i/r)*2)*r*r+sqrt(r*r-i*i*0.25)*i;
  x[0]=-10000000;
  for (int i=1;i<=n;i++)x[i]=read();
  double l=-Pi*r*r,r=0,lim=min(-l/1e12,1e-13);
  while(r-l>lim){
    mid=(l+r)/2;
    int sav=check();
    if (sav>cnt)r=mid;
    if (sav<cnt)l=mid;
    if (sav==cnt)break;
  }printf("%.12lf",(double)(ans-mid*cnt));
  return 0;
}