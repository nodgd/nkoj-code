#include <cstdio>
#include <cstdlib>
#define mid ((l+r)>>1)
using namespace std;
const int maxn=100005,maxm=200005;
const int maxu=300005,P=199999;
const long long inf=0x3fffffffffffffff;


const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;

inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, stdin), rp = rb, *rp ++) : *rp ++;
}

inline int read_int() {
    int x = 0, f = 0;
    char ch = read_char();
    while (ch != '-' && (ch < '0' || ch > '9')) {
        ch = read_char();
    }
    if (ch == '-') {
        f = 1;
        ch = read_char();
    }
    for (x = 0; ch >= '0' && ch <= '9'; ch = read_char()) {
        x = x * 10 + (ch - '0');
    }
    return f ? -x : x;
}

inline int _max(const int &num1,const int &num2)
{
    if(num1>num2)return num1;
    else return num2;
}
int N,M,U,h[maxn];
int maxp[maxm],pp,qq;
struct hash_table
{
    int x[maxu],y[maxu],next[maxu],last[200005];
    int _search_insert(int tx,int ty)
    {
        int i,t=((tx*997)^(ty*799))%P;
        for(i=last[t];i>0;i=next[i])
            if(x[i]==tx&&y[i]==ty)
                return i;
        x[i=++U]=tx;y[i]=ty;
        next[i]=last[t];last[t]=i;
        return -1;
    }
}S;
struct AVL_node
{
    int ls,rs,hei;
    long long l,r;
}p[maxu];
inline int _cmp(const int &num1,const int &num2)
{
    if(num1==-1)return -1;
    if(num2==-1)return 1;
    if(num1==0&&num2==0)return 0;
    if(num1==0&&num2!=0)return -1;
    if(num1!=0&&num2==0)return 1;
    long long t=p[num1].l+p[num1].r-p[num2].l-p[num2].r;
    if(t<0)return -1;
    else if(t>0)return 1;
    else return 0;
}
struct AVL
{
    int root;
    void _recalcul(int i,long long l,long long r)
    {
        p[i].l=l;p[i].r=r;
        if(p[i].ls!=0)_recalcul(p[i].ls,l,mid);
        if(p[i].rs!=0)_recalcul(p[i].rs,mid+1,r);
    }
    void _right_rotate(int &i,bool asd)
    {
        int j=p[i].ls;
        p[i].ls=p[j].rs;
        p[j].rs=i;
        p[i].hei=_max(p[p[i].ls].hei,p[p[i].rs].hei)+1;
        p[j].hei=_max(p[p[j].ls].hei,p[p[j].rs].hei)+1;
        if(asd==true)_recalcul(j,p[i].l,p[i].r);
        i=j;
    }
    void _left_rotate(int &i,bool asd)
    {
        int j=p[i].rs;
        p[i].rs=p[j].ls;
        p[j].ls=i;
        p[i].hei=_max(p[p[i].ls].hei,p[p[i].rs].hei)+1;
        p[j].hei=_max(p[p[j].ls].hei,p[p[j].rs].hei)+1;
        if(asd==true)_recalcul(j,p[i].l,p[i].r);
        i=j;
    }
    void _insert(int &i,long long l,long long r,int j)
    {
        if(i==0)
        {
            i=j;
            p[i].hei=1;
            p[i].l=l;
            p[i].r=r;
            return;
        }
        int t1=_cmp(S.x[i],S.x[j]),t2=_cmp(S.y[i],S.y[j]);
        if(t1==1||(t1==0&&t2==1))
        {
            _insert(p[i].ls,l,mid,j);
            if(p[p[i].ls].hei==p[p[i].rs].hei+2)
            {
                if(p[p[i].ls].hei==p[p[p[i].ls].ls].hei+2)
                     _left_rotate(p[i].ls,false);
                _right_rotate(i,true);
            }
        }
        else
        {
            _insert(p[i].rs,mid+1,r,j);
            if(p[p[i].rs].hei==p[p[i].ls].hei+2)
            {
                if(p[p[i].rs].hei==p[p[p[i].rs].rs].hei+2)
                    _right_rotate(p[i].rs,false);
                _left_rotate(i,true);
            }
        }
        p[i].hei=_max(p[p[i].ls].hei,p[p[i].rs].hei)+1;
    }
    void _insert(int j)
    {
        _insert(root,0,0x3fffffffffffffff,j);
    }
}T;
void _seg_build(int l,int r)
{
    maxp[(l+r)|(l!=r)]=l;
    if(l<r)_seg_build(l,mid),_seg_build(mid+1,r);
}
inline void _pushup(int l,int r)
{
    int i=(l+r)|(l!=r),ls=(l+mid)|(l!=mid),rs=(mid+1+r)|(mid+1!=r);
    if(_cmp(h[maxp[ls]],h[maxp[rs]])>=0)maxp[i]=maxp[ls];
    else maxp[i]=maxp[rs];
}
void _seg_modify(int l,int r)
{
    if(pp<=l&&r<=pp)return;
    if(pp<=mid)_seg_modify(l,mid);
    if(pp>mid)_seg_modify(mid+1,r);
    _pushup(l,r);
}
int _seg_search(int l,int r)
{
    int i=(l+r)|(l!=r),t1=-1,t2=-1;
    if(pp<=l&&r<=qq)return maxp[i];
    if(pp<=mid)t1=_seg_search(l,mid);
    if(qq>mid)t2=_seg_search(mid+1,r);
    if(_cmp(h[t1],h[t2])==-1)t1=t2;
    return t1;
}
void _init()
{
    int i;
    U=1;
    p[1].hei=1;
    p[1].l=0;
    p[1].r=inf;
    T.root=1;
    for(i=1;i<=N;i++)h[i]=1;
    _seg_build(1,N);
}
void _C()
{
    int L,R,K;
    L = read_int();
    R = read_int();
    K = read_int();
    if((h[K]=S._search_insert(h[L],h[R]))<0)
        T._insert(h[K]=U);
    pp=K;qq=h[K];
    _seg_modify(1,N);
}
void _Q()
{
    int L,R,t;
    L = read_int();
    R = read_int();
    pp=L;qq=R;
    t=_seg_search(1,N);
    printf("%d\n", t);
}
int main()
{
    int i;
    char tt;
    N = read_int();
    M = read_int();
    _init();
    for(i=1;i<=M;i++)
    {
        tt = read_char();
        if(tt<'A'||tt>'Z') tt = read_char();
        if(tt=='C')_C();
        else _Q();
    }
    return 0;
}