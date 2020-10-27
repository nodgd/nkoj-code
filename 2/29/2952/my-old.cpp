#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, stdin), rp = rb, *rp ++) : *rp ++;
}
inline i64 read_int() {
    i64 x = 0;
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

using namespace std;
const int maxn=50005,maxt=6000005,P=1048583;
inline void _getnum(long long &xx)
{
    xx = read_int();
    return;
    char tt=getchar();
    while(tt<'0'||tt>'9')tt=getchar();
    for(xx=0;tt>='0'&&tt<='9';tt=getchar())xx=xx*10+(tt-'0');
}
inline int _abs(const int &number)
{
    if(number>=0)return number;
    else return 0-number;
}
int N,n,h[maxt],ls[maxt],rs[maxt];
long long ans=0;
struct point
{
    long long x,y;
    void _get(){_getnum(x);_getnum(y);}
    inline friend bool operator <(const point &a,const point &b)
    {return a.x<b.x||(a.x==b.x&&a.y<b.y);}
}a[maxn],b[maxn],s[maxt];
struct hash_table
{
    long long x[maxt],y[maxt];
    int z[maxt],next[maxt],last[P+5],tot_hash;
    void _insert(long long tx,long long ty)
    {
        int t=(tx%P*12345+ty%P*54321)%P,i;
        for(i=last[t];i!=0;i=next[i])
            if(x[i]==tx&&y[i]==ty)return;
        x[i=++tot_hash]=tx;y[i]=ty;
        next[i]=last[t];last[t]=i;
    }
    void _insert(long long tx,long long ty,int tz)
    {
        int t=(tx%P*12345+ty%P*54321)%P,i;
        for(i=last[t];i!=0;i=next[i])
            if(x[i]==tx&&y[i]==ty)
            {
                z[i]=tz;
                return;
            }
        x[i=++tot_hash]=tx;y[i]=ty;z[i]=tz;
        next[i]=last[t];last[t]=i;
    }
    int _search(long long tx,long long ty)
    {
        int t=(tx%P*12345+ty%P*54321)%P,i;
        for(i=last[t];i!=0;i=next[i])
            if(x[i]==tx&&y[i]==ty)return z[i];
        return 1;
    }
    void _qst(int l,int r)
    {
        int i,j;
        point m,t;
        i=l;j=r;
        m=s[(i+j)>>1];
        while(i<=j)
        {
            while(s[i]<m)i++;
            while(m<s[j])j--;
            if(i<=j)
            {
                t=s[i];s[i]=s[j];s[j]=t;
                i++;j--;
            }
        }
        if(i<r)_qst(i,r);
        if(l<j)_qst(l,j);
    }
    void _output()
    {
        int i;
        n=tot_hash;
        for(i=1;i<=n;i++)
            s[i]=(point){x[i],y[i]};
        _qst(1,n);
    }
}L,R;
inline int _bsearch(const point &t)
{
    int l=1,r=n,mid;
    while(l<r)
    {
        mid=(l+r)>>1;
        if(s[mid]<t)l=mid+1;
        else r=mid;
    }
    return l;
}
void _dfs(int i)
{
    if(ls[i]!=0)
    {
        _dfs(ls[i]);
        ans+=(s[ls[i]].y-s[i].y)/s[i].x*_abs(h[ls[i]]);
        h[i]+=h[ls[i]];
    }
    if(rs[i]!=0)
    {
        _dfs(rs[i]);
        ans+=(s[rs[i]].x-s[i].x)/s[i].y*_abs(h[rs[i]]);
        h[i]+=h[rs[i]];
    }
}
int main()
{
    int i,j,k;
    long long t,tx,ty;
    scanf("%d",&N);
    for(i=1;i<=N;i++)a[i]._get();
    for(i=1;i<=N;i++)b[i]._get();
    tx=a[1].x;ty=a[1].y;
    while(ty!=0)t=tx%ty,tx=ty,ty=t;
    if((t=tx)!=0)
    {
        for(i=1;i<=N;i++)a[i].x/=t,a[i].y/=t;
        for(i=1;i<=N;i++)b[i].x/=t,b[i].y/=t;
    }
    L._insert(1,1);
    for(i=1;i<=N;i++)
    {
        tx=a[i].x;ty=a[i].y;
        while(tx!=0&&ty!=0)
        {
            L._insert(tx,ty);
            if(tx>ty)tx%=ty;
            else ty%=tx;
        }
    }
    for(i=1;i<=N;i++)
    {
        tx=b[i].x;ty=b[i].y;
        while(tx!=0&&ty!=0)
        {
            L._insert(tx,ty);
            if(tx>ty)tx%=ty;
            else ty%=tx;
        }
    }
    L._output();
    //L.clear();
    L._insert(1,0,1);
    R._insert(0,1,1);
    for(i=2;i<=n;i++)
    {
        tx=s[i].x;ty=s[i].y;
        L._insert(tx,ty,i);
        R._insert(tx,ty,i);
        if(tx<ty)
        {
            ls[L._search(tx,ty%tx)]=i;
            L._insert(tx,ty%tx,i);
        }
        else 
        {
            rs[R._search(tx%ty,ty)]=i;
            R._insert(tx%ty,ty,i);
        }
    }
    for(i=1;i<=N;i++)h[_bsearch(a[i])]++;
    for(i=1;i<=N;i++)h[_bsearch(b[i])]--;
    _dfs(1);
    printf("%I64d\n",ans);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}