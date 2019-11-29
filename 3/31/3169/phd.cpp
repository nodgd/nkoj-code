#include<stdio.h>
#include<ctype.h>
#include<cstdlib>
#include<algorithm>
#include<cstring>
#define maxn 200005
#define inf 1999999999
using namespace std;
char buf[1<<20],*p1,*p2;
#define GC (p1==p2&&(p2=(p1=buf)+fread(buf,1,1<<20,stdin),p1==p2)?0:*p1++)
inline int R()
{
	char t=GC;
	int x=0;
	while(!isdigit(t)) t=GC;
	while(isdigit(t)) x=x*10+t-48,t=GC;
	return x;
}
char pbuf[1<<20],*pp=pbuf;
void push(const char c) {
    if(pp-pbuf==(1<<20)) fwrite(pbuf,1,(1<<20),stdout),pp=pbuf;
    *pp++=c;
}
inline void write(int x) {
    static int sta[35];
    int top=0;
    do{sta[top++]=x%10,x/=10;}while(x);
    while(top) push(sta[--top]+'0');
    push('\n');
}
struct node{int ld,rd,maxv,minv;}val[maxn<<1];
int pre[maxn<<1],to[maxn<<1],las[maxn],inc;
int top[maxn],dfn[maxn],inv[maxn],out[maxn],hson[maxn],sz[maxn],par[maxn],dep[maxn],vis[maxn],t;
int fa[maxn][18];
int ls[maxn<<1],rs[maxn<<1],lz[maxn<<1],tot=1;
int seq[maxn];
int n,k,rt;
inline void Merge(node a,node b,node &c)
{
	node t;
	t.maxv=max(a.maxv,b.maxv),t.minv=min(a.minv,b.minv);
	t.ld=max(a.ld,b.ld),t.ld=max(t.ld,b.maxv-a.minv);
	t.rd=max(a.rd,b.rd),t.rd=max(t.rd,a.maxv-b.minv);
	c=t;
}
void update(int p){Merge(val[ls[p]],val[rs[p]],val[p]);}
void putdown(int p)
{
	val[ls[p]].maxv=val[ls[p]].minv=lz[p];
	val[rs[p]].maxv=val[rs[p]].minv=lz[p];
	val[ls[p]].ld=val[ls[p]].rd=0;
	val[rs[p]].ld=val[rs[p]].rd=0;
	lz[ls[p]]=lz[rs[p]]=lz[p],lz[p]=-1;
}
void build(int p,int l,int r)
{
	if(l==r){val[p].maxv=val[p].minv=seq[inv[l]];return;}
	int mid=(l+r)>>1;
	ls[p]=++tot,build(ls[p],l,mid);
	rs[p]=++tot,build(rs[p],mid+1,r);
	update(p);
}
void modify(int p,int l,int r,int x,int y,int v)
{
	if(x<=l&&r<=y){lz[p]=val[p].maxv=val[p].minv=v,val[p].ld=val[p].rd=0;return;}
	if(lz[p]!=-1) putdown(p);
	int mid=(l+r)>>1;
	if(x<=mid&&y>=l) modify(ls[p],l,mid,x,y,v);
	if(y>mid&&x<=r) modify(rs[p],mid+1,r,x,y,v);
	update(p);
}
node query(int p,int l,int r,int x,int y)
{
	if(x<=l&&r<=y){return val[p];}
	if(lz[p]!=-1) putdown(p);
	int mid=(l+r)>>1,f1=0,f2=0;
	node r1,r2,r3;
	if(x<=mid&&y>=l) r1=query(ls[p],l,mid,x,y),f1=1;
	if(y>mid&&x<=r) r2=query(rs[p],mid+1,r,x,y),f2=1;
	if(f1+f2==1) return f1?r1:r2;
	Merge(r1,r2,r3);
	return r3;
}
void ins(int x,int y)
{
	pre[++inc]=las[x];
	las[x]=inc,to[inc]=y;
}
void findEdge(int x,int f)
{
	int mmax=0;
	fa[x][0]=par[x]=f,dep[x]=dep[f]+1,sz[x]=1;
	for(int i=1;i<=17;i++) fa[x][i]=fa[fa[x][i-1]][i-1];
	for(int i=las[x];i;i=pre[i])
	{
		if(to[i]==f) continue;
		findEdge(to[i],x);
		sz[x]+=sz[to[i]];
		if(sz[to[i]]>mmax) hson[x]=to[i],mmax=sz[to[i]];
	}
}
void connectEdge(int x,int anc)
{
	top[x]=anc,dfn[x]=++t,inv[t]=x,vis[x]=1;
	if(hson[x]) connectEdge(hson[x],anc);
	for(int i=las[x];i;i=pre[i])
		if(!vis[to[i]]&&hson[x]!=to[i]) connectEdge(to[i],to[i]);
	out[x]=t;
}
int ask(int x,int y)
{
	int f=1,ans=0;
	node t;
	int lm=inf,rm=0;
	while(top[x]!=top[y])
	{
		if(dep[top[x]]<dep[top[y]]) swap(x,y),f^=1;
		t=query(1,1,n,dfn[top[x]],dfn[x]);
		if(f)
		{
			ans=max(ans,t.rd);
			ans=max(ans,t.maxv-lm);
			lm=min(lm,t.minv);
		}
		else
		{
			ans=max(ans,t.ld);
			ans=max(ans,rm-t.minv);
			rm=max(rm,t.maxv);
		}
		x=par[top[x]];
	}
	if(dep[x]>dep[y]) swap(x,y),f^=1;
	t=query(1,1,n,dfn[x],dfn[y]);
	ans=max(ans,max(t.maxv-lm,rm-t.minv));
	ans=max(ans,rm-lm);
	if(f) ans=max(ans,t.ld);
	else ans=max(ans,t.rd);
	return ans;
}
void change(int x,int y,int v)
{
	while(top[x]!=top[y])
	{
		if(dep[top[x]]<dep[top[y]]) swap(x,y);
		modify(1,1,n,dfn[top[x]],dfn[x],v);
		x=par[top[x]];
	}
	if(dep[x]>dep[y]) swap(x,y);
	modify(1,1,n,dfn[x],dfn[y],v);
}
int jump(int x,int delta)
{
	for(int i=0;i<=17;i++)
		if((delta>>i)&1) x=fa[x][i];
	return x;
}
int main()
{
	n=R(),k=R(),rt=k;
	for(int i=1;i<=n;i++) seq[i]=R();
	for(int i=1,u,v;i<n;i++) u=R(),v=R(),ins(u,v),ins(v,u);
	findEdge(k,0);
	connectEdge(k,k);
	build(1,1,n);
	memset(lz,-1,sizeof(lz)); 
	int q=R();
	while(q--)
	{
		int c=R(),x,y,d;
		if(c==0) x=R(),y=R(),d=R(),change(x,y,d);
		if(c==1)
		{
			x=R(),d=R();
			if(k==rt) modify(1,1,n,dfn[x],out[x],d);
			else if(dfn[x]<=dfn[rt]&&dfn[rt]<=out[x])
			{
				int del=jump(rt,dep[rt]-dep[x]-1);
				if(dfn[del]>1)modify(1,1,n,1,dfn[del]-1,d);
				if(out[del]<n)modify(1,1,n,out[del]+1,n,d);
			}
			else modify(1,1,n,dfn[x],out[x],d);
		}
		if(c==2) rt=R();
		if(c==3) x=R(),y=R(),write(ask(x,y));
	}
	fwrite(pbuf,1,pp-pbuf,stdout);
	return 0;
}