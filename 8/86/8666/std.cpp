#include<bits/stdc++.h>
#define ll long long
#define For(i,j,k) for (int i=(int)(j);i<=(int)(k);i++)
#define Rep(i,j,k) for (int i=(int)(j);i>=(int)(k);i--)
using namespace std;

const int N=200005;
int n,m,K;
pair<int,int> a[N],b[N];
int qx[N],qy[N];

struct edge{
	int from,to,next,f,v;
}e[N*12];
int head[N*2],tot=1,S,T;
long long ans,dis[N*2],H[N*2];
void add(int x,int y,int f,int v){
	e[++tot]=(edge){x,y,head[x],f,v};
	head[x]=tot;
	e[++tot]=(edge){y,x,head[y],0,-v};
	head[y]=tot;
}
int vis[N*2],q[N*20],from[N*2];
priority_queue<pair<long long,int> > Q;
void bfs(){
	int h=0,t=1;
	memset(dis,1,sizeof(dis));
	memset(vis,0,sizeof(vis));
	for (;!Q.empty();Q.pop());
	Q.push(make_pair(0ll,S)); dis[S]=0;
	while (!Q.empty()){
		int x=Q.top().second; Q.pop();
		if (vis[x]) continue;
		vis[x]=1;
		for (int i=head[x];i;i=e[i].next)
			if (dis[e[i].to]>dis[x]+e[i].v+H[x]-H[e[i].to]&&e[i].f){
				from[e[i].to]=i;
				dis[e[i].to]=dis[x]+e[i].v+H[x]-H[e[i].to];
				Q.push(make_pair(-dis[e[i].to],e[i].to));
			}
	}
	for (int i=1;i<=T;i++) H[i]+=dis[i];
	for (int i=from[T];i;i=from[e[i].from])
		ans+=e[i].v,e[i].f--,e[i^1].f++;
}
int main(){
	scanf("%d%d%d",&n,&m,&K);
	for (int i=1;i<=n;i++)
		scanf("%d%d",&a[i].first,&a[i].second);
	for (int i=1;i<=m;i++)
		scanf("%d%d",&b[i].first,&b[i].second);
	sort(a+1,a+n+1);
	sort(b+1,b+m+1);
	int t=0;
	for (int i=1;i<=n;i++){
		for (;t&&a[t].second<=a[i].second;--t);
		a[++t]=a[i];
	}
	for (int i=1;i<=t;i++){
		qx[++*qx]=a[i].first;
		qy[++*qy]=a[i].second;
	}
	for (int i=1;i<=m;i++){
		qx[++*qx]=b[i].first;
		qy[++*qy]=b[i].second;
	}
	qx[++*qx]=0;
	qy[++*qy]=0;
	sort(qx+1,qx+*qx+1);
	sort(qy+1,qy+*qy+1);
	*qx=unique(qx+1,qx+*qx+1)-qx-1;
	*qy=unique(qy+1,qy+*qy+1)-qy-1;
	S=(*qx)+(*qy)+1,T=S+1;	
	for (int i=1;i<*qx;i++){
		add(i,i+1,10,qx[i+1]-qx[i]);
		add(i+1,i,10,0);
	}
	for (int i=1;i<*qy;i++){
		add(i+(*qx),i+(*qx)+1,10,0);
		add(i+(*qx)+1,i+(*qx),10,qy[i+1]-qy[i]);
	}
	//add(1,(*qx)+1,10,0);
	//add((*qx)+1,1,10,0);
	for (int i=1;i<t;i++){
		int p1=lower_bound(qx+1,qx+*qx+1,a[i].first)-qx;
		int p2=lower_bound(qy+1,qy+*qy+1,a[i+1].second)-qy;
		add(p1,p2+(*qx),10,0);
	}
	for (int i=1;i<=m;i++){
		int p1=lower_bound(qx+1,qx+*qx+1,b[i].first)-qx;
		int p2=lower_bound(qy+1,qy+*qy+1,b[i].second)-qy;
		add(p2+(*qx),p1,1,0);
	}
	int p1=lower_bound(qy+1,qy+*qy+1,a[1].second)-qy;
	int p2=lower_bound(qx+1,qx+*qx+1,a[t].first)-qx;
	add(S,p1+(*qx),10,0);
	add(p2,T,10,0);
	for (int i=1;i<=K;i++) bfs();
	cout<<ans<<endl;
}