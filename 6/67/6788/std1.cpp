#include<bits/stdc++.h>
using namespace std;
const int N=1e6+5;
int n,m,q,ts,yjy,x,y,pos,aii;
int rt[N],a[N],ds;
char s[10];
int t2[N*4];
struct T{
	int l,r,x;
}t[N*21];
struct D{
	int o,x,y;
}d[N];
void binary(int v,int l,int r){
	if(l==r)
	{
		t2[v]=a[l];
		return;
	}
	int m=l+r>>1;
	binary(v*2,l,m);binary(v*2+1,m+1,r);
	t2[v]=min(t2[v*2],t2[v*2+1]);
}
void add(int v,int l,int r,int x,int y){
	if(l==r){
		t2[v]+=y;
		return;
	}
	int m=l+r>>1;
	if(x<=m)add(v*2,l,m,x,y);else add(v*2+1,m+1,r,x,y);
	t2[v]=min(t2[v*2],t2[v*2+1]);
}
bool ck(int v,int v2){
	return v?t[v].x:t2[v2]>=pos;
}
void ch(int &v,int v2,int l,int r,int x,int y){
	if(!v)v=++ts;
	if(l==r){
		t[v].x=y;
		return;
	}
	int m=l+r>>1;
	if(x<=m)ch(t[v].l,v2*2,l,m,x,y);else ch(t[v].r,v2*2+1,m+1,r,x,y);
	t[v].x=ck(t[v].l,v2*2)&ck(t[v].r,v2*2+1);
}
int query_up(int v,int v2,int l,int r,int x){
	if(r<=x&&ck(v,v2))return r-l+1;
	if(l==r)return ck(v,v2);
	int m=l+r>>1;
	if(x<=m)return query_up(t[v].l,v2*2,l,m,x);
	int L=query_up(t[v].r,v2*2+1,m+1,r,x);
	if(L==x-m)return query_up(t[v].l,v2*2,l,m,m)+L;
	return L;
}
int query_down(int v,int v2,int l,int r,int x){
	if(x<=l&&ck(v,v2))return r-l+1;
	if(l==r)return ck(v,v2);
	int m=l+r>>1;
	if(x>m)return query_down(t[v].r,v2*2+1,m+1,r,x);
	int L=query_down(t[v].l,v2*2,l,m,x);
	if(L==m-x+1)return query_down(t[v].r,v2*2+1,m+1,r,m+1)+L;
	return L;
}
int main(){
	scanf("%d%d",&n,&m);
	for(int i=1; i<=n; i++) scanf("%d",&a[i]);
	binary(1,1,n);
	for(scanf("%d\n",&q);q--;){
		scanf("%s",s);
		if(s[0]=='l'){
			scanf("\n");
			yjy=0;
			for(int i=1; i<=ds; i++){
				if(d[i].o)add(1,1,n,d[i].x,-1);
				else add(1,1,n,d[i].x,1);
				rt[d[i].y]=0;
			}
			ds=0;
			continue;
		}
		if(s[0]=='r'){
			scanf("\n");
			yjy=1;
			for(int i=1; i<=ds; i++){
				if(d[i].o)add(1,1,n,d[i].x,-1);
				else add(1,1,n,d[i].x,1);
				rt[d[i].y]=0;
			}
			ds=0;
			continue;
		}
		scanf("%d%d\n",&x,&y);
		pos=yjy?m-y+1:y;
		if(s[0]=='a'){
			d[++ds]=(D){0,x,y};
			ch(rt[y],1,1,n,x,1);
			continue;
		}
		if(s[0]=='d'){
			d[++ds]=(D){1,x,y};
			ch(rt[y],1,1,n,x,0);
			continue;
		}
		
		if(s[1]=='u'){
			aii=query_up(rt[y],1,1,n,x);
			printf("%d\n",aii);
			continue;
		}
		if(s[1]=='d'){
			aii=query_down(rt[y],1,1,n,x);
			printf("%d\n",aii);
			continue;
		}
	}
	fprintf(stderr, "std1 clock=%d\n", clock());
}