#include <cstdio>
#include <cstdlib>
using namespace std;
int V,need[30],G,v[20][30],ans=999999999,now[30];
bool f[20],F[20];
void _dfs(int i,int k)
{
    int j;
    if(i==G+1)
    {
        if(ans>k)
        {
            bool p=true;
            for(j=1;j<=V;j++)
                if(need[j]>now[j])
                {
                    p=false;
                    break;
                }
            if(p==true)
            {
                ans=k;
                for(j=1;j<=G;j++)
                    F[j]=f[j];
            }
        }
        return;
    }
    if(k>ans)return;
    f[i]=true;
    for(j=1;j<=V;j++)
        now[j]+=v[i][j];
    _dfs(i+1,k+1);
    f[i]=false;
    for(j=1;j<=V;j++)
        now[j]-=v[i][j];
    _dfs(i+1,k);
}
int main()
{
    int i,j;
    scanf("%d",&V);
    for(i=1;i<=V;i++)
        scanf("%d",&need[i]);
    scanf("%d",&G);
    for(i=1;i<=G;i++)
        for(j=1;j<=V;j++)
            scanf("%d",&v[i][j]);
    for(i=0;i<=V;i++)now[i]=0;
    for(j=0;j<=G;j++)f[j]=F[j]=false;
    _dfs(1,0);
    printf("%d ",ans);
    for(i=1;i<=G;i++)
        if(F[i]==true)
            printf("%d ",i);
    return 0;
}