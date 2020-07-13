//LOJ rank 1
#include<cstdio>
#include<iostream>
#include<algorithm>

using namespace std;

const int N = 505;

int n,m;
char s[N][N];

struct node{
	int v;
	node *nxt;
}pool[N*N],*h[N*N];
int cnt;
void addedge(int u,int v){
	node *p=&pool[++cnt];
	p->v=v;p->nxt=h[u];h[u]=p;
}

int cur,conx[N*N],cony[N*N],vis[N*N];
int lft[N][N],up[N][N],id[N][N],tot;

bool find(int u){
	int v;
	for(node *p=h[u];p;p=p->nxt){
		if(vis[v=p->v]==cur) continue;
		vis[v]=cur;
		if(!cony[v] || find(cony[v])) {
			cony[v]=u; conx[u]=v;
			return true;
		}
	}
	return false;
}

int mkx[N*N],mky[N*N]; /*N*N!*/
void mark(int u){
	int v;
	mkx[u]=1;
	for(node *p=h[u];p;p=p->nxt){
		if(mky[v=p->v]) continue;
		mky[v]=1; mark(cony[v]);
	}
}

int main()
{
	scanf("%d%d",&n,&m);
	for(int i=1;i<=n;i++) scanf("%s",s[i]+1);
	
	for(int i=1;i<=n;i++)
		for(int j=1;j<=m;j++) if(s[i][j]=='1') id[i][j]=++tot;
	for(int i=2;i<=n;i++){
		int pre=0;
		for(int j=1;j<=m;j++) 
			if(s[i][j]=='1') pre=id[i][j];
			else lft[i][j]=pre;
	}
	for(int j=2;j<=m;j++){
		int pre=0;
		for(int i=1;i<=n;i++)
			if(s[i][j]=='1') pre=id[i][j];
			else up[i][j]=pre;
	}
	for(int i=1;i<=n;i++)
		for(int j=1;j<=m;j++)
			if(s[i][j]=='0') addedge(lft[i][j],up[i][j]);
	
	int t=0;
	for(int i=1;i<=tot;i++){
		++cur;
		if(find(i)) t++;
	}
	
	for(int i=1;i<=tot;i++)
		if(!conx[i]) mark(i);
	
	printf("%d\n",t);
	for(int i=1;i<=n;i++)
		for(int j=1;j<=m;j++)
			if(s[i][j]=='1'){
				if(!mkx[id[i][j]]) printf("%d %d DESNO\n",i,j);
				if(mky[id[i][j]]) printf("%d %d DOLJE\n",i,j);
			}
	
	return 0;
}