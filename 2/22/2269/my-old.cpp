#include <cstdio>
#include <cstdlib>
using namespace std;

const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, stdin), rp = rb, *rp ++) : *rp ++;
}
inline int read_int() {
    int x = 0;
    char ch = read_char(), flag = 0;
    while (ch != '-' && (ch < '0' || ch > '9')) {
        ch = read_char();
    }
    if (ch == '-') {
        flag = 1;
        ch = read_char();
    }
    for (x = 0; ch >= '0' && ch <= '9'; ch = read_char()) {
        x = x * 10 + (ch - '0');
    }
    return flag ? -x : x;
}


const int maxn=200005;
struct point
{
    int x,y;
    bool ans;
    inline friend point operator -(point a,point b)
    {return (point){a.x-b.x,a.y-b.y};}
    inline friend int operator *(point a,point b)
    {
        long long t=(long long)(a.x)*(long long)(b.y)
                   -(long long)(a.y)*(long long)(b.x);
        if(t<0)return -1;
        if(t>0)return 1;
        return 0;
    }
}p[maxn];
int N,D,n,s[maxn];
int H[maxn],pH[maxn],tot=1;
inline void _getnum(int &xx)
{
    xx = read_int();
}
inline int _next(int i)
{
    i+=D;
    if(i>N)i=1;
    if(i<1)i=N;
    return i;
}
inline int _prev(int i)
{
    i-=D;
    if(i>N)i=1;
    if(i<1)i=N;
    return i;
}
void _qst(int l,int r)
{
    int i,j,m,t;
    i=l;j=r;
    m=s[(i+j)>>1];
    while(i<=j)
    {
        while((t=p[s[i]]*p[m])==1||(t==0&&p[s[i]].x<p[m].x))i++;
        while((t=p[s[j]]*p[m])==-1||(t==0&&p[s[j]].x>p[m].x))j--;
        if(i<=j)
        {
            t=s[i];s[i]=s[j];s[j]=t;
            i++;j--;
        }
    }
    if(i<r)_qst(i,r);
    if(l<j)_qst(l,j);
}
bool _cmp(int i,int j)
{
    if(p[i]*p[j]==1)return ((p[j]-p[i])*(p[_next(i)]-p[i])==1);
    else return ((p[_next(j)]-p[j])*(p[i]-p[j])==1);
}
void _shift_up(int i)
{
    int j=i>>1,t=H[i];
    while(j>=1)
    {
        if(_cmp(t,H[j])==true)
        {
            H[i]=H[j];
            pH[H[i]]=i;
            i=j;j=i>>1;
        }
        else break;
    }
    H[i]=t;pH[H[i]]=i;
}
void _shift_down(int i)
{
    int j=i<<1,t=H[i];
    while(j<tot)
    {
        if(j+1<tot&&_cmp(H[j+1],H[j])==true)j++;
        if(_cmp(H[j],t)==true)
        {
            H[i]=H[j];
            pH[H[i]]=i;
            i=j;j=i<<1;
        }
        else break;
    }
    H[i]=t;pH[H[i]]=i;
}
int main()
{
    int i,j,k,u=1,d=1,t;
    _getnum(N);
    _getnum(p[1].x);_getnum(p[1].y);
    for(i=2;i<=N;i++)
    {
        _getnum(p[i].x);_getnum(p[i].y);
        if((t=p[i]*p[d])==1||(t==0&&p[i].x<p[d].x))d=i;
        if((t=p[i]*p[u])==-1||(t==0&&p[i].x<p[u].x))u=i;
    }
    p[u].ans=p[d].ans=true;
    i=d+1;if(i>N)i=1;
    j=d-1;if(j<1)j=N;
    if((p[j]-p[d])*(p[i]-p[d])==1)D=1;
    else D=-1;
    for(i=d,n=0;i!=u;i=_next(i))s[++n]=i;
    s[++n]=u;
    _qst(1,n);
    for(k=1;k<=n;k++)
    {
        i=s[k];
        j=_prev(i);
        if(p[j]*p[i]==1)
        {
            if(H[1]==j)p[i].ans=true;
            if(pH[j]!=0)
            {
                H[pH[j]]=H[--tot];
                H[tot]=0;
                pH[H[j]]=j;
                if(pH[j]<tot)
                {
                    _shift_up(pH[j]);
                    _shift_down(pH[j]);
                }
                pH[j]=0;
            }
        }
        j=_next(i);
        if(p[i]*p[j]==1)
        {
            if(pH[i]==0)
            {
                pH[i]=tot;
                H[tot++]=i;
                _shift_up(tot-1);
            }
            if(H[1]==i)p[i].ans=true;
        }
    }
    for(i=1,k=0;i<=N;i++)if(p[i].ans==true)k++;
    printf("%d\n",k);
    for(i=1;i<=N;i++)if(p[i].ans==true)printf("%d ",i);
    return 0;
}