//https://www.codechef.com/viewsolution/27849183

#include<bits/stdc++.h>
#define re register
int p1[200100],p2[200100];
struct des
{
	int mx,mi;
	des operator + (const des&A){return (p1[mx]-p2[mi]>p1[A.mx]-p2[A.mi])?*this:A;}
	des operator * (const des&A){return (des){(p1[mx]>p1[A.mx])?mx:A.mx,(p2[mi]<p2[A.mi])?mi:A.mi};}
	bool operator == (const des&A){if(mx==A.mx&&mi==A.mi)return 1;else {return 0;}}
}nw;
struct seg
{
	des lb,rb,ab,qb,bb,bb1;
	int mi;
	seg operator + (const seg&A)
	{
		seg B;
		B.bb=bb+A.bb+(des){A.ab.mx,ab.mi};
		B.ab=ab*A.ab;
		if(mi<A.mi)B.mi=mi,B.lb=lb,B.rb=rb*A.ab,B.qb=qb;
		else if(mi>A.mi)B.mi=A.mi,B.lb=ab*A.lb,B.rb=A.rb,B.qb=A.qb;
		else B.mi=mi,B.lb=lb,B.rb=A.rb,B.qb=qb+A.qb+(rb*A.lb);
		return B;
	}
	bool operator == (const seg&A){return lb==A.lb&&rb==A.rb&&ab==A.ab&&qb==A.qb&&bb==A.bb&&mi==A.mi;}
}f[800100];
struct par{int s,p;}pp[200100];
inline bool cmp(const par&A,const par&B){return A.s==B.s?A.p<B.p:A.s<B.s;}
int tg[800100];
void pu(re int i){f[i]=f[i*2]+f[i*2+1];}
void pd(re int i)
{
	if(tg[i])
	{
		f[i*2].mi+=tg[i];tg[i*2]+=tg[i];
		f[i*2+1].mi+=tg[i];tg[i*2+1]+=tg[i];
		tg[i]=0;
	}
}
void build(re int i,re int l,re int r)
{
	if(l==r){f[i].rb=f[i].qb=(des){0,0};f[i].lb=f[i].ab=f[i].bb=(des){l,l};return;}
	re int mid=(l+r)/2;
	build(i*2,l,mid);
	build(i*2+1,mid+1,r);
	pu(i);//printf("**%d %d %d %d %d\n",i,f[i].bb.mi,f[i].bb.mx);
}
int l1,r1,x1,ann;
void mdf(re int i,re int l,re int r)
{
	if(((l1<l||l1>r)&&(r1<l||r1>r)))return;
	if(l==r){p1[l]=-1e9-1,p2[l]=1e9+1;return;}
	pd(i);
	re int mid=(l+r)/2;
	mdf(i*2,l,mid);
	mdf(i*2+1,mid+1,r);
	pu(i);
}
void add(re int i,re int l,re int r)
{
	if(l>=l1&&r<=r1){tg[i]+=x1;f[i].mi+=x1;return;}
	pd(i);
	re int mid=(l+r)/2;
	if(l1<=mid)add(i*2,l,mid);
	if(r1>mid)add(i*2+1,mid+1,r);
	pu(i);
}
int main()
{
	//freopen("in.txt","r",stdin);
	p1[0]=-1e9-1;p2[0]=1e9+1;
	re int n;re long long ans=0;
	scanf("%d",&n);
	for(re int i=1;i<=n;i++)scanf("%d%d",&pp[i].s,&pp[i].p);
	std::sort(pp+1,pp+n+1,cmp);
	for(re int i=1;i<=n;i++)p1[i]=p2[i]=pp[i].p;
	build(1,1,n);
	for(re int i=1;i<=n/2;i++)
	{
		if(f[1].mi>0)nw=f[1].ab;
		else nw=f[1].bb+f[1].lb+f[1].rb+f[1].qb;//printf("**%d %d\n",nw.mi,nw.mx);
		if(p1[nw.mx]-p2[nw.mi]<=0)
		{
			for(;i<=n/2;i++)printf("%lld\n",ans);
			return 0;
		}
		ans+=p1[nw.mx]-p2[nw.mi];//printf("**%d %d\n",nw.mx,nw.mi);
		l1=nw.mi;r1=nw.mx;x1=1;
		printf("%lld\n",ans);
		mdf(1,1,n);
		if(l1==r1)continue;
		if(l1>r1)x1=-1,std::swap(l1,r1);
		r1--;
		add(1,1,n);
	}
	return 0;
}