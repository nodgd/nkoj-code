#include <cstdio>
#include <cstdlib>
using namespace std;
const int P=1000000007;
int N,M,K,Q,en;
int po[8],ws[2405],ns,ss[156];
int pairr[156][8],Z[8],top,s_cnt[156];
bool vis1[8],vis2[8];
int Mm,mx[10005],my[10005],mnext[10005],mlast[156];
int ans[1005][8];
bool _check_acceptable(int s)
{
    int i,j,k,t;
    for(i=t=0;i<=M;i++)
    {
        k=s%3;s/=3;
        if(k==1)t++;
        else if(k==2)t--;
        if(t<0)return false;
    }
    return t==0;
}
void _init()
{
    int i,j,k,t,s0;
    po[0]=1;
    for(i=1;i<=M;i++)po[i]=po[i-1]*3;
    en=po[M]*3-1;
    for(t=0;t<=en;t++)
        if(_check_acceptable(t)==true)
        {
            ns++;
            ws[t]=ns;
            ss[ns]=t;
            top=0;
            for(i=0;i<=M;i++)
            {
                s0=t/po[i]%3;
                if(s0==0)
                    pairr[ns][i]=-1;
                else if(s0==1)
                    Z[top++]=i;
                else 
                {
                    j=Z[--top];
                    pairr[ns][i]=j;
                    pairr[ns][j]=i;
                }
            }
        }
}
struct DP_File
{
    bool map[1005][8];
    int f[1005][8][156];
    void _insert(int x,int y)
    {
        map[x][y]=true;
    }
    void _work()
    {
        int i,j,k,t,s0,s1,kk,tt,ii;
        int *f1,*f2;
        f[1][0][1]=1;
        for(i=1;i<=N;i++)
        {
            for(j=1;j<=M;j++)
            {
                f1=f[i][j-1];
                f2=f[i][j];
                if(map[i][j]==false)
                {
                    for(k=1;k<=ns;k++)
                    {
                        t=ss[k];
                        s0=t/po[j-1]%3;
                        s1=t/po[j]%3;
                        t-=s0*po[j-1]+s1*po[j];
                        if(s0==0&&s1==0)
                        {
                            tt=t+0*po[j-1]+0*po[j];
                            kk=ws[tt];
                            f2[kk]+=f1[k];
                            if(f2[kk]>=P)f2[kk]-=P;
                            
                            tt=t+1*po[j-1]+2*po[j];
                            kk=ws[tt];
                            f2[kk]+=f1[k];
                            if(f2[kk]>=P)f2[kk]-=P;
                        }
                        else if(s0==0&&s1==1)
                        {
                            tt=t+0*po[j-1]+1*po[j];
                            kk=ws[tt];
                            f2[kk]+=f1[k];
                            if(f2[kk]>=P)f2[kk]-=P;
                            
                            tt=t+1*po[j-1]+0*po[j];
                            kk=ws[tt];
                            f2[kk]+=f1[k];
                            if(f2[kk]>=P)f2[kk]-=P;
                        }
                        else if(s0==0&&s1==2)
                        {
                            tt=t+0*po[j-1]+2*po[j];
                            kk=ws[tt];
                            f2[kk]+=f1[k];
                            if(f2[kk]>=P)f2[kk]-=P;
                            
                            tt=t+2*po[j-1]+0*po[j];
                            kk=ws[tt];
                            f2[kk]+=f1[k];
                            if(f2[kk]>=P)f2[kk]-=P;
                        }
                        else if(s0==1&&s1==0)
                        {
                            tt=t+1*po[j-1]+0*po[j];
                            kk=ws[tt];
                            f2[kk]+=f1[k];
                            if(f2[kk]>=P)f2[kk]-=P;
                            
                            tt=t+0*po[j-1]+1*po[j];
                            kk=ws[tt];
                            f2[kk]+=f1[k];
                            if(f2[kk]>=P)f2[kk]-=P;
                        }
                        else if(s0==1&&s1==1)
                        {
                            tt=t-2*po[pairr[k][j]]+1*po[pairr[k][j]];
                            kk=ws[tt];
                            f2[kk]+=f1[k];
                            if(f2[kk]>=P)f2[kk]-=P;
                        }
                        else if(s0==1&&s1==2)
                        {
                            ;
                        }
                        else if(s0==2&&s1==0)
                        {
                            tt=t+2*po[j-1]+0*po[j];
                            kk=ws[tt];
                            f2[kk]+=f1[k];
                            if(f2[kk]>=P)f2[kk]-=P;
                            
                            tt=t+0*po[j-1]+2*po[j];
                            kk=ws[tt];
                            f2[kk]+=f1[k];
                            if(f2[kk]>=P)f2[kk]-=P;
                        }
                        else if(s0==2&&s1==1)
                        {
                            tt=t+0*po[j-1]+0*po[j];
                            kk=ws[tt];
                            f2[kk]+=f1[k];
                            if(f2[kk]>=P)f2[kk]-=P;
                        }
                        else if(s0==2&&s1==2)
                        {
                            tt=t-1*po[pairr[k][j-1]]+2*po[pairr[k][j-1]];
                            kk=ws[tt];
                            f2[kk]+=f1[k];
                            if(f2[kk]>=P)f2[kk]-=P;
                        }
                    }
                }
                else 
                {
                    for(k=1;k<=ns;k++)
                    {
                        t=ss[k];
                        s0=t/po[j-1]%3;
                        s1=t/po[j]%3;
                        if(s0!=0||s1!=0)continue;
                        f2[k]=f1[k];
                    }
                }
            }
            f1=f[i][M];
            f2=f[i+1][0];
            for(k=1;k<=ns;k++)
            {
                t=ss[k];
                if(t*3>en)break;
                tt=t*3;
                kk=ws[tt];
                f2[kk]+=f1[k];
                if(f2[kk]>=P)f2[kk]-=P;
            }
        }
    }
}F1,F2;
bool _check_merge(int t1,int t2)
{
    int i,j,k,t,c;
    int *pair1,*pair2;
    if(s_cnt[ws[t1]]!=s_cnt[ws[t2]])
        return false;
    for(i=0;i<=M;i++)vis1[i]=false;
    for(i=0;i<=M;i++)vis2[i]=false;
    pair1=pairr[ws[t1]];
    pair2=pairr[ws[t2]];
    for(i=0;i<=M&&t1/po[i]%3==0;i++);
    j=i;
    while(true)
    {
        vis1[i]=true;
        i=M+1-i;
        vis2[i]=true;
        i=pair2[i];
        if(i==-1)return false;
        vis2[i]=true;
        i=M+1-i;
        vis1[i]=true;
        i=pair1[i];
        if(i==-1)return false;
        if(i==j)break;
    }
    for(i=0;i<=M;i++)
        if(t1/po[i]%3!=0&&vis1[i]==false)
            return false;
    for(i=0;i<=M;i++)
        if(t2/po[i]%3!=0&&vis2[i]==false)
            return false;
    return true;
}
void _merge_addpath(int a,int b)
{
    mx[++Mm]=a;my[Mm]=b;
    mnext[Mm]=mlast[a];mlast[a]=Mm;
}
void _merge()
{
    int i,j,k,t,k1,t1,k2,t2,jj;
    int *f1,*f2;
    for(k=1;k<=ns;k++)
    {
        t=ss[k];
        for(i=0;t!=0;i+=(t%3!=0),t/=3);
        s_cnt[k]=i;
    }
    for(k1=1;k1<=ns;k1++)
    {
        t1=ss[k1];
        if(t1%3!=0)continue;
        for(k2=1;k2<=ns;k2++)
        {
            t2=ss[k2];
            if(t2%3!=0)continue;
            if(_check_merge(t1,t2)==true)
                _merge_addpath(k1,k2);
        }
    }
    for(i=1;i<N;i++)
    {
        f1=F1.f[i+1][0];
        f2=F2.f[N+1-i][0];
        for(k1=1;k1<=ns;k1++)
        {
            t1=ss[k1];
            for(j=1;j<=M;j++)
            {
                if(t1/po[j]%3==0)continue;
                for(jj=mlast[k1];jj!=0;jj=mnext[jj])
                {
                    k2=my[jj];
                    t2=ss[k2];
                    if(f1[k1]==0||f2[k2]==0)continue;
                    ans[i][j]+=1ll*f1[k1]*f2[k2]%P;
                    if(ans[i][j]>=P)ans[i][j]-=P;
                }
            }
        }
    }
}
int main()
{
    int i,j,k,t,tx,ty;
    scanf("%d%d%d",&N,&M,&K);
    for(i=1;i<=K;i++)
    {
        scanf("%d%d",&tx,&ty);
        F1._insert(tx,ty);
        F2._insert(N+1-tx,M+1-ty);
    }
    _init();
    F1._work();
    F2._work();
    _merge();
    scanf("%d",&Q);
    for(i=1;i<=Q;i++)
    {
        scanf("%d%d",&tx,&ty);
        printf("%d\n",ans[tx][ty]);
    }
    return 0;
}