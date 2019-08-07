#include <cstdio>
#include <cstdlib>
using namespace std;
int N,S,time[5005],t[5005],T[5005],f[5005],F[5005],cost[5005];
int main()
{
    int i,j=1;
    scanf("%d%d",&N,&S);
    for(i=1;i<=N;i++)
    {
        scanf("%d%d",&t[i],&f[i]);
        T[i]=T[i-1]+t[i];
        F[i]=F[i-1]+f[i];
        cost[i]=999999999;
    }
    cost[1]=(S+t[1])*f[1]+S*(F[N]-f[1]);
    time[1]=S+t[1];
    for(i=2;i<=N;i++)
        for(j=0;j<i;j++)
            if(cost[i]>cost[j]+(time[j]+T[i]-T[j])*(F[i]-F[j])+S*(F[N]-F[j]))
            {
                cost[i]=cost[j]+(time[j]+T[i]-T[j])*(F[i]-F[j])+S*(F[N]-F[j]);
                time[i]=time[j]+T[i]-T[j];
            }
    printf("%d",cost[N]);
    return 0;
}