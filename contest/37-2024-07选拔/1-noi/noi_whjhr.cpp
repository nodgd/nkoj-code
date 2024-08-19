#include"bits/stdc++.h"
#define F(i,j,n) for(int i=j;i<=n;i++)
#define D(i,j,n) for(int i=j;i>=n;i--)
#define ll long long
#define pb push_back
#define lc (k<<1)
#define rc ((k<<1)|1)
#define N 200010
using namespace std;
namespace io{
	const int L=(1<<19)+1;
	char ibuf[L],*iS,*iT,c;int f;
	char gc(){
		if(iS==iT){
			iT=(iS=ibuf)+fread(ibuf,1,L,stdin);
			return iS==iT?EOF:*iS++;
		}
		return*iS++;
	}
	template<class I>void gi(I&x){
		for(f=1,c=gc();c<'0'||c>'9';c=gc())if(c=='-')f=-1;
		for(x=0;c<='9'&&c>='0';c=gc())x=x*10+(c&15);x*=f;
	}
};
using io::gi;
using io::gc;
int s[N<<1],f[N],g[N],n,m,q,ans[N],b[N];
struct no{
	int x,y,c;
	bool operator<(const no&b){return c>b.c;}
}a[N];
int xx(int i){
	if(i<=m)return a[i].x*2;
	return a[i].x*2-1;
}
int yy(int i){
	if(i<=m)return (a[i].x+a[i].y)*2;
	return (a[i].x+a[i].y+a[i].c)*2-1;
}
bool cmp1(const int&a,const int &b){return xx(a)<xx(b);}
bool cmp2(const int&a,const int &b){return yy(a)<yy(b);}
void add(int k,int l,int r,int x,int a){
//	if(k==1)printf("		Add %d %d\n",x,a);
	s[k]+=a;
	if(l==r)return;
	int m=l+r>>1;
	if(x<=m)add(lc,l,m,x,a);
	else add(rc,m+1,r,x,a);
}
int que(int k,int l,int r,int p,int q){
//	if(k==1)printf("			Que %d %d\n",p,q);
	if(r<p||q<l)return 0;
//	printf("			 %d %d %d\n",l,r,s[k]);
	if(p<=l&&r<=q)return s[k];
	int m=l+r>>1;
	return que(lc,l,m,p,q)+que(rc,m+1,r,p,q);
}
void ztef(int l,int r,vector<int>z){
//	printf("%d %d (%d %d):",l,r,a[l].c,a[r].c);
//	for(auto x:z)printf("(%d %d %d--%d) ",a[x].x,a[x].y,a[x].c,f[x]);puts("");
	if(!z.size())return ;
	if(l==r){
		for(auto x:z)ans[x]=l;
		return;
	}
	int md=l+r>>1,h=0;
	for(auto x:z)g[x]=f[x],b[++h]=x;
	F(i,l,md)b[++h]=i;
	sort(b+1,b+h+1,cmp1);
	F(j,1,h){
		int i=b[j];
//		printf("%d %d\n",i,xx(i));
		if(i<=m)add(1,1,n,a[i].y,1);
		else f[i]+=que(1,1,n,a[i].y,a[i].y+a[i].c-1);
	}
	F(i,l,md)add(1,1,n,a[i].y,-1);
	sort(b+1,b+h+1,cmp2);
	F(j,1,h){
		int i=b[j];
//		printf("%d %d\n",i,yy(i));
		if(i<=m)add(1,1,n,a[i].y,1);
		else f[i]-=que(1,1,n,a[i].y,a[i].y+a[i].c-1);
	}
	F(i,l,md)add(1,1,n,a[i].y,-1);
//	for(auto x:z)printf("(%d %d %d--%d) ",a[x].x,a[x].y,a[x].c,f[x]);puts("");
	vector<int>z1,z2;
	for(auto x:z)if(f[x]<=0)z1.pb(x),f[x]=g[x];
	else z2.pb(x);
	ztef(l,md,z1);ztef(md+1,r,z2);
}
int main(){
	// #ifndef ONLINE_JUDGE
	// freopen("noi.in","r",stdin);
	// freopen("noi.out","w",stdout);
	// #endif
	gi(n); gi(m);
	F(i,1,m)gi(a[i].x),gi(a[i].y),gi(a[i].c);
	sort(a+1,a+m+1);
	vector<int>z;
	gi(q);
	F(i,m+1,m+q)gi(a[i].x),gi(a[i].y),gi(a[i].c),gi(f[i]),z.pb(i);
	ztef(1,m+1,z);a[m+1].c=-1;
	F(i,m+1,m+q)printf("%d\n",a[ans[i]].c);
	fprintf(stderr, "clock=%d\n", clock());
	return 0;
}

