#include<cstdio>
#include<cmath>
#include<cstring>
#include<iostream>
#include<algorithm>
#include<queue>
#include<set>
#include<map>
#include<vector>
#include<string>

#define maxn 10000005

using namespace std;

inline long long getint()
{
	long long num=0,flag=1;char c;
	while((c=getchar())<'0'||c>'9')if(c=='-')flag=-1;
	while(c>='0'&&c<='9')num=num*10+c-48,c=getchar();
	return num*flag;
}

int n;
char ans[maxn],s[maxn];
int p[maxn],cnt;
int fail[maxn];

inline void solve(char *a,int len)
{
	fail[1]=0;
	for(int i=2;i<=len;i++)
	{
		int j=fail[i-1];
		while(j&&a[i]!=a[j+1])j=fail[j];
		if(a[i]==a[j+1])j++;fail[i]=j;
	}
	int now=len,lst=1;
	while(now)
	{
		for(int i=lst;i<=len-fail[now];i++)if(i<n)ans[n-i]='1';
		lst=len-(now=fail[now])+2;
	}
}

int main()
{
	while(~scanf("%s",s+1))
	{
		n=strlen(s+1);
		if(n==1){puts("0");continue;}
		for(int i=0;i<n;i++)ans[i]='0';cnt=0;
		for(int i=1;i<=n;i++)s[i+n]=s[i];
		for(int i=1;i<=n;i++)if(s[i]==s[i+1])p[++cnt]=i;
		if(cnt)ans[0]='0',p[++cnt]=p[1]+n;else ans[0]='1';
		for(int i=0;i<cnt;i++)solve(s+p[i],p[i+1]-p[i]);
		if(!cnt)solve(s,2*n);
		ans[n-1]='0',ans[n]=0;
		puts(ans);
	}
}