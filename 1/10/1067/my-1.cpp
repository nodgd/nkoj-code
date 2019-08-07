#include<iostream>
#include<cstdio>
#include<cstring>
using namespace std;
int s[10001];
int e[10001];
int f[10001];
int main()
{
memset(f,0,sizeof(f));
	int n,k;
scanf("%d %d",&n,&k);
int i,j;
for(i=1;i<=k;i++)
scanf("%d%d",&s[i],&e[i]);
i--;
for(j=n;j>=1;j--)
{
	if(s[i]!=j)
	f[j]=f[j+1]+1;
	else
	{
	  while(s[i]==j)
	  {
		 if(f[j+e[i]]>f[j])
			 f[j]=f[j+e[i]];
			i--;
	}
	  
	}
}
printf("%d",f[1]);
return 0;
}