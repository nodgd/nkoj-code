#include <bits/stdc++.h>
#define MOD 1000000007
#define FR first
#define SE second

using namespace std;

typedef long long ll;
typedef pair<int,int> pr;

void fwt(int *p,int len) {
  for(int i=1;i<len;i<<=1)
    for(int j=0;j<len;j++)
      if (j&i) p[j]=(p[j]+p[j^i])%MOD;
}

struct Edge {
  int s,t,v,next;
  Edge() {}
  Edge(int a,int b,int c,int d):s(a),t(b),v(c),next(d) {}
  bool operator < (const Edge & b) const {return v<b.v;}
};

Edge e[20005];
int head[40],minn[40];
bool vis1[40],vis2[10005],vis3[40];
queue <int> q;

Edge ee[5][10005];

int num[40],id[40],cnt;
int sumv[1<<20];
ll val[40];

void dfs(int x) {
  vis1[x]=1;
  num[++cnt]=x;
  id[x]=cnt;
  for(int i=head[x];i;i=e[i].next)
    if (!vis2[(i+1)>>1]&&!vis1[e[i].t]) dfs(e[i].t); 
}

int solve(int n,int m,int d) {
  memset(head,0,sizeof(head));
  memset(minn,0x3f,sizeof(minn));
  memset(vis1,1,sizeof(vis1));
  memset(vis2,0,sizeof(vis2));
  memset(vis3,0,sizeof(vis3));
  sort(ee[d]+1,ee[d]+m+1);
  int tot=0;
  for(int i=1;i<=m;i++) {
  	int x=ee[d][i].s,y=ee[d][i].t,v=ee[d][i].v;
  	vis1[x]=vis1[y]=0;
  	if (x==y) continue;
  	e[++tot]=Edge(x,y,v,head[x]);
  	head[x]=tot;
	// printf("head[%d]=%d\n", x, head[x]);
  	e[++tot]=Edge(y,x,v,head[y]);
  	head[y]=tot;
	// printf("head[%d]=%d\n", y, head[y]);
  	minn[x]=min(minn[x],v);
  	minn[y]=min(minn[y],v);
  }
  for(int i=1;i<=m;i++) {
  	int x=ee[d][i].s,y=ee[d][i].t,v=ee[d][i].v;
  	if (x!=y) continue;
  	if (minn[x]<v) return -1;
  	if (minn[x]>v) {
  		if (vis3[x]) return -1;
  		minn[x]=v;
	  }
  	vis3[x]=1;
  }
//   fprintf(stderr, "BBB n=%d, m=%d\n", n, m);
  for(int i=1;i<=n;i++) q.push(i);
  while (!q.empty()) {
  	int x=q.front();q.pop();
  	for(;;) {
		// fprintf(stderr, "x=%d, head=%d, ", x, head[x]);
  		while (head[x]&&vis2[(head[x]+1)>>1]) {
			  head[x]=e[head[x]].next;
			//   fprintf(stderr, "[x=%d,head=%d]", x, head[x]);
		  }
  		if (!head[x]||e[head[x]].v<=minn[x]) break;
		//   fprintf(stderr, "****");
  		int y=e[head[x]].t,v=e[head[x]].v;
		// fprintf(stderr, "y=%d, v=%d\n", y, v);
  		if (minn[y]<v) return -1;
  		if (minn[y]>v) {
  			if (vis3[y]) return -1;
  			minn[y]=v;
		  }
  		q.push(y);
  		vis3[y]=1;
		vis2[(head[x]+1)>>1]=1;
	  }
	//   fprintf(stderr, "\\n\n");
  }
//   fprintf(stderr, "AAA\n");
  ll ans=1;
  for(int i=1;i<=n;i++)
    if (!vis1[i]) {
    	int v=minn[i];
    	cnt=0;
    	dfs(i);
    	int sz1=(cnt>>1),sz2=cnt-sz1;
    	memset(sumv,0,sizeof(int)*(1<<sz1));
    	memset(val,0,sizeof(val));
    	for(int j=1;j<=cnt;j++) {
    		int x=num[j];
    		for(int k=head[x];k;k=e[k].next)
    		  if (!vis2[(k+1)>>1]) {
    		  	int u=e[k].t;
    		  	val[j-1]|=(1LL<<(id[u]-1));
			  }
		}
		for(int j=0;j<(1<<sz1);j++) {
			bool ok=1;
			ll s=1;
			for(int k=0;k<sz1;k++)
			  if ((j>>k)&1) {
			  	if ((val[k]&j)||vis3[num[k]+1]) {
			  		ok=0;
			  		break;
				  }
				s=s*v%MOD;
			  }
			if (!ok) continue;
			sumv[j]=s;
		}
		fwt(sumv,1<<sz1);
		ll sum=0;
		for(int j=0;j<(1<<sz2);j++) {
			bool ok=1;
			ll s=1;
			int st=0;
			for(int k=0;k<sz2;k++)
			  if ((j>>k)&1) {
			  	if (((val[sz1+k]>>sz1)&j)||vis3[num[k+sz1+1]]) {
			  		ok=0;
			  		break;
				  }
				s=s*v%MOD;
				st|=(val[sz1+k]&((1<<sz1)-1));
			  }
			if (!ok) continue;
			sum=(sum+s*sumv[st^((1<<sz1)-1)])%MOD;
		}
		ans=ans*sum%MOD;
	}
  return ans;
}

map <int,int> mp;
bool vis[5][10005];
pr a[10005];
int siz[5];

int main() {
  int cases;
  scanf("%d",&cases);
  for(;cases;cases--) {
  	int sz=0;
  	mp.clear();
  	memset(vis,0,sizeof(vis));
  	memset(siz,0,sizeof(siz));
  	int n,m;
  	scanf("%d%d",&n,&m);
  	for(int i=1;i<=m;i++) {
  		int x,y,z;
  		scanf("%d%d%d",&x,&y,&z);
  		a[i]=pr(x,y);
  		for(int j=1;j<=z;j++) {
  			int u,v;
  			scanf("%d%d",&u,&v);
  			if (!mp.count(u)) mp[u]=sz++;
  			vis[mp[u]][i]=1;
  			ee[mp[u]][++siz[mp[u]]]=Edge(x,y,v,0);
		  }
	  }
	for(int i=0;i<sz;i++)
	  for(int j=1;j<=m;j++)
	    if (!vis[i][j]) ee[i][++siz[i]]=Edge(a[j].FR,a[j].SE,0,0);
	ll ans=1;
	bool ok=1;
	for(int i=0;i<sz;i++) {
		ll s=solve(n,m,i);
		// fprintf(stderr, "main: s=%d\n", s);
		if (s==-1) {
			ok=0;
			break;
		}
		ans=ans*s%MOD;
	}
	if (!ok) {
		puts("0");
		continue;
	} 
	memset(vis1,0,sizeof(vis1));
	for(int i=1;i<=m;i++)
	  vis1[a[i].FR]=vis1[a[i].SE]=1;
	for(int i=1;i<=n;i++)
	  if (!vis1[i]) {
	  	ok=0;
	  	break;
	  }
	if (!ok) {
		puts("-1");
		continue;
	}
	printf("%lld\n",ans);
  }
  return 0;
}