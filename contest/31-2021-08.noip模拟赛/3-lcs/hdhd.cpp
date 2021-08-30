#include <bits/stdc++.h>
#define MOD 998244353
using namespace std;
const int Q=5e5+5;
inline int add(int a,int b)
{a+=b;return a>=MOD?a-MOD:a;}
inline int mul(int a,int b)
{return 1ll*a*b%MOD;}
int e[Q<<1],nn[Q<<1],las[Q],inc=1;
void addd(int x,int y)
{
	e[++inc]=y;
	nn[inc]=las[x];
	las[x]=inc;
}
int top[Q],id[Q],d[Q],ct[Q];
void dfs(int x,int last)
{
	if(d[x]>2)return;
	id[x]=id[last]+1;
	top[x]=last?top[last]:x;
	ct[top[x]]++;
	for(int y,t=las[x];t;t=nn[t])
		if((y=e[t])!=last)
			dfs(y,x);
}
int inv[Q];
int main()
{
	// freopen("lcs.in","r",stdin);
	// freopen("lcs.out","w",stdout);
	int n;
	scanf("%d",&n);
	if(n==1){
		puts("1 1");
		return 0;
	}
	inv[1]=1;
	for(int i=2;i<=n;i++)
		inv[i]=mul(inv[MOD%i],MOD-MOD/i);
	for(int i=1,x,y;i<n;i++)
		scanf("%d%d",&x,&y),d[x]++,d[y]++,addd(x,y),addd(y,x);
	int pi=1,tot=0,owo=1;
	for(int i=1;i<=n;i++){
		if(d[i]==1)++tot,dfs(i,0),owo=mul(owo,ct[i]);
		for(int j=2;j<d[i];j++)pi=mul(pi,j);
	}
	if(pi==1){
		for(int i=1;i<=n;i++){
			int le=id[i]-1,ri=n-id[i];
			if(min(le,ri)==0)printf("1 %d\n",n);
			else printf("2 %d\n",mul(le,ri*2));
		}
		return 0;
	}
	for(int i=1;i<=n;i++){
		int va=owo,tp=top[i];
		if(ct[tp]){
			va=mul(va,inv[ct[tp]]);
			if(id[i]!=1)va=mul(va,id[i]-1);
		}
		int tmp=mul(pi,d[i]);
		printf("%d %d\n",tot-(d[i]==1),mul(va,tmp));
	}
	fprintf(stderr, "clock=%d\n", clock());
	return 0;
}
/*
4
1 2
1 3
1 4
*/
