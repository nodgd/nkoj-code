#include<bits/stdc++.h>
#define cs const
#define pb push_back
using namespace std;
namespace IO{
	cs int Rlen=1<<22|1;
	inline char gc(){
		static char buf[Rlen],*p1,*p2;
		(p1==p2)&&(p2=(p1=buf)+fread(buf,1,Rlen,stdin));
		return p1==p2?EOF:*p1++;
	} int read(){
		int x=0; char c=gc(); while(!isdigit(c)) c=gc();
		while(isdigit(c)) x=(((x<<2)+x)<<1)+(c^48), c=gc(); return x;
	}
} using namespace IO;
cs int N = 1e4 + 50;
vector<int> G[N];
int T, n, m;
void Main(){
	n=read(), m=read(); static int dg[N];
	for(int i=1; i<=n; i++) G[i].clear();
	for(int i=1,x,y; i<=m; i++)
	x=read(), y=read(), G[x].pb(y), G[y].pb(x);
	static int c[N], ban[N]; int nd=n;
	for(int i=1; i<=n; i++) c[i] = i, dg[i] = G[i].size(), ban[i] = false;
	vector<int> S, T; int mx = 0;
	while(nd){
		int mn = n, u = 0;
		for(int i=1; i<=nd; i++)
		if(dg[c[i]]<mn) mn=dg[c[i]], u=c[i];
		if(mx < mn){
			T.clear(); mx = mn;
			for(int i=1; i<=nd; i++) T.pb(c[i]);
		} ban[u] = true; S.pb(u); 
		for(int v : G[u]) ban[v] = true; int nw = 0;
		for(int i=1; i<=nd; i++) if(!ban[c[i]]) c[++nw] = c[i];
		else{ for(int v : G[c[i]]) --dg[v]; }
		nd = nw;
	} cout << T.size() << " ";
	for(int u : T) cout << u << " "; puts("");
	cout << S.size() << " ";
	for(int u : S) cout << u << " "; puts("");
}
int main(){
	#ifdef FSYolanda
	freopen("1.in","r",stdin);
	#endif
	scanf("%d",&T);
	while(T--) Main(); return 0;
}