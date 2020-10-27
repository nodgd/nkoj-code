#include <cstdio>
#include <cstdlib>
using namespace std;
const int maxn=305;
const int maxlen=805;
int N,M,K,q[maxn];
int MM,x[maxn],y[maxn],next[maxn],last[maxn];
void _addpath(int a,int b)
{
    x[++MM]=a;y[MM]=b;
    next[MM]=last[a];last[a]=MM;
}
struct big_num
{
    short h[maxlen];
    int len;
};
void _put(big_num &a)
{
    int i;
    if(a.len==0)putchar('0');
    for(i=a.len;i>=1;i--)putchar(a.h[i]+'0');
}
void _clear(big_num &a)
{
    int i;
    for(i=0;i<=a.len;i++)a.h[i]=0;
    a.len=0;
}
void _give(int a,big_num &b)
{
    int i;
    _clear(b);
    for(i=1;a!=0;i++)
    {
        b.h[i]=a%10;
        a/=10;
    }
    b.len=i-1;
}
void _give(big_num &a,big_num &c)
{
    int i;
    _clear(c);
    for(i=1;i<=a.len;i++)c.h[i]=a.h[i];
    c.len=a.len;
}
void _add(big_num &a,big_num &b,big_num &c)
{
    int i;
    _clear(c);
    for(i=1;i<=a.len||i<=b.len;i++)
    {
        c.h[i]=a.h[i]+b.h[i]+c.h[i-1]/10;
        c.h[i-1]%=10;
    }
    while(c.h[i-1]>=10)
    {
        c.h[i]=c.h[i-1]/10;
        c.h[i-1]%=10;
        i++;
    }
    c.len=i-1;
}
void _subt(big_num &a,big_num &b,big_num &c)
{
    int i;
    _clear(c);
    for(i=1;i<=a.len;i++)
    {
        c.h[i]=a.h[i]-b.h[i];
        if(c.h[i-1]<0)c.h[i-1]+=10,c.h[i]--;
    }
    while(i>=1&&c.h[i]==0)i--;
    c.len=i;
}
void _mutl(big_num &a,int b,big_num &c)
{
    int i;
    _clear(c);
    for(i=1;i<=a.len;i++)
    {
        c.h[i]=a.h[i]*b+c.h[i-1]/10;
        c.h[i-1]%=10;
    }
    while(c.h[i-1]>=10)
    {
        c.h[i]=c.h[i-1]/10;
        c.h[i-1]%=10;
        i++;
    }
    c.len=i-1;
}
void _divi(big_num &a,int b,big_num &c)
{
    int i;
    _give(a,c);
    for(i=c.len;i>=1;i--)
    {
        c.h[i-1]+=c.h[i]%b*10;
        c.h[i]/=b;
    }
    c.h[0]=0;
    while(c.len>0&&c.h[c.len]==0)c.len--;
}
namespace case1
{
    big_num ans,t1;
    void _work()
    {
        int i,j,k,t;
        _give(1,ans);
        for(i=2;i<=N;i++)
        {
            _mutl(ans,i,t1);
            _give(t1,ans);
        }
        _put(ans),putchar('\n');
    }
}
namespace case2
{
    int ans;
    char h[maxn];
    void _work()
    {
        int i,j,k,t;
        for(i=1;i<=N;i++)h[i]=i;
        while(true)
        {
            for(i=1,k=0;i<=M;i++)k+=h[x[i]]<h[y[i]];
            ans+=k<=K;
            for(i=N;i>=1&&h[i-1]>h[i];i--);
            if(--i==0)break;
            for(t=h[i],j=N;j>i&&t>h[j];j--);
            h[i]=h[j];h[j]=t;
            for(j=i+1,k=N;j<k;j++,k--)
                t=h[j],h[j]=h[k],h[k]=t;
        }
        printf("%d\n",ans);
    }
}
namespace case3
{
    big_num f[55],sf[55];
    void _work()
    {
        int i,j,k,t;
        _give(1,sf[0]);
        for(i=1;i<=N;i++)
        {
            for(j=1;j<=i;j++)
            {
                if(q[i]==1)_give(sf[j-1],f[j]);
                else if(q[i]==2)_subt(sf[i-1],sf[j-1],f[j]);
                else _give(sf[i-1],f[j]);
            }
            _give(0,sf[0]);
            for(j=1;j<=i;j++)_add(sf[j-1],f[j],sf[j]);
        }
        _put(sf[N]),putchar('\n');
    }
}
namespace case4
{
    big_num f[6][maxn],sf[6][maxn],t1;
    void _work()
    {
        int i,j,k,t;
        for(k=0;k<=K;k++)
            _give(1,sf[k][0]);
        for(i=1;i<=N;i++)
        {
            k=0;
            for(j=1;j<=i;j++)
            {
                if(q[i]==1)_give(sf[k][j-1],f[k][j]);
                else if(q[i]==2)_subt(sf[k][i-1],sf[k][j-1],f[k][j]);
                else _give(sf[k][i-1],f[k][j]);
            }
            for(k=1;k<=K;k++)
            {
                for(j=1;j<=i;j++)
                {
                    if(q[i]==1)
                    {
                        _subt(sf[k-1][i-1],sf[k-1][j-1],t1);
                        _add(t1,sf[k][j-1],f[k][j]);
                    }
                    else if(q[i]==2)
                    {
                        _subt(sf[k][i-1],sf[k][j-1],t1);
                        _add(t1,sf[k-1][j-1],f[k][j]);
                    }
                    else _give(sf[k][i-1],f[k][j]);
                }
            }
            for(k=0;k<=K;k++)
            {
                _give(0,sf[k][0]);
                for(j=1;j<=i;j++)
                    _add(sf[k][j-1],f[k][j],sf[k][j]);
            }
        }
        _put(sf[K][N]),putchar('\n');
        //printf("%d\n",sf[K][N].len);
    }
}
int main()
{
    //freopen("life.in","r",stdin);
    //freopen("life.out","w",stdout);
    int i,j,k,t,a,b;
    scanf("%d%d%d",&N,&M,&K);
    for(i=1;i<=M;i++)
    {
        scanf("%d%d",&a,&b);
        if(a==1)_addpath(b,b+1);
        else _addpath(b+1,b);
        q[b+1]=a+1;
    }
    /*
    if(M==0&&K==0)
        case1::_work();
    else if(N<=10)
        case2::_work();
    else if(K==0)
        case3::_work();
    else if(N<=300)
    */
         case4::_work();
    return 0;
}
