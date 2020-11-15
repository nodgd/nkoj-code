#include<stdio.h>
#include<cmath>
#include<cstring>
#include<algorithm>
#include<iostream>
#define ll long long
#define inf 0x3f3f3f3f
#define maxn 100005
using namespace std;
int N,M,T;
int U[maxn],V[maxn];
int fa[maxn],si[maxn];
struct node{int x,y,z;int id;}Q[maxn];
int ret[maxn];
int find(int x){return x==fa[x]?x:find(fa[x]);}
struct awsl{int x,y;}St[maxn];
int Top;
void merge(int x,int y){
	int X=find(x),Y=find(y);
	if(X==Y)return;
	if(si[X]<si[Y])fa[X]=Y,si[Y]+=si[X],St[++Top]=(awsl){X,Y};
	else fa[Y]=X,si[X]+=si[Y],St[++Top]=(awsl){Y,X};
}
void split(int x,int y){fa[x]=x,si[y]-=si[x];}
void solve(int l,int r,int L,int R){
	if(l==r){
		for(int i=L;i<=R;++i)ret[Q[i].id]=l;
		return;
	}
	int mid=l+r>>1,Bot=Top;
	for(int i=l;i<=mid;++i)merge(U[i],V[i]);
	int Pos=L-1,X,Y,V;
	for(int i=L;i<=R;++i){
		X=find(Q[i].x),Y=find(Q[i].y),V=((X==Y)?si[X]:si[X]+si[Y]);
		if(V>=Q[i].z)swap(Q[++Pos],Q[i]);
	}
	solve(mid+1,r,Pos+1,R);
	while(Top>Bot)split(St[Top].x,St[Top].y),Top--;
	solve(l,mid,L,Pos);
}
void init(){
	for(int i=1;i<=N;++i)fa[i]=i,si[i]=1;
}
int main(){
	scanf("%d%d",&N,&M);
	init();
	for(int i=1;i<=M;++i)scanf("%d%d",&U[i],&V[i]);
	scanf("%d",&T);
	int x,y,z;
	for(int i=1;i<=T;++i)scanf("%d%d%d",&x,&y,&z),Q[i]=(node){x,y,z,i};
	solve(1,M,1,T);
	for(int i=1;i<=T;++i)printf("%d\n",ret[i]);
	return 0;
}