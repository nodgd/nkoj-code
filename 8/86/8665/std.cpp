#include <bits/stdc++.h>
using namespace std;
const int N=4e5+5;
int n,a[N];
int ask(int l,int r,int x,int p,int d){
	if(d==-1) return p^x;
	int mid=lower_bound(a+l,a+r,p+(1<<d))-a,t=x>>d&1;
	if(r!=mid&&(l==mid||t)) return ask(mid,r,x,p+(1<<d),d-1);
	if(l!=mid&&(r==mid||!t)) return ask(l,mid,x,p,d-1);
}
int dfs(int l,int r,int p,int d){
	if(d==-1||l==r) return 0;
	int mid=lower_bound(a+l,a+r,p+(1<<d))-a;
	if((mid-l)%2==0) return max(dfs(l,mid,p,d-1),dfs(mid,r,p+(1<<d),d-1));
    int res=2e9;
    for(int i=l;i<mid;i++) res=min(res,ask(mid,r,a[i],p+(1<<d),d-1));
    return res;
}
signed main(){
	scanf("%d",&n);
	for(int i=0;i<n*2;i++) scanf("%d",&a[i]);
	sort(a,a+n*2);
	printf("%d\n",dfs(0,n*2,0,29));
	return 0;
}