#include <cstdio>
#include <iostream>
#include <algorithm>
#include <vector>
#include <cstring>
#include <queue>
#include <ctime>
#define fi first
#define sc second
using namespace std;

namespace Reader {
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
}

typedef long long ll;
const int N=5e4+5,M=2e5+5,oo=1e9,mod=1e9+7,B=400;
int n,a[N],b[N],c[M],q;
struct Node {
    int id,pos;
}Q[N];
inline int read() {
	return Reader::read_int();
    int x=0,flag=0;char ch=getchar();
    while(ch<'0'||ch>'9') {flag|=(ch=='-');ch=getchar();}
    while('0'<=ch&&ch<='9') {x=(x<<3)+(x<<1)+ch-'0';ch=getchar();}
    return flag?-x:x;
}
inline int mx(int x,int y) {return x>y?x:y;}
inline int mn(int x,int y) {return x<y?x:y;}
inline ll mxl(ll  x,ll  y) {return x>y?x:y;}
inline ll mnl(ll  x,ll  y) {return x<y?x:y;}
inline void swp(int &x,int &y) {x^=y^=x^=y;}
inline int as(int x) {return x>0?x:-x;}
int fr[M],L[505],R[505],tag[505],sum[M];
vector<ll> cnt[505],g[505];
int BB[505],W[M];
inline int lower(int x) {return lower_bound(c+1,c+c[0]+1,x)-c;}
inline void build(int p) {
    int minn=oo,maxn=-oo;
    for(int i=L[p];i<=R[p];++i) minn=mn(minn,sum[i]),maxn=mx(maxn,sum[i]);
    cnt[p].clear(); cnt[p].resize(maxn-minn+1,0);
    g[p].clear(); g[p].resize(maxn-minn+1,0);
    BB[p]=minn;
    for(int i=L[p];i<=R[p];++i) {
        cnt[p][sum[i]-minn]+=(sum[i]-minn)*W[i];
        g[p][sum[i]-minn]+=W[i];
    }
    for(int i=1;i<=maxn-minn;++i) cnt[p][i]+=cnt[p][i-1],g[p][i]+=g[p][i-1];//,printf("%lld %lld\n",cnt[p][i],g[p][i]);
}
inline void prep() {
    for(int i=1;i<=c[0];++i) {
        fr[i]=(i-1)/B+1;
        if(!L[fr[i]]) L[fr[i]]=i;
        R[fr[i]]=i;
    }
    for(int i=1;i<=n;++i) sum[lower(a[i])]++,sum[lower(b[i])]--;
    c[c[0]+1]=c[c[0]];
    for(int i=1;i<=c[0];++i) sum[i]+=sum[i-1],W[i]=c[i+1]-c[i];
    for(int i=1;i<=fr[c[0]];++i) build(i);
}
inline void update(int l,int r,int op) {
    if(l>r) return ;
    if(fr[l]==fr[r]) {
        for(int i=l;i<=r;++i) sum[i]+=op;
        build(fr[l]);
        return ;
    }
    for(int i=l;i<=R[fr[l]];++i) sum[i]+=op;
    for(int i=fr[l]+1;i<fr[r];++i) tag[i]-=op;
    for(int i=L[fr[r]];i<=r;++i) sum[i]+=op;
    build(fr[l]); build(fr[r]);
}
inline ll okg(int p,int pos) {
    if(pos<0) return 0;
    if(pos>=g[p].size()) return g[p].back();
    return g[p][pos];
}
inline ll okcnt(int p,int pos) {
    if(pos<0) return 0;
    if(pos>=cnt[p].size()) return cnt[p].back();
    return cnt[p][pos];
}
inline ll val(int p) {
    int pos=tag[p]-BB[p];
    return (okg(p,pos)*pos-okcnt(p,pos))+((cnt[p].back()-okcnt(p,pos))-(g[p].back()-okg(p,pos))*pos);
}
inline ll query() {
    ll ans=0;
    for(int i=1;i<=fr[c[0]];++i) ans+=val(i);
    return ans;
}
int main() {
    n=read();
    for(int i=1;i<=n;++i) a[i]=read(),c[++c[0]]=a[i];
    for(int i=1;i<=n;++i) b[i]=read(),c[++c[0]]=b[i];
    q=read();
    for(int i=1;i<=q;++i) {
        Q[i].id=read();Q[i].pos=read();
        c[++c[0]]=Q[i].pos;
    }
    sort(c+1,c+c[0]+1);
    c[0]=unique(c+1,c+c[0]+1)-c-1;
    prep();
    printf("%lld\n",query());
    for(int i=1;i<=q;++i) {
        int now=a[Q[i].id];
        if(now<Q[i].pos) update(lower(now),lower(Q[i].pos)-1,-1);
        else update(lower(Q[i].pos),lower(now)-1,1);
        a[Q[i].id]=Q[i].pos;
        printf("%lld\n",query());
    }
	fprintf(stderr, "clock=%d\n", clock());
    return 0;
} 