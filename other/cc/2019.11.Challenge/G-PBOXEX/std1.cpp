//https://www.cnblogs.com/yuanquming/p/11778976.html
#include<bits/stdc++.h>
#define R register
#define fi first
#define se second
#define fp(i,a,b) for(R int i=(a),I=(b)+1;i<I;++i)
#define fd(i,a,b) for(R int i=(a),I=(b)-1;i>I;--i)
#define go(u) for(int i=head[u],v=e[i].v;i;i=e[i].nx,v=e[i].v)
template<class T>inline bool cmax(T&a,const T&b){return a<b?a=b,1:0;}
template<class T>inline bool cmin(T&a,const T&b){return a>b?a=b,1:0;}
using namespace std;
typedef long long ll;
typedef pair<int,int> pi;
const int N=2e5+5,inf=1e9+7;
struct loli{
	int x,y,v;
	inline loli(){}
	inline loli(R int xx,R int yy,R int vv):x(xx),y(yy),v(vv){}
	inline bool operator <(const loli &b)const{return v<b.v;}
};
struct node;typedef node* ptr;
struct node{
	ptr lc,rc;loli r1,r2;int t,mdv,mnv;pi pmn,smx,mx,mn;
	inline void ppd(R int x){t+=x,mdv+=x,mnv+=x;}
	void upd(){
		mnv=min({lc->mnv,rc->mnv,lc->mdv})+t;
		mdv=rc->mdv+t;
		mx=max(lc->mx,rc->mx);
		mn=min(lc->mn,rc->mn);
		r1=loli(-1,-1,-2*inf);
		r2=max(lc->r2,rc->r2);
		cmax(lc->mnv+t==mnv?r1:r2,lc->r1);
		cmax(rc->mnv+t==mnv?r1:r2,rc->r1);
		if(lc->mdv+t!=mnv){
			R pi vl=(lc->mnv+t==mnv?lc->smx:lc->mx);
			R pi vr=(rc->mnv+t==mnv?rc->pmn:rc->mn);
			cmax(r2,loli(vr.se,vl.se,vl.fi-vr.fi));
		}
		cmax(r2,loli(lc->mn.se,rc->mx.se,rc->mx.fi-lc->mn.fi));
		cmax(r1,loli(rc->mn.se,lc->mx.se,lc->mx.fi-rc->mn.fi));
		pmn=pi(inf,-1),smx=pi(-inf,-1);
		if(lc->mnv+t==mnv)pmn=lc->pmn;
		else{
			pmn=lc->mn;
			if(lc->mdv+t!=mnv)cmin(pmn,rc->pmn);
		}
		if(rc->mnv+t==mnv)smx=rc->smx;
		else{
			smx=rc->mx;
			if(lc->mdv+t!=mnv)cmax(smx,lc->smx);
		}
	}
}e[N<<2],*rt,*pp=e;
pi a[N];int n;ll res;
void build(ptr &p,int l,int r){
	p=++pp;
	if(l==r){
		p->r1=p->r2=loli(l,r,-1);
		p->mn=p->pmn=p->mx=p->smx=pi(a[r].se,r);
		p->t=p->mnv=p->mdv=0;
//		printf("%d %d %d\n",l,r,p->mn.fi);
		return;
	}
	int mid=(l+r)>>1;
	build(p->lc,l,mid),build(p->rc,mid+1,r);
	p->upd();
}
void erase(ptr p,int l,int r,int x){
	if(l==r){
		p->mn=p->pmn=pi(inf,r);
		p->mx=p->smx=pi(-inf,r);
		return;
	}
	int mid=(l+r)>>1;
	x<=mid?erase(p->lc,l,mid,x):erase(p->rc,mid+1,r,x);
	p->upd();
}
void update(ptr p,int l,int r,int ql,int qr,int d){
	if(ql<=l&&qr>=r)return p->ppd(d),void();
	int mid=(l+r)>>1;
	if(ql<=mid)update(p->lc,l,mid,ql,qr,d);
	if(qr>mid)update(p->rc,mid+1,r,ql,qr,d);
	p->upd();
}
int main(){
//	freopen("testdata.in","r",stdin);
	scanf("%d",&n);
	fp(i,1,n)scanf("%d%d",&a[i].fi,&a[i].se);
	sort(a+1,a+1+n),build(rt,1,n);
	fp(i,1,n>>1){
		R loli now=rt->r2;
		if(rt->mnv)cmax(now,rt->r1);
		if(now.v>0){
			res+=now.v;
			erase(rt,1,n,now.x),erase(rt,1,n,now.y);
			if(now.x<now.y)update(rt,1,n,now.x,now.y-1,1);
			else update(rt,1,n,now.y,now.x-1,-1);
		}
		printf("%lld\n",res);
	}
	return 0;
}