#include<bits/stdc++.h>
#define N 200005
#define I vector<int>::iterator
using namespace std;
inline int read(){
	int x=0,f=1;char s=getchar();
	while(s<'0'||s>'9'){if(s=='-')f=-1;s=getchar();}
	while(s>='0'&&s<='9'){x=(x<<3)+(x<<1)+s-'0';s=getchar();}
	return x*f;
}
int pri[N],v[N],tot,to[N];
inline void shai(int n){
	for(int i=2;i<=n;++i){
		if(!v[i]){
			v[i]=i;
			pri[++tot]=i;
		}
		for(int j=1;j<=tot;++j){
			if(v[i]<pri[j]||i*pri[j]>n)break;
			v[i*pri[j]]=pri[j];
		}
	}
}
int mp[N];
vector<int> q[N];
inline void init(){
    int n=200000;
	shai(200000);
	mp[1]=1;
	for(int i=1;i<=tot;++i)to[pri[i]]=i;
	for(int i=2;i<=n;++i){
		mp[i]=max(v[i],mp[i/v[i]]);
		q[to[mp[i]]].push_back(i);
	    //cout<<i<<" "<<mp[i]<<endl;
	}
}
int res[N],rt;
int b[N];
inline I get(int x,int n){
	return upper_bound(q[x].begin(),q[x].end(),n);
}
int main(){
//	freopen("gcd.in","r",stdin);
//	freopen("gcd.out","w",stdout);
    init();
	int T=read();
	while(T--){
		int n=read();
		rt=0;
		int ans=0,cnt;
		for(int i=1;i<=tot;++i){
		    b[i]=0;
			if(pri[i]>n)break;
		    I it=get(i,n)--;
		    cnt=distance(q[i].begin(),it);
		    //cout<<pri[i]<<" "<<cnt<<endl;
		    if(cnt&1){
			    if(cnt>1)res[++rt]=pri[i]*2,b[i]=1;
			    cnt--;
			}
			ans+=cnt/2;
		}
		ans+=rt/2;
		printf("%d\n",ans);
		for(int i=1;i<=tot;++i){
			if(pri[i]>n)break;
			for(int j=0;j+1<q[i].size()&&q[i][j+1]<=n;j+=2){
				if(j==0&&b[i]){
					printf("%d %d\n",q[i][j],q[i][j+2]);
					j++;continue;
				}
				printf("%d %d\n",q[i][j],q[i][j+1]);
			}
		}
		for(int i=1;i+1<=rt;i+=2){
			printf("%d %d\n",res[i],res[i+1]);
		}
	}
	return 0;
}