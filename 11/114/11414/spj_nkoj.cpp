#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>

#define ll long long
#define MAX 1000
#define pb push_back
#define N 50005
using namespace std;
int n,m,map1[MAX+5][MAX+5],map2[MAX+5][MAX+5];
int vis[N], d[N], Fa[N];
vector<int> E[N], F[N];
int fnd(int x) { return x==Fa[x]?x:Fa[x]=fnd(Fa[x]); }

void dfs(int x, int fa) {
	vis[x] = 1;
	for (auto y : E[x]) if (y != fa) {
		if (!vis[y]) dfs(y, x);
		else F[x].pb(y);
	} 
}
void dfs2(int x, int fa) {
	vis[x] = 1;
	for (auto y : F[x]) if (vis[y]) {
		++d[x]; ++d[y]; d[fnd(y)] -= 2;
	}
	for (auto y : E[x]) if (y != fa) {
		if (!vis[y]) dfs2(y, x);
	}
	Fa[x] = fnd(fa);
}
void dfs3(int x, int fa) {
	vis[x] = 1;
	for (auto y : E[x]) if (y != fa) {
		if (!vis[y]) {
			dfs3(y, x);
			d[x] += d[y];
		}
	}
}
int main(int argc, char *argv[]){
    // FILE *f_stdin=fopen(argv[1],"r");//标准输入 
	// FILE *f_out=fopen(argv[2],"r");//选手输出 
	// FILE *f_stdout=fopen(argv[3],"r");//标准输出 
	// FILE *f_w=fopen(argv[4],"r");// 
	// FILE *f_score=fopen(argv[5],"w");//分数输出 
	// FILE *f_wrong=fopen(argv[6],"w");//错误信息
	// int ww=atoi(argv[4]);

    FILE *f_stdin = fopen("input.txt", "r");
    FILE *f_out = fopen("output.txt", "r");
    FILE *f_score = stdout;
    int ww = 1;


	fscanf(f_stdin,"%d%d",&n,&m);
	for(int i=0,u,v;i<m;i++){
		fscanf(f_stdin,"%d%d",&u,&v);
		map1[u][v]=1;
		map1[v][u]=1;
	}
	for(int i=0,u,v;i<m;i++){
		fscanf(f_stdin,"%d%d",&u,&v);
		map2[u][v]=1;
		map2[v][u]=1;
	}
	int chk = 0;
	for(int i=1;i<=n;i++){
		for(int j=1;j<=n;j++){
			if(map1[i][j]!=map2[i][j])chk=1;
		}
	}
	char C[5],S[5] = "YES";
	fscanf(f_out,"%s",&C);
	// fscanf(f_stdout,"%s",&S);
	if(C[0]!=S[0]){
		fprintf(f_score,"0");
		exit(0);
	}
	// if(S[0]=='N'){
	// 	fprintf(f_score,"%d",ww);
	// 	exit(0);
	// }
	int c = 0;
	fscanf(f_out,"%d",&c);
	if(c>15000){
		fprintf(f_score,"0");
		exit(0);
	}
	int w1,w2,w3,w4;
	while(c--){
		fscanf(f_out,"%d%d%d%d",&w1,&w2,&w3,&w4);
		if(map1[w1][w2]!=1||map1[w2][w1]!=1){
		
			fprintf(f_score,"0");
				exit(0);
		}
		map1[w1][w2]--;map1[w2][w1]--;
		if(map1[w3][w4]!=0||map1[w4][w3]!=0){
			fprintf(f_score,"0");
				exit(0);
		}

		map1[w3][w4]++;map1[w4][w3]++;

		for (int i = 1; i <= n; i++) {
			vis[i] = d[i] = 0; Fa[i] = i;
			E[i].clear(); F[i].clear();
		}
		for (int i = 1, u, v; i <= n; i++) {
			for (int j=i+1;j<=n;j++){
				if(map1[i][j]==1){
					E[i].pb(j); E[j].pb(i);		
				}
			}
		}
		dfs(1, 0);
		for (int i = 1; i <= n; i++) {
			if (!vis[i]) {
				fprintf(f_score,"0");
				exit(0);
			} 
			vis[i] = 0;
		}
		dfs2(1, 0);
		for (int i = 1; i <= n; i++) vis[i] = 0;
		dfs3(1, 0);
		for (int i = 1; i <= n; i++) {
			if (d[i] > 1) {
			fprintf(f_score,"0");
				exit(0);
			} 
		}
	}
	for(int i=1;i<=n;i++)
		for(int j=1;j<=n;j++){
			if(map1[i][j]!=map2[i][j]){
				fprintf(f_score,"0");
				exit(0);

			}
	}
	fprintf(f_score,"%d",ww);
//	quitp(100, "Accepted!^ ^");
}
