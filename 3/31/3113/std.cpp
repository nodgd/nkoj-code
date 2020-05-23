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

#include <vector>
#include <cstdio>
#include <string>
#include <cstring>
#include <iostream>
#include <algorithm>
using namespace std;
typedef long long ll;
 
const int N=5e5+5;
const int K=5e1+1;
const int LogN=28;
 
int n,m,k,q,pos[N];
vector <int> tmp[N];
struct Node {int id,col;} A[N];
struct Edge {int u,v,col;} E[N];
 
template <typename _Tp> inline void IN(_Tp&x) {
    x = read_int();
	// char ch;bool flag=0;x=0;
	// while(ch=getchar(),!isdigit(ch)) if(ch=='-') flag=1;
	// while(isdigit(ch)) x=x*10+ch-'0',ch=getchar();
	// if(flag) x=-x;
}
 
struct DSU {
	int fa[N],rk[N],dis[N],res;
	void solve(int&u,int&r) {while(fa[u]) r^=dis[u],u=fa[u];}
	bool check(int id) {
		int u=E[id].u,v=E[id].v;res=0;
		return solve(u,res),solve(v,res),(u!=v)||res;
	}
	Edge merge(int u,int v) {
		res=1,solve(u,res),solve(v,res);
		if(u==v) return (Edge){0,0,0};
		rk[u]>rk[v]?swap(u,v):void(),fa[u]=v,dis[u]=res;
		return (Edge){u,v,(rk[u]==rk[v])?rk[v]++:rk[v]};
	}
}dsu[K];
 
struct Segment_Tree {
	#define mid ((l+r)>>1)
	#define lc(x) ((x)<<1)
	#define rc(x) ((x)<<1|1)
	vector <Edge> tag[N<<2],sta[LogN];
	void Insert(int x,int dep) {
		sta[dep].clear();
		for(Edge now:tag[x]) sta[dep].push_back(dsu[now.col].merge(now.u,now.v));
	}
	void Delete(int x,int dep) {
		for(int i=tag[x].size()-1;~i;--i) if(sta[dep][i].u) {
			int u=sta[dep][i].u,v=sta[dep][i].v,c=tag[x][i].col;
			dsu[c].fa[u]=dsu[c].dis[u]=0,dsu[c].rk[v]=sta[dep][i].col;
		}
	}
	void update(int x,int l,int r,int L,int R,Edge res) {
		if(l>R||L>r) return void();
		if(L<=l&&r<=R) return tag[x].push_back(res),void();
		update(lc(x),l,mid,L,R,res),update(rc(x),mid+1,r,L,R,res);
	}
	void solve(int x,int l,int r,int dep) {
		Insert(x,dep);
		if(l!=r) return solve(lc(x),l,mid,dep+1),solve(rc(x),mid+1,r,dep+1),Delete(x,dep),void();
		++pos[A[l].id];
		dsu[A[l].col].check(A[l].id)?(puts("YES"),E[A[l].id].col=A[l].col):puts("NO");
		return update(1,1,q,r+1,tmp[A[l].id][pos[A[l].id]]-1,E[A[l].id]),Delete(x,dep);
	}
}Tree;
 
int main() {
	IN(n),IN(m),IN(k),IN(q);
	for(int i=1;i<=m;++i) IN(E[i].u),IN(E[i].v);
	for(int i=1;i<=q;++i) IN(A[i].id),IN(A[i].col),tmp[A[i].id].push_back(i);
	for(int i=1;i<=m;++i) tmp[i].push_back(q+1);
	Tree.solve(1,1,q,0);
	return 0;
}