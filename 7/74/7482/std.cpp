#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cctype>
#include <cmath>
#include <algorithm>
#include <iostream>
using namespace std;

const int d[4][2]={{-1,0},{0,1},{1,0},{0,-1}};
const int N=200+5;
const int STATE=(1<<8)+3;
const int Bound=N*N*STATE+111;

struct State{
	int x,y,state;
	State(){}
	State(int _x,int _y,int _state):x(_x),y(_y),state(_state){}
}from[N][N][STATE],q[Bound];
int n,m,sx,sy,tx,ty;
bool vis[N][N][STATE];
char ans[Bound],g[N][N];

inline void print(int x,int y,int state){
	int px,py,pstate,cnt=0;
	while (x!=sx || y!=sy || state){
		px=from[x][y][state].x;
		py=from[x][y][state].y;
		pstate=from[x][y][state].state;
		if (px<x) ans[++cnt]='D';else
		if (px>x) ans[++cnt]='U';else
		if (py<y) ans[++cnt]='R';else
		ans[++cnt]='L';
		x=px;y=py;state=pstate;
	}
	for (int i=cnt;i;--i) putchar(ans[i]);
	puts("");
}

inline void bfs(void){
	int l,r,pos,nowx,nowy,nowstate,nxtx,nxty,nxtstate,tmp;
	bool flag;
	l=r=N*N*STATE;
	pos=l%Bound;q[pos].x=sx;q[pos].y=sy;q[pos].state=0;
	vis[sx][sy][0]=1;
	while (l<=r){
		pos=(l++)%Bound;nowx=q[pos].x;nowy=q[pos].y;nowstate=q[pos].state;
		if (nowx==tx && nowy==ty){print(nowx,nowy,nowstate);return;}
		for (int i=0;i<4;++i){
			nxtx=nowx+d[i][0];nxty=nowy+d[i][1];
			if (nxtx<1 || nxtx>n || nxty<1 || nxty>m || g[nxtx][nxty]=='X') continue;
			if (islower(g[nxtx][nxty])){
				tmp=g[nxtx][nxty]-'a';
				flag=(nowstate>>tmp)&1;
				if (!flag) nxtstate=nowstate^(1<<tmp);else nxtstate=nowstate;
				if (!vis[nxtx][nxty][nxtstate]){
					vis[nxtx][nxty][nxtstate]=1;
					from[nxtx][nxty][nxtstate]=State(nowx,nowy,nowstate);
					if (!flag) pos=(++r)%Bound;else pos=(--l)%Bound;
					q[pos].x=nxtx;q[pos].y=nxty;q[pos].state=nxtstate;
				}
			}else
			if (isupper(g[nxtx][nxty])){
				tmp=g[nxtx][nxty]-'A';
				flag=(nowstate>>tmp)&1;
				if (!flag) continue;else nxtstate=nowstate;
				if (!vis[nxtx][nxty][nxtstate]){
					vis[nxtx][nxty][nxtstate]=1;
					from[nxtx][nxty][nxtstate]=State(nowx,nowy,nowstate);
					pos=(--l)%Bound;
					q[pos].x=nxtx;q[pos].y=nxty;q[pos].state=nxtstate;
				}
			}else{
				nxtstate=nowstate;
				if (!vis[nxtx][nxty][nxtstate]){
					vis[nxtx][nxty][nxtstate]=1;
					from[nxtx][nxty][nxtstate]=State(nowx,nowy,nowstate);
					pos=(--l)%Bound;
					q[pos].x=nxtx;q[pos].y=nxty;q[pos].state=nxtstate;
				}
			}
		}
	}
}

int main(){
	char ch;
	scanf("%d%d",&n,&m);
	for (int i=1;i<=n;++i)
		for (int j=1;j<=m;++j){
			do ch=getchar();while (!isalpha(ch) && ch!='.');
			if (ch=='S') sx=i,sy=j,g[i][j]='.';else
			if (ch=='T') tx=i,ty=j,g[i][j]='.';else
			g[i][j]=ch;
		}
	bfs();
	return 0;
}
