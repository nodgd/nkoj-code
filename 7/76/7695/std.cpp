#include<bits/stdc++.h>
#define LL long long
#define MAXN 1000000 
using namespace std;
template<typename T>void Read(T &cn)
{
	char c;int sig = 1;
	while(!isdigit(c = getchar()))if(c == '-')sig = -1;cn = c-48;
	while(isdigit(c = getchar()))cn = cn*10+c-48;cn*=sig;
}
template<typename T>void Write(T cn)
{
	if(!cn){putchar('0');return;}
	if(cn<0){putchar('-');cn = 0-cn;}
	int wei = 0;T cm = 0;int cx = cn%10;cn=cn/10;
	while(cn)wei++,cm = cm*10+cn%10,cn=cn/10;
	while(wei--)putchar(cm%10+48),cm=cm/10;
	putchar(cx+48);
}
struct qwe{
	int a,b,ne;
};
qwe a[MAXN*2+1];
int alen;
int head[MAXN+1];
int n;
int f[MAXN*2+1];
int ans[MAXN+1];
int shen[MAXN+1];
int zh[MAXN+1];
void lian(int cn,int cm)
{
	a[++alen].a = cn;
	a[alen].b = cm;
	a[alen].ne = head[cn];
	head[cn] = alen;
}
void dfs(int cn,int fa)
{
	shen[zh[cn] = cn] = 1;
	for(int i = head[cn];i;i = a[i].ne)
	{
		int y = a[i].b;
		if(y == fa)continue;
		dfs(y,cn);
		if(shen[y]+1 > shen[cn])zh[cn] = y,shen[cn] = shen[y]+1;
	}
}
void sou(int cn,int fa,int g[])
{
//	printf("in sou : cn = %d fa = %d\n",cn,fa);
	g[0] = 1;
	if(zh[cn] != cn)sou(zh[cn],cn,g+1),ans[cn] = ans[zh[cn]]+1;
	else ans[cn] = 0;
	for(int i = head[cn];i;i = a[i].ne)
	{
		int y = a[i].b;
		if(y == fa || y == zh[cn])continue;
		sou(y,cn,g + shen[cn]);
		for(int j = 0;j<shen[y];j++)
		{
			g[j+1] = g[j+1] + g[j+shen[cn]];
			if((g[j+1] > g[ans[cn]]) || ((g[j+1] == g[ans[cn]]) && (j+1<ans[cn])))ans[cn] = j+1;
		}
	}
	if(g[ans[cn]] == 1)ans[cn] = 0;
}
int main(int argc, char* argv[])
{
    if (argc == 3) {
        freopen(argv[1], "r", stdin);
        freopen(argv[2], "wb", stdout);
    }
	Read(n);
	alen = 0;
	memset(head,0,sizeof(head));
	for(int i = 1;i<n;i++)
	{
		int bx,by;
		Read(bx);Read(by);
		lian(bx,by);
		lian(by,bx);
	}
	dfs(1,0);
	sou(1,0,f);
	for(int i = 1;i<=n;i++)Write(ans[i]),putchar('\n');
	return 0;
}