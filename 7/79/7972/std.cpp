#include<cstdio>
#include<algorithm>
#include<cstring>
using namespace std;
int n,m;
int main()
{
	scanf("%d%d",&n,&m);
	int ans=0;
	for(int i=1;i<n;i++)ans+=2*min(i,n-i)*m;
	for(int i=1;i<m;i++)ans+=2*min(i,m-i)*n;
	if(n%2==0&&m%2==0)printf("%d\n",ans-2);
	else printf("%d\n",ans);
	printf("%d\n",n*m);
	if(n==1)
	{
		for(int i=1;i<=m/2;i++)
		  printf("1 %d\n1 %d\n",i,m-i+1);
		if(m%2)printf("1 %d\n",m/2+1);
		printf("1 1\n");
		return 0;
	}
	if(m==1)
	{
		for(int i=1;i<=n/2;i++)
		  printf("%d 1\n%d 1\n",i,n-i+1);
		if(m%2)printf("%d 1\n",n/2+1);
		printf("1 1\n");
		return 0;
	}
	if(n==3&&m==2)
	{
		printf("1 1\n2 2\n3 1\n1 2\n2 1\n3 2\n1 1\n");
		return 0;
	}
	printf("1 1\n");
	int v1=n%2,v2=m%2;
	for(int i=2;i<=m/2;i++)printf("%d %d\n%d %d\n",n/2+1+v1,i+m/2+v2,1,i);
	for(int i=2;i<=n/2;i++)
	  for(int j=1;j<=m/2;j++)
	    printf("%d %d\n%d %d\n",i+n/2+v1,j+m/2+v2,i,j);
	printf("\n");
	if(v1)
	{
		for(int i=m;i>m/2+1;i--)
		  printf("%d %d\n%d %d\n",n/2+1,i,n/2+1,i-m/2-1);
	}
	else if(v2)
	{
		for(int i=n;i>n/2+1;i--)
		  printf("%d %d\n%d %d\n",i,m/2+1,i-n/2-1,m/2+1);
		printf("%d %d\n",n/2+1,m/2+1);
	}
	for(int i=n/2;i>=1;i--)
	  for(int j=1;j<=m/2;j++)
	    printf("%d %d\n%d %d\n",i,j+m/2+v2,i+n/2+v1,j);
	if(v1&&v2)
	{
		for(int i=n/2;i>=1;i--)
		  printf("%d %d\n%d %d\n",i,m/2+1,i+n/2+1,m/2+1);
		printf("%d %d\n",n/2+1,m/2+1);
	}
	else if(v1)
	{
		printf("%d %d\n",n/2+1,m/2+1);
		printf("%d %d\n",n/2+1,m/2);
	}
	else if(v2)
	{
		printf("%d %d\n",n/2,m/2+1);
	}
	printf("%d %d\n",n/2+1+v1,m/2+1+v2);
	printf("1 1\n");
	return 0;
}
