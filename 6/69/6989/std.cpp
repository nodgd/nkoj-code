using namespace std;
#include <cstdio>
#include <cstring>
#include <algorithm>
#include <cassert>
#define N 200010
#define db double
int input(){
	char ch=getchar();
	while (ch<'0' || ch>'9')
		ch=getchar();
	int x=0;
	do{
		x=x*10+ch-'0';
		ch=getchar();
	}
	while ('0'<=ch && ch<='9');
	return x;
}
int n,m,len;
db p[N][10];
int s[N],t[N];
char _t[N];
int str[N*2];
int sa[N*2],rk[N*2],height[N*2];
void initSA(int s[],int n){
	static int buc[N*2],sa2[N*2],rk2[N*2];
	int S=11;
	for (int i=1;i<=n;++i)
		buc[rk[i]=s[i]+1]++;
	for (int i=1;i<=S;++i)
		buc[i]+=buc[i-1];
	for (int i=n;i>=1;--i)
		sa[buc[rk[i]]--]=i;
	for (int i=1;i==1 || S<n;i<<=1){
		int cnt=0;
		for (int j=n-i+1;j<=n;++j)
			sa2[++cnt]=j;
		for (int j=1;j<=n;++j)
			if (sa[j]>i)
				sa2[++cnt]=sa[j]-i;
		for (int j=1;j<=n;++j)
			rk2[j]=rk[sa2[j]];
		memset(buc,0,sizeof(int)*(S+1));
		for (int j=1;j<=n;++j)
			buc[rk2[j]]++;
		for (int j=1;j<=S;++j)
			buc[j]+=buc[j-1];
		for (int j=n;j>=1;--j)
			sa[buc[rk2[j]]--]=sa2[j];
		S=1;
		rk2[sa[1]]=1;
		for (int j=2;j<=n;++j)
			rk2[sa[j]]=(rk[sa[j]]==rk[sa[j-1]] && (sa[j]+i<=n?rk[sa[j]+i]==rk[sa[j-1]+i]:0)?S:++S);
		memcpy(rk,rk2,sizeof(int)*(n+1));
	}
	for (int i=1,k=0;i<=n;++i)
		if (rk[i]<n){
			if (k) --k;
			int j=sa[rk[i]+1];
			while (i+k<=n && j+k<=n && s[i+k]==s[j+k])
				++k;
			height[rk[i]]=k;
		}
}
int lg[2*N],f[2*N][20];
inline int query(int l,int r){
	int m=lg[r-l+1];
	return min(f[l][m],f[r-(1<<m)+1][m]);
}
inline int lcp(int x,int y){
	y+=n+1;
	if (rk[x]>rk[y])
		swap(x,y);
	return query(rk[x],rk[y]-1);
}
int main(){
	// freopen("password.in","r",stdin);
	// freopen("password.out","w",stdout);
	n=input(),m=input();
	for (int i=1;i<=n;++i){
		s[i]=0;
		for (int j=0;j<=9;++j){
			int x=input();
			p[i][j]=x/1e9;
			s[i]=(p[i][s[i]]<p[i][j]?j:s[i]);
		}
	}
	scanf("%s",_t+1);
	for (int i=1;i<=m;++i)
		t[i]=_t[i]-'0';
	for (int i=1;i<=n;++i)
		str[i]=s[i];
	str[n+1]=10;
	for (int i=1;i<=m;++i)
		str[n+1+i]=t[i];
	initSA(str,len=n+m+1);
	for (int i=1;i<len;++i)
		f[i][0]=height[i];
	for (int i=1;1+(1<<i)<len;++i)
		for (int j=1;j+(1<<i)<len;++j)
			f[j][i]=min(f[j][i-1],f[j+(1<<i-1)][i-1]);
	lg[1]=0;
	for (int i=2;i<=len;++i)
		lg[i]=lg[i>>1]+1;
	db pro=1;
	for (int i=1;i<=m;++i)
		pro*=p[i][s[i]];
	for (int i=1;i+m-1<=n;++i){
		db tmp=pro;
		int x=i-1,y=0;
		while (tmp>1e-9){
			int k=lcp(x+1,y+1);
			x+=k,y+=k;
			if (y==m)
				break;
			tmp=tmp/p[x+1][s[x+1]]*p[x+1][t[y+1]];
			x++,y++;
		}
		printf("%.20lf\n",tmp);
		pro=pro/p[i][s[i]]*p[i+m][s[i+m]];
	}
	return 0;
}