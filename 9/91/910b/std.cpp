#include<bits/stdc++.h>
using namespace std;
#define fi first
#define se second
#define ll long long
#define pii pair <int,int>
namespace IO{//手写 IO
	char buf[1<<23],*p1=buf,*p2=buf,obuf[1<<23],*O=obuf;
	#define gc() (p1==p2&&(p2=(p1=buf)+fread(buf,1,1<<21,stdin),p1==p2)?EOF:*p1++)
	#define pc(x) (*O++=x)
	#define flush() fwrite(obuf,O-obuf,1,stdout)
	inline void read(int &x){
		bool sign=0; char s=gc(); x=0;
		while(!isdigit(s))sign|=s=='-',s=gc();
		while(isdigit(s))x=(x<<1)+(x<<3)+s-'0',s=gc();
		if(sign)x=-x;
	}
	inline void read(double &x){
		bool sign=0; char s=gc(); x=0;
		while(!isdigit(s))sign|=s=='-',s=gc();
		while(isdigit(s))x=x*10+s-'0',s=gc();
		x+=(gc()-'0')*0.1,x+=(gc()-'0')*0.01;
		if(sign)x=-x;
	}
	inline void print(int x){
		if(x<10)pc(x+'0');
		else print(x/10),pc(x%10+'0');
	}
	inline void print(double x){
		if(x<0)pc('-'),x=-x;
		int d=x; print(d),x-=d;
		pc('.');
		for(int i=0;i<8;i++)x*=10.0,d=(int)x,pc(d+'0'),x-=d;
		pc('\n');
	}
	inline void print(string x){
		for(int i=0;i<x.size();i++)pc(x[i]);
		pc('\n');
	}
}
using namespace IO;
const int N=8e4+5,Q=3e5+5,P=1e6+5; const double eps=1e-9;
struct move {double x,y,t; bool operator < (const move &v) const {return t<v.t;} } a[N],b[N];
struct query {double c; int f;} c[Q];
struct section {double l,r,tl,tr; int pa,pb;} s[N<<2];
int n,m,q,cs,cnt,cinf;
double p[P],inf[P];
void Init(){
	read(n),read(m),read(q),read(a[0].x),read(a[0].y),read(b[0].x),read(b[0].y);
	for(int i=1;i<=n;i++)read(a[i].x),read(a[i].y),read(a[i].t);
	for(int i=1;i<=m;i++)read(b[i].x),read(b[i].y),read(b[i].t);
	for(int i=1;i<=q;i++)read(c[i].c),read(c[i].f),p[++cnt]=c[i].c;
}
bool Equal(double x,double y) {return abs(x-y)<=eps;}//判断两个数是否相等 
double Gap(double a,double b,double c,double d) {return sqrt((a-c)*(a-c)+(b-d)*(b-d));}//欧几里得距离公式
double Calc(int pa,int pb,double t){//求出某一时刻的距离
	double ra=(t-a[pa-1].t)/(a[pa].t-a[pa-1].t),rb=(t-b[pb-1].t)/(b[pb].t-b[pb-1].t);
	double xa=a[pa-1].x+(a[pa].x-a[pa-1].x)*ra,ya=a[pa-1].y+(a[pa].y-a[pa-1].y)*ra;
	double xb=b[pb-1].x+(b[pb].x-b[pb-1].x)*rb,yb=b[pb-1].y+(b[pb].y-b[pb-1].y)*rb;
	return Gap(xa,ya,xb,yb);
}
void Add(double x,double y,double l,double r,int pa,int pb) {s[++cs]={x,y,l,r,pa,pb},p[++cnt]=x,p[++cnt]=y;}//添加区间
void Breakmove(){//顾名思义，打破运动（求区间）
	int pa=1,pb=1;
	while(pa<=n&&pb<=m){
		double l=max(a[pa-1].t,b[pb-1].t),r=min(a[pa].t,b[pb].t),dl=Calc(pa,pb,l),dr=Calc(pa,pb,r);
		double m,d1,d2,L=l,R=r;
		int npa=pa+(r==a[pa].t),npb=pb+(r==b[pb].t);
		if(Equal(dl,dr)&&Equal(Calc(pa,pb,(l+r)/2),dr)) {inf[++cinf]=dl,pa=npa,pb=npb; continue;}//(1)，距离不变，infinity
		while(r-l>eps) {m=(l+r)/2,d1=Calc(pa,pb,m),d2=Calc(pa,pb,m+eps/3); d1<d2?r=m+eps/3:l=m;}//三分求最小值
		if(dl<d1||Equal(dl,d1)||Equal(d2,dr)||d2>dr)Add(dl,dr,L,R,pa,pb);//(2)(3)
		else {m=(l+r)/2,d1=Calc(pa,pb,m); Add(dl,d1,L,m,pa,pb),Add(d1,dr,m,R,pa,pb);}//(4)
		pa=npa,pb=npb;
	}
}
int node,R[N<<3];
struct data {int ls,rs,num;}d[P<<5];
int Modify(int pre,int l,int r,int pos,int v){
	int id=++node; d[id]=d[pre],d[id].num+=v;
	if(l==r)return id;
	int m=l+r>>1;
	if(pos<=m)d[id].ls=Modify(d[pre].ls,l,m,pos,v);
	else d[id].rs=Modify(d[pre].rs,m+1,r,pos,v);
	return id;
}
int Getpos(double x) {return lower_bound(p+1,p+cnt+1,x)-p;}
void Construct(){
	sort(p+1,p+cnt+1),sort(inf+1,inf+cinf+1); cnt=unique(p+1,p+cnt+1)-p-1;
	pii op[N<<3]; int cop=0,pos=1;
	for(int i=1;i<=cs;i++){
		int l=Getpos(s[i].l),r=Getpos(s[i].r);
		if(i!=1) if(l<r)l++; else l--; if(l>r) swap(l,r);//注意区间边界 
		op[++cop]={l,i},op[++cop]={r+1,-i};
	}
	sort(op+1,op+cop+1);
	for(int i=1;i<=cop;i++){
		while(pos<op[i].fi)R[pos+1]=R[pos],pos++;
		if(pos==cnt+1)break;
		R[pos]=Modify(R[pos],1,cs,abs(op[i].se),op[i].se>0?1:-1);
	}
}
int Query(int l,int r,int x,int k){//查找
	if(l==r)return l;
	int m=l+r>>1;
	return k<=d[d[x].ls].num?Query(l,m,d[x].ls,k):Query(m+1,r,d[x].rs,k-d[d[x].ls].num);
}
double Binary_time(int pos,double dis){//二分时间
	section d=s[pos]; int pa=d.pa,pb=d.pb; bool down=d.l>d.r; double l=d.tl,r=d.tr;
	while(r-l>eps) {double m=(l+r)/2,dm=Calc(pa,pb,m); if(dm<dis&&down||dm>=dis&&!down)r=m; else l=m;}
	return (l+r)/2;
}
void Answer(){
	for(int i=1;i<=q;i++){
		int pos=lower_bound(inf+1,inf+cinf+1,c[i].c)-inf;
		if(pos<=cinf&&Equal(inf[pos],c[i].c)||pos>1&&Equal(inf[pos-1],c[i].c)) {print("-2.33"); continue;}//特判infinity
		int p=Getpos(c[i].c);
		if(c[i].f>d[R[p]].num)print("-4.66");//特判f>次数
		else print(Binary_time(Query(1,cs,R[p],c[i].f),c[i].c));
	}
}
int main() {Init(); Breakmove(); Construct(); Answer(); flush();}//后面三个主要函数的首字母重新排序后为 ABC（逃 