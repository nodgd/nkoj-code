#include <cstdio>
#include <cstdlib>
using namespace std;
long long f[20][20];
int dx[9]={0,-2,-2,-1,-1,1,1,2,2},dy[9]={0,-1,1,-2,2,-2,2,-1,1};
int main()
{
    int n,m,X,Y,i,j,k;
    bool p;
    scanf("%d%d%d%d",&n,&m,&X,&Y);
    for(i=0;i<=n;i++)
        for(j=0;j<=m;j++)
        {
            p=true;
            for(k=0;k<=8;k++)
                if(i==X+dx[k]&&j==Y+dy[k])
                    p=false;
            if(p==false)
                f[i][j]=0;
            else 
            {
                if(i==0&&j==0)f[i][j]=1;
                else if(i==0)f[i][j]=f[i][j-1];
                else if(j==0)f[i][j]=f[i-1][j];
                else f[i][j]=f[i-1][j]+f[i][j-1];
            }
        }
    printf("%lld",f[n][m]);
    return 0;
}