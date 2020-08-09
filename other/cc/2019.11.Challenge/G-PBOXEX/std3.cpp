//https://www.codechef.com/viewsolution/27849819


#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef pair<ll,int> pii;
#define fi first
#define se second
#define mp make_pair
#define pb push_back
template <typename TYPE> inline void chkmax(TYPE &x,TYPE y){x<y?x=y:0;}
template <typename TYPE> inline void chkmin(TYPE &x,TYPE y){y<x?x=y:0;}
template <typename TYPE> void readint(TYPE &x)
{
	x=0;int f=1;char c;
	for(c=getchar();!isdigit(c);c=getchar())if(c=='-')f=-1;
	for(;isdigit(c);c=getchar())x=x*10+c-'0';
	x*=f;
}
#define int ll
const int MAXN=200005;
const ll INF=(1ll<<50)-1;

int n;
ll a[MAXN];
pii p[MAXN];
struct Data
{
	ll val;
	int x,y;
	Data(){}
	Data(ll val,int x,int y):val(val),x(x),y(y){}
	bool operator <(const Data &b)const{return val<b.val;}
};
Data operator -(pii a,pii b){return Data(a.fi-b.fi,a.se,b.se);}
pii Max[MAXN<<2|1],Min[MAXN<<2|1],lmn[MAXN<<2|1],rmx[MAXN<<2|1];
int lazy[MAXN<<2|1],sum[MAXN<<2|1];
Data res[MAXN<<2|1],cro[MAXN<<2|1];
inline void update(int id)
{
	Max[id]=max(Max[id<<1],Max[id<<1|1]);
	Min[id]=min(Min[id<<1],Min[id<<1|1]);
	sum[id]=min(sum[id<<1],sum[id<<1|1]);
	res[id]=max(max(res[id<<1],res[id<<1|1]),Max[id<<1|1]-Min[id<<1]);
	lmn[id]=lmn[id<<1],rmx[id]=rmx[id<<1|1];
	if(sum[id<<1]<sum[id<<1|1])
		cro[id]=max(max(cro[id<<1],Max[id<<1|1]-Min[id<<1|1]),rmx[id<<1]-Min[id<<1|1]),
		rmx[id]=max(rmx[id<<1],Max[id<<1|1]);
	else if(sum[id<<1]>sum[id<<1|1])
		cro[id]=max(max(cro[id<<1|1],Max[id<<1]-Min[id<<1]),Max[id<<1]-lmn[id<<1|1]),
		lmn[id]=min(Min[id<<1],lmn[id<<1|1]);
	else cro[id]=max(max(cro[id<<1],cro[id<<1|1]),rmx[id<<1]-lmn[id<<1|1]);
}
inline void maintain(int id,int c)
{
	lazy[id]+=c;
	sum[id]+=c;
}
inline void pushdown(int id)
{
	if(!lazy[id])return;
	maintain(id<<1,lazy[id]);
	maintain(id<<1|1,lazy[id]);
	lazy[id]=0;
}
void build(int id,int l,int r)
{
	if(l==r)
	{
		Min[id]=Max[id]=rmx[id]=mp(a[l],l);
		lmn[id]=mp(INF,l);
		cro[id]=res[id]=Data(-INF,l,l);
		return;
	}
	int mid=(l+r)>>1;
	build(id<<1,l,mid);
	build(id<<1|1,mid+1,r);
	update(id);
}
void erase(int id,int l,int r,int x)
{
	if(l==r)
	{
		Min[id]=mp(INF,l);
		Max[id]=rmx[id]=mp(-INF,l);
		lazy[id]=0;
		return;
	}
	pushdown(id);
	int mid=(l+r)>>1;
	if(x<=mid)erase(id<<1,l,mid,x);
	else erase(id<<1|1,mid+1,r,x);
	update(id); 
}
void modify(int id,int l,int r,int ql,int qr,int c)
{
	if(l==ql && r==qr)
	{
		maintain(id,c);
		return;
	}
	pushdown(id);
	int mid=(l+r)>>1;
	if(qr<=mid)modify(id<<1,l,mid,ql,qr,c);
	else if(ql>mid)modify(id<<1|1,mid+1,r,ql,qr,c);
	else modify(id<<1,l,mid,ql,mid,c),modify(id<<1|1,mid+1,r,mid+1,qr,c);
	update(id); 
}
/*int query(int id,int l,int r,int ql,int qr)
{
	if(l==ql && r==qr)return sum[id];
	pushdown(id);
	int mid=(l+r)>>1;
	if(qr<=mid)return query(id<<1,l,mid,ql,qr);
	if(ql>mid)return query(id<<1|1,mid+1,r,ql,qr);
	return min(query(id<<1,l,mid,ql,mid),query(id<<1|1,mid+1,r,mid+1,qr));
}
void print(ll x)
{
	if(x>=INF/2)cerr<<"+inf";
	else if(x<=-INF/2)cerr<<"-inf";
	else cerr<<x;
}
void debug(int id,int l,int r,int dep)
{
	for(int i=0;i<dep;++i)cerr<<"\t";
	cerr<<id<<" ["<<l<<","<<r<<"] Max:";print(Max[id].fi);
	cerr<<" Min:";print(Min[id].fi);
	cerr<<" sum:";print(sum[id]);
	cerr<<" lmn:";print(lmn[id].fi);
	cerr<<" rmx:";print(rmx[id].fi);
	cerr<<" res:";print(res[id].val);
	cerr<<" cro:";print(cro[id].val);cerr<<endl;
	if(l==r)return;
	int mid=(l+r)>>1;
	pushdown(id);
	debug(id<<1,l,mid,dep+1);
	debug(id<<1|1,mid+1,r,dep+1);
}*/

signed main()
{
	// #ifndef ONLINE_JUDGE
	// freopen("code.in","r",stdin);
	// freopen("code.out","w",stdout);
	// #endif
	ll ans=0;
	readint(n);
	for(int i=1;i<=n;++i)readint(p[i].fi),readint(p[i].se);
	sort(p+1,p+n+1);
	for(int i=1;i<=n;++i)a[i]=p[i].se;
//for(int i=1;i<=n;++i)cerr<<a[i]<<" ";cerr<<endl;
	build(1,1,n);
	bool flag=1;
	for(int i=1;(i<<1)<=n;++i)
	{
		if(!flag){printf("%lld\n",ans);continue;}
		Data d=max(res[1],sum[1]?Max[1]-Min[1]:cro[1]);
		if(d.val<=0){flag=0;printf("%lld\n",ans);continue;}
		erase(1,1,n,d.x);
		erase(1,1,n,d.y);
		if(d.y<d.x)modify(1,1,n,d.y+1,d.x,1);
		else modify(1,1,n,d.x+1,d.y,-1);
		printf("%lld\n",ans+=d.val);
//cerr<<d.x<<" "<<d.y<<" "<<d.val<<endl;
//for(int j=1;j<=n;++j)cerr<<query(1,1,n,j,j)<<" ";cerr<<endl;
//debug(1,1,n,0);
	}
	return 0;
}