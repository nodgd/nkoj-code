#include <bits/stdc++.h>

using namespace std;

const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, stdin), rp = rb, *rp ++) : *rp ++;
}
inline int read_int() {
    int x = 0;
    char ch = read_char(), flag = 0;
    while (ch != '-' && (ch < '0' || ch > '9')) {
        ch = read_char();
    }
    if (ch == '-') {
        flag = 1;
        ch = read_char();
    }
    for (x = 0; ch >= '0' && ch <= '9'; ch = read_char()) {
        x = x * 10 + (ch - '0');
    }
    return flag ? -x : x;
}

#include<iostream>
#include<cstdio>
#include<cstring>
#include<cmath>
#include<algorithm>
#include<queue>
#include<set>
#include<map>
#define mp make_pair
#define fi first
#define se second
#define pb push_back
#define ls (x<<1)
#define rs (x<<1|1)
#define db double
#define inf 2147483647
#define llinf 9223372036854775807
#define ll long long
using namespace std;
int inline read(){
    // int num=0,neg=1;char c=getchar();
    // while(!isdigit(c)){if(c=='-')neg=-1;c=getchar();}
    // while(isdigit(c)){num=(num<<3)+(num<<1)+c-'0';c=getchar();}
    // return num*neg;
	return read_int();
}
const int maxn=200010,mod=998244353;
int n,a[maxn],head[maxn],mx,cnt;vector<int>d[maxn];
struct Edge{
	int nxt,to;
}edge[maxn<<1];
void add_edge(int x,int y){
	edge[++cnt].nxt=head[x];edge[cnt].to=y;head[x]=cnt;
}
int vis[maxn],f[maxn],p[maxn],ans;
void dfs(int x,int fa,int d){
	p[x]=1;f[x]=1;
	for(int i=head[x];i;i=edge[i].nxt){
		int v=edge[i].to;if(v==fa)continue;if(a[v]%d!=0)continue;
		dfs(v,x,d);ans=max(f[x]+f[v],ans);f[x]=max(f[v]+1,f[x]);
	}
}
void work(){
	for(int i=2;i<=mx;i++){
		ans=max(ans,1);if(vis[i])continue;
		for(int j=1;i*j<=mx;j++){
			int now=i*j;vis[now]=1;
			for(int k=0;k<d[now].size();k++)
				if(!p[d[now][k]])dfs(d[now][k],0,i);
		}
		for(int j=1;i*j<=mx;j++){
			int now=i*j;
			for(int k=0;k<d[now].size();k++)p[d[now][k]]=0;
		}
	}
}
int main(){
	n=read();
	for(int i=1;i<=n;i++){
		int x=read();a[i]=x;d[x].pb(i);mx=max(mx,x);
	}
	for(int i=1;i<n;i++){
		int x=read(),y=read();
		add_edge(x,y);add_edge(y,x);
	}work();cout<<ans;return 0;
}