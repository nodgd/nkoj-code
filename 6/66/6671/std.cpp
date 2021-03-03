// hdhd SAM + 树剖
#include <bits/stdc++.h>
using namespace std;
const int Q=1<<18;
struct SAM{
int mx[Q],tot;
int push(int v)
{
	mx[++tot]=v;
	return tot;
}
int ch[Q][26],par[Q];
int rt,lp;
void Ins(int v)
{
	if(!tot)rt=lp=push(0);
	int np=push(mx[lp]+1),p=lp;
	for(;p&&(!ch[p][v]);p=par[p])
		ch[p][v]=np;
	if(!p)par[np]=rt;
	else{
		int q=ch[p][v];
		if(mx[p]+1==mx[q])par[np]=q;
		else{
			int nq=push(mx[p]+1);
			par[nq]=par[q],par[q]=par[np]=nq;
			for(int i=0;i<26;i++)
				ch[nq][i]=ch[q][i];
			for(;p&&ch[p][v]==q;p=par[p])
				ch[p][v]=nq;
		}
	}
	lp=np;
}
int las[Q],nn[Q];
int bs[Q],top[Q];
int dfs(int x)
{
	int si=1,mx=0;
	for(int y=las[x];y;y=nn[y]){
		int p=dfs(y);
		si+=p;
		if(p>mx)mx=p,bs[x]=y;
	}
	return si;
}
int id[Q],Time;
void dfs(int x,int op)
{
	top[x]=op;
	id[x]=++Time;
	if(bs[x])dfs(bs[x],op);
	for(int y=las[x];y;y=nn[y])
		if(y!=bs[x])dfs(y,y);
}
int Lca(int x,int y)
{
	while(top[x]!=top[y])
		if(mx[top[x]]>mx[top[y]])x=par[top[x]];
		else y=par[top[y]];
	return mx[x]<mx[y]?x:y;
}
void Init()
{
	for(int i=2;i<=tot;i++)
		nn[i]=las[par[i]],las[par[i]]=i;
	dfs(1),dfs(1,1);
}
}p,s;
int rp[Q],rs[Q];
char ss[Q];
int ans[Q];
int m;
struct cer{
	int id,v;
}c[Q];
bool operator<(cer a,cer b)
{return a.v<b.v;}
int d[Q],e[Q],ty[Q],val[Q];
int st[2][Q],v[2][Q],rem[Q];
int vis[2][Q],vp[2][Q],tim=0;
void Book(int ty,int x,int v)
{
	vis[ty][x]=tim;
	vp[ty][x]=v;
}
void DC(int l,int r)
{
	if(l==r)return;
	int mid=(l+r)>>1,owo=d[mid];
	DC(l,mid),DC(mid+1,r);
	for(int i=l;i<=r;i++)
		e[i]=d[i];
	int p1=l,p2=mid+1,pm=l;
	while(p1<=mid&&p2<=r)
		if(p.id[rp[e[p1]+m-1]]<p.id[rp[e[p2]+m-1]])ty[pm]=0,d[pm++]=e[p1++];
		else ty[pm]=1,d[pm++]=e[p2++];
	while(p1<=mid)ty[pm]=0,d[pm++]=e[p1++];
	while(p2<=r)ty[pm]=1,d[pm++]=e[p2++];
	for(int i=l;i<=r;i++)
		val[i]=s.mx[s.Lca(rs[owo],rs[d[i]])];
	for(int i=l+1;i<=r;i++)
		rem[i]=p.mx[p.Lca(rp[d[i]+m-1],rp[d[i-1]+m-1])];
	int t[2]={0};
	++tim;
	for(int i=l;i<=r;i++){
		if(i!=l)
			for(int j=0;j<2;j++)
				if(t[j]){
					v[j][t[j]]=min(v[j][t[j]],rem[i]);
					Book(j,v[j][t[j]],t[j]);
					while(t[j]>1&&v[j][t[j]-1]>=v[j][t[j]])
						v[j][t[j]-1]=v[j][t[j]],--t[j],Book(j,v[j][t[j]],t[j]);
				}
		int o=ty[i];
		st[o][++t[o]]=i;
		v[o][t[o]]=1e9;
		o^=1;
		if(val[i]<=m-1&&vis[o][m-1-val[i]]==tim){
			int sa=vp[o][m-1-val[i]];
			if(v[o][sa]+val[i]!=m-1)continue;
			for(int j=(sa==t[o]?i:st[o][sa+1])-1;j>=st[o][sa];--j)
				if(ty[j]==o&&val[j]>=val[i])
					++ans[d[j]],++ans[d[i]];
		}
	}
	t[0]=t[1]=0;
	++tim;
	for(int i=r;i>=l;--i){
		if(i!=r)
			for(int j=0;j<2;j++)
				if(t[j]){
					v[j][t[j]]=min(v[j][t[j]],rem[i+1]);
					Book(j,v[j][t[j]],t[j]);
					while(t[j]>1&&v[j][t[j]-1]>=v[j][t[j]])
						v[j][t[j]-1]=v[j][t[j]],--t[j],Book(j,v[j][t[j]],t[j]);
				}
		int o=ty[i];
		st[o][++t[o]]=i;
		v[o][t[o]]=1e9;
		o^=1;
		if(val[i]<=m-1&&vis[o][m-1-val[i]]==tim){
			int sa=vp[o][m-1-val[i]];
			if(v[o][sa]+val[i]!=m-1)continue;
			for(int j=(sa==t[o]?i:st[o][sa+1])+1;j<=st[o][sa];j++)
				if(ty[j]==o&&val[j]>val[i])
					++ans[d[j]],++ans[d[i]];
		}
	}
}
bool cmp(int a,int b)
{return s.id[rs[a]]<s.id[rs[b]];}
char pbuf[1<<20],*pp=pbuf;
void push(const char c) {
    if(pp-pbuf==(1<<20))fwrite(pbuf,1,(1<<20),stdout),pp=pbuf;
    *pp++=c;
}
inline void W(int x){
    static int sta[35];
    int top=0;
    do{sta[top++]=x%10,x/=10;}while(x);
    while(top) push(sta[--top]+'0');
    push(' ');
}
int main()
{
	int n;
	scanf("%d%d%s",&n,&m,ss+1);
	for(int i=1;i<=n;i++)p.Ins(ss[i]-'a'),rp[i]=p.lp;
	for(int i=n;i;--i)s.Ins(ss[i]-'a'),rs[i]=s.lp;
	p.Init(),s.Init();
	for(int i=1;i<=n-m+1;i++)
		c[i]=(cer){i,s.id[rs[i]]};
	sort(c+1,c+(n-m+1)+1);
	for(int i=1,j;i<=n-m+1;i=j){
		int x=rs[c[i].id];
		for(j=i+1;j<=n-m+1&&s.mx[s.Lca(x,rs[c[j].id])]>=m;++j);
		for(int k=i;k<j;k++)
			ans[c[k].id]=j-i-1;
	}
	for(int i=1;i<=n-m+1;i++)
		d[i]=i;
	sort(d+1,d+(n-m+1)+1,cmp);
	DC(1,n-m+1);
	for(int i=1;i<=n-m+1;i++)
		W(ans[i]);
	fwrite(pbuf,1,pp-pbuf,stdout);
	return 0;
}
