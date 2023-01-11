#include<bits/stdc++.h>
using namespace std;
inline int rd(){
	char c=getchar();int sum=0,f=1;
	while(c<'0'||c>'9'){if(c=='-')f=-1;c=getchar();}
	while(c<='9'&&c>='0'){sum=(sum<<3)+(sum<<1)+(c^48);c=getchar();}
	return sum*f;
}
const int N = 5e6+5;
int n,pr[N],cnt,fla,ans,k,pos,sum;
bool vis[N];
int main(){
	int x;
	n=rd();k=rd();fla=1;
	if(n==2){printf("0");return 0;}
	for(int i=2;i<=n;++i){
		if(!vis[i])pr[++cnt]=i;
		for(int j=1;j<=cnt&&i*pr[j]<=n;j++){
			vis[i*pr[j]]=1;
			if(i%pr[j]==0)break;
		}
	}
	if(n-pr[cnt-(!vis[n])]>k){printf("0");return 0;}
	for(int i=cnt;i>1;i--)if(pr[i]-pr[i-1]>k+1){fla=-1,pos=i;break;};
	if(fla<0){
		int i=cnt+vis[n];x=n;
		while(x>=pr[pos]){
			ans++;x=pr[i-1];
			for(int j=1;j<=k&&(vis[x]?1:i--,1)&&x>=pr[pos];j++)--x;
			if(!vis[x])++x;++ans;
		}
		printf("%d",-ans);
		return 0;
	}
	else{
		pr[cnt+=vis[n]]=n;x=pr[cnt];
		int i=cnt;
		while(i>2){
			while(x-pr[i]<=k&&i>2)--i;
			if(x-pr[i]>k)++i;
			x=pr[i]-1;++ans;++sum;
			++ans;
		}
		printf("%d",max(ans-1,1));
	}
	return 0;
}