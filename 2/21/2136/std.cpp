#include<math.h>
#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<algorithm>

using namespace std;

const int maxn = 100000 + 50;
const double eps = 1e-7;

struct point
{
	double x,y;
};

double dist(point a,point b)
{
	return sqrt((a.x-b.x)*(a.x-b.x)+(a.y-b.y)*(a.y-b.y));
}

point A,B,C,D;
point L1[maxn],L2[maxn];
int n,m,cnt,total;
double t[maxn];

bool getinfo()
{
	double x;
	scanf("%d%d",&n,&m);
	if(n==0 && m==0) return false;
	cnt = n+m; total = 0;
	scanf("%lf%lf%lf%lf",&A.x,&A.y,&B.x,&B.y);
	scanf("%lf%lf%lf%lf",&C.x,&C.y,&D.x,&D.y);
	for(int i=0;i<n;i++)
		scanf("%lf",&t[i]);
	sort(t,t+n); n=unique(t,t+n)-t;
	for(int i=0;i<n;i++)
	{
		x = t[i];
		L1[i].x = A.x * x + B.x * (1-x);
		L1[i].y = A.y * x + B.y * (1-x);
	}
	for(int i=0;i<m;i++)
		scanf("%lf",&t[i]);
	sort(t,t+m); m=unique(t,t+m)-t;
	for(int i=0;i<m;i++)
	{
		x = t[i];
		L2[i].x = C.x * x + D.x * (1-x);
		L2[i].y = C.y * x + D.y * (1-x);
	}
	return true;
}

int X[maxn*20],Y[maxn*20],pos[maxn*20];
double L[maxn*20];

void add(point a,point b,int u,int v)
{
	X[total] = u; Y[total] = v; L[total] = dist(a,b); total++;
}

void init()
{
	for(int i=0;i+1<n;i++) add(L1[i],L1[i+1],i,i+1);
	for(int i=0;i+1<m;i++) add(L2[i],L2[i+1],i+n,i+n+1);
	for(int i=0;i<n;i++)
	{
		int L=0, R=m-1;
		while(L+4<R)
		{
			int u = (L*2+R)/3;
			int v = (L+R*2)/3;
			if(dist(L2[u],L1[i]) > dist(L2[v],L1[i])) L = u;
			else R = v;
		}
		for(int j=L-1;j<=R+1;j++) if(j>=0 && j<m) add(L1[i],L2[j],i,j+n);
	}
	for(int i=0;i<m;i++)
	{
		int L=0, R=n-1;
		while(L+4<R)
		{
			int u = (L*2+R)/3;
			int v = (L+R*2)/3;
			if(dist(L1[u],L2[i]) > dist(L1[v],L2[i])) L = u;
			else R = v;
		}
		for(int j=L-1;j<=R+1;j++) if(j>=0 && j<n) add(L1[j],L2[i],j,i+n);
	}
}

bool cmp(const int &a,const int &b)
{
	return L[a] < L[b];
}

int father[maxn*2];

int ff(int x){return father[x]==x?x:father[x]=ff(father[x]);}

void process()
{
	for(int i=0;i<total;i++) pos[i] = i;
	for(int i=0;i<cnt;i++) father[i] = i;
	sort(pos,pos+total,cmp);
	double ans = 0;
	for(int i=0;i<total;i++)
	{
		if(ff(X[pos[i]])==ff(Y[pos[i]])) continue;
		father[ff(X[pos[i]])] = ff(Y[pos[i]]);
		ans += L[pos[i]];
	}
	printf("%.3lf\n",ans);
}

int main()
{
	//freopen("explorer.in", "r", stdin);
	//freopen("explorer.out", "w", stdout);
	
	getinfo();
	init();
	process();

	return 0;
}