#include <cstdio>
#include <cstdlib>
using namespace std;

const int maxX=105;
const int maxY=6+5;
const int maxc=5005;
const int inf=999999999;

int Mx,My,Np;
bool is_point[maxX][maxY];

int C;
long long conn[maxc];

int gro[maxY];
int ngro[maxY];
int gro_id_cnt[maxY];
int gro_id_map[maxY];

int f_[2][maxc];

inline int _min(const int num1,const int num2)
{
    return num1<num2?num1:num2;
}
inline int _max(const int num1,const int num2)
{
    return num1>num2?num1:num2;
}
void _init_dfs(int i,int gro_cnt,long long gro_con)
{
    int j;
    if(i>My)
    {
        conn[C++]=gro_con;
        return;
    }
    for(j=0;j<=gro_cnt+1;j++)
        _init_dfs(i+1,_max(gro_cnt,j),gro_con|((long long)j<<(i<<2)));
}
void _init_qst(int l,int r)
{
    int i,j;
    long long m,t;
    i=l;j=r;
    m=conn[(i+j)>>1];
    while(i<=j)
    {
        while(conn[i]<m)i++;
        while(conn[j]>m)j--;
        if(i<=j)
        {
            t=conn[i];conn[i]=conn[j];conn[j]=t;
            i++;j--;
        }
    }
    if(i<r)_init_qst(i,r);
    if(l<j)_init_qst(l,j);
}
void _init_conn()
{
    _init_dfs(0,0,0);
    _init_qst(0,C-1);
}
void _shift_gro(int *g)
{
    int i,gro_cnt;
    gro_cnt=0;
    for(i=0;i<=My;i++)
    {
        if(g[i]==0)
            continue;
        if(gro_id_map[g[i]]!=0)
            g[i]=gro_id_map[g[i]];
        else
            g[i]=gro_id_map[g[i]]=++gro_cnt;
    }
    for(i=0;i<=My;i++)
        gro_id_map[i]=0;
}
int _get_conn_id(long long c)
{
    int l=0,r=C-1,mid;
    while(l<r)
    {
        mid=(l+r)>>1;
        if(conn[mid]<c)
            l=mid+1;
        else 
            r=mid;
    }
    return l;
}
void _debug(int tx,int ty,int *f)
{
    /*
    int i,u,cu;
    printf("Debug (%4d,%2d)::\n",tx,ty);
    for(u=0;u<C;u++)
    {
        if(f[u]>=inf)
            continue;
        cu=conn[u];
        printf("f[");
        for(i=0;i<=My;i++)
            printf("%d",(int)((cu>>(i<<2))&15));
        printf("]=%d\n",f[u]);
    }
    printf("\n\n");
    */
}
int main()
{
    // freopen("data10.in","r",stdin);
    // freopen("data10.out","w",stdout);
    int i,tx,ty,np;
    int *f,*ff,*ff_tmp;
    int u,v,gro_cnt;
    long long cu,cv;
    
    scanf("%d",&Np);
    for(i=1;i<=Np;i++)
    {
        scanf("%d%d",&tx,&ty);
        Mx=Mx<tx?tx:Mx;
        My=My<ty?ty:My;
        is_point[--tx][--ty]=true;
    }
    _init_conn();
    
    f=f_[0];
    ff=f_[1];
    np=0;
    for(u=0;u<C;u++)
        f[u]=inf;
    for(v=0;v<C;v++)
        ff[v]=inf;
    f[0]=0;
    _debug(0,-1,f);
    for(tx=0;tx<Mx;tx++)
    {
        for(ty=0;ty<My;ty++)
        {
            np+=is_point[tx][ty];
            for(u=0;u<C;u++)
            {
                if(f[u]>=inf)
                    continue;
                cu=conn[u];
                gro_cnt=0;
                for(i=0;i<=My;i++)
                {
                    gro[i]=(cu>>(i<<2))&15;
                    gro_id_cnt[gro[i]]++;
                    gro_cnt=gro_cnt<gro[i]?gro[i]:gro_cnt;
                }
                if(gro[ty]==0&&gro[ty+1]==0)
                {
                    //none
                    if(is_point[tx][ty]==false||np==Np)
                    {
                        for(i=0;i<=My;i++)
                            ngro[i]=gro[i];
                        _shift_gro(ngro);
                        cv=0;
                        for(i=0;i<=My;i++)
                            cv|=((long long)ngro[i]<<(i<<2));
                        v=_get_conn_id(cv);
                        ff[v]=_min(ff[v],f[u]);
                    }
                    //new at ty
                    for(i=0;i<=My;i++)
                        ngro[i]=gro[i];
                    ngro[ty]=gro_cnt+1;
                    _shift_gro(ngro);
                    cv=0;
                    for(i=0;i<=My;i++)
                        cv|=((long long)ngro[i]<<(i<<2));
                    v=_get_conn_id(cv);
                    ff[v]=_min(ff[v],f[u]+1);
                    //new at ty+1
                    for(i=0;i<=My;i++)
                        ngro[i]=gro[i];
                    ngro[ty+1]=gro_cnt+1;
                    _shift_gro(ngro);
                    cv=0;
                    for(i=0;i<=My;i++)
                    cv|=((long long)ngro[i]<<(i<<2));
                    v=_get_conn_id(cv);
                    ff[v]=_min(ff[v],f[u]+1);
                    //new at ty,ty+1
                    for(i=0;i<=My;i++)
                        ngro[i]=gro[i];
                    ngro[ty]=gro_cnt+1;
                    ngro[ty+1]=gro_cnt+1;
                    _shift_gro(ngro);
                    cv=0;
                    for(i=0;i<=My;i++)
                        cv|=((long long)ngro[i]<<(i<<2));
                    v=_get_conn_id(cv);
                    ff[v]=_min(ff[v],f[u]+2);
                }
                else if(gro[ty]==0&&gro[ty+1]!=0)
                {
                    //stop
                    if(gro_id_cnt[gro[ty+1]]>=2||np==Np)
                    {
                        for(i=0;i<=My;i++)
                            ngro[i]=gro[i];
                        ngro[ty+1]=0;
                        _shift_gro(ngro);
                        cv=0;
                        for(i=0;i<=My;i++)
                            cv|=((long long)ngro[i]<<(i<<2));
                        v=_get_conn_id(cv);
                        ff[v]=_min(ff[v],f[u]);
                    }
                    //continue at ty
                    for(i=0;i<=My;i++)
                        ngro[i]=gro[i];
                    ngro[ty]=gro[ty+1];
                    ngro[ty+1]=0;
                    _shift_gro(ngro);
                    cv=0;
                    for(i=0;i<=My;i++)
                        cv|=((long long)ngro[i]<<(i<<2));
                    v=_get_conn_id(cv);
                    ff[v]=_min(ff[v],f[u]+1);
                    //continue at ty+1
                    for(i=0;i<=My;i++)
                        ngro[i]=gro[i];
                    _shift_gro(ngro);
                    cv=0;
                    for(i=0;i<=My;i++)
                        cv|=((long long)ngro[i]<<(i<<2));
                    v=_get_conn_id(cv);
                    ff[v]=_min(ff[v],f[u]+1);
                    //continue at ty,ty+1
                    for(i=0;i<=My;i++)
                        ngro[i]=gro[i];
                    ngro[ty]=gro[ty+1];
                    _shift_gro(ngro);
                    cv=0;
                    for(i=0;i<=My;i++)
                        cv|=((long long)ngro[i]<<(i<<2));
                    v=_get_conn_id(cv);
                    ff[v]=_min(ff[v],f[u]+2);
                }
                else if(gro[ty]!=0&&gro[ty+1]==0)
                {
                    //stop
                    if(gro_id_cnt[gro[ty]]>=2||np==Np)
                    {
                        for(i=0;i<=My;i++)
                            ngro[i]=gro[i];
                        ngro[ty]=0;
                        _shift_gro(ngro);
                        cv=0;
                        for(i=0;i<=My;i++)
                            cv|=((long long)ngro[i]<<(i<<2));
                        v=_get_conn_id(cv);
                        ff[v]=_min(ff[v],f[u]);
                    }
                    //continue at ty
                    for(i=0;i<=My;i++)
                        ngro[i]=gro[i];
                    _shift_gro(ngro);
                    cv=0;
                    for(i=0;i<=My;i++)
                        cv|=((long long)ngro[i]<<(i<<2));
                    v=_get_conn_id(cv);
                    ff[v]=_min(ff[v],f[u]+1);
                    //continue at ty+1
                    for(i=0;i<=My;i++)
                        ngro[i]=gro[i];
                    ngro[ty+1]=gro[ty];
                    ngro[ty]=0;
                    _shift_gro(ngro);
                    cv=0;
                    for(i=0;i<=My;i++)
                        cv|=((long long)ngro[i]<<(i<<2));
                    v=_get_conn_id(cv);
                    ff[v]=_min(ff[v],f[u]+1);
                    //continue at ty,ty+1
                    for(i=0;i<=My;i++)
                        ngro[i]=gro[i];
                    ngro[ty+1]=gro[ty];
                    _shift_gro(ngro);
                    cv=0;
                    for(i=0;i<=My;i++)
                        cv|=((long long)ngro[i]<<(i<<2));
                    v=_get_conn_id(cv);
                    ff[v]=_min(ff[v],f[u]+2);
                }
                else if(gro[ty]!=0&&gro[ty+1]!=0&&gro[ty]==gro[ty+1])
                {
                    //stop
                    if(gro_id_cnt[gro[ty]]>=3||np==Np)
                    {
                        for(i=0;i<=My;i++)
                            ngro[i]=gro[i];
                        ngro[ty]=0;
                        ngro[ty+1]=0;
                        _shift_gro(ngro);
                        cv=0;
                        for(i=0;i<=My;i++)
                            cv|=((long long)ngro[i]<<(i<<2));
                        v=_get_conn_id(cv);
                        ff[v]=_min(ff[v],f[u]);
                    }
                    //continue at ty
                    for(i=0;i<=My;i++)
                        ngro[i]=gro[i];
                    ngro[ty+1]=0;
                    _shift_gro(ngro);
                    cv=0;
                    for(i=0;i<=My;i++)
                        cv|=((long long)ngro[i]<<(i<<2));
                    v=_get_conn_id(cv);
                    ff[v]=_min(ff[v],f[u]+1);
                    //continue at ty+1
                    for(i=0;i<=My;i++)
                        ngro[i]=gro[i];
                    ngro[ty]=0;
                    _shift_gro(ngro);
                    cv=0;
                    for(i=0;i<=My;i++)
                        cv|=((long long)ngro[i]<<(i<<2));
                    v=_get_conn_id(cv);
                    ff[v]=_min(ff[v],f[u]+1);
                    //continue at ty,ty+1
                    for(i=0;i<=My;i++)
                        ngro[i]=gro[i];
                    _shift_gro(ngro);
                    cv=0;
                    for(i=0;i<=My;i++)
                        cv|=((long long)ngro[i]<<(i<<2));
                    v=_get_conn_id(cv);
                    ff[v]=_min(ff[v],f[u]+2);
                }
                else
                {
                    //stop
                    if(gro_id_cnt[gro[ty]]>=2||gro_id_cnt[gro[ty+1]]>=2||np==Np)
                    {
                        for(i=0;i<=My;i++)
                            ngro[i]=gro[i];
                        for(i=0;i<=My;i++)
                            if(ngro[i]==gro[ty+1])
                                ngro[i]=gro[ty];
                        ngro[ty]=0;
                        ngro[ty+1]=0;
                        _shift_gro(ngro);
                        cv=0;
                        for(i=0;i<=My;i++)
                            cv|=((long long)ngro[i]<<(i<<2));
                        v=_get_conn_id(cv);
                        ff[v]=_min(ff[v],f[u]);
                    }
                    //continue at ty
                    for(i=0;i<=My;i++)
                        ngro[i]=gro[i];
                    for(i=0;i<=My;i++)
                        if(ngro[i]==gro[ty+1])
                            ngro[i]=gro[ty];
                    ngro[ty+1]=0;
                    _shift_gro(ngro);
                    cv=0;
                    for(i=0;i<=My;i++)
                        cv|=((long long)ngro[i]<<(i<<2));
                    v=_get_conn_id(cv);
                    ff[v]=_min(ff[v],f[u]+1);
                    //continue at ty+1
                    for(i=0;i<=My;i++)
                        ngro[i]=gro[i];
                    for(i=0;i<=My;i++)
                        if(ngro[i]==gro[ty+1])
                            ngro[i]=gro[ty];
                    ngro[ty]=0;
                    _shift_gro(ngro);
                    cv=0;
                    for(i=0;i<=My;i++)
                        cv|=((long long)ngro[i]<<(i<<2));
                    v=_get_conn_id(cv);
                    ff[v]=_min(ff[v],f[u]+1);
                    //continue at ty,ty+1
                    for(i=0;i<=My;i++)
                        ngro[i]=gro[i];
                    for(i=0;i<=My;i++)
                        if(ngro[i]==gro[ty+1])
                            ngro[i]=gro[ty];
                    _shift_gro(ngro);
                    cv=0;
                    for(i=0;i<=My;i++)
                    cv|=((long long)ngro[i]<<(i<<2));
                    v=_get_conn_id(cv);
                    ff[v]=_min(ff[v],f[u]+2);
                }
                for(i=0;i<=My;i++)
                {
                    gro[i]=0;
                    gro_id_cnt[i]=0;
                }
            }
            for(u=0;u<C;u++)
                f[u]=inf;
            ff_tmp=f,f=ff,ff=ff_tmp;
            _debug(tx,ty,f);
        }
        for(u=0;u<C;u++)
        {
            if(f[u]>=inf)
                continue;
            cu=conn[u];
            for(i=0;i<=My;i++)
                gro[i]=(cu>>(i<<2))&15;
            if(gro[My]!=0)
                continue;
            for(i=0;i<My;i++)
                ngro[i+1]=gro[i];
            ngro[0]=0;
            cv=0;
            for(i=0;i<=My;i++)
                cv|=((long long)ngro[i]<<(i<<2));
            v=_get_conn_id(cv);
            ff[v]=f[u];
        }
        for(u=0;u<C;u++)
            f[u]=inf;
        ff_tmp=f,f=ff,ff=ff_tmp;
        _debug(tx+1,-1,f);
    }
    printf("%d\n",f[0]);
    return 0;
}
