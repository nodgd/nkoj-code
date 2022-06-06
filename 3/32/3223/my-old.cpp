#include <cstdio>
#include <cstdlib>
#define mid ((l+r)>>1)
using namespace std;
const int maxn=100005,maxm=200005,maxq=400005;
int N,M,Q;
int hm[maxn],hd[maxn];
int qt[maxn],ql[maxn],qr[maxn],qk[maxn];
long long qans[maxn];
int wl[maxq],wr[maxq],wk[maxq];
double wt[maxq],ut[maxn];
int uk[maxn];
long long cm[maxn],cd[maxn];
inline void _getnum(int &xx)
{
    char tt=getchar();
    while(tt<'0'||tt>'9')tt=getchar();
    for(xx=0;tt>='0'&&tt<='9';tt=getchar())xx=xx*10+(tt-'0');
}
char o[35];
inline void _putnum(long long xx)
{
    if(xx==0){putchar('0');return;}
    int i;
    for(i=0;xx!=0;i++,xx/=10)o[i]=xx%10+'0';
    for(i--;i>=0;i--)putchar(o[i]);
}
void _qst1(int l,int r)
{
    int i,j,m,t;
    i=l;j=r;
    m=qt[(i+j)>>1];
    while(i<=j)
    {
        while(qt[i]<m)i++;
        while(qt[j]>m)j--;
        if(i<=j)
        {
            t=qt[i];qt[i]=qt[j];qt[j]=t;
            t=ql[i];ql[i]=ql[j];ql[j]=t;
            t=qr[i];qr[i]=qr[j];qr[j]=t;
            t=qk[i];qk[i]=qk[j];qk[j]=t;
            i++;j--;
        }
    }
    if(i<r)_qst1(i,r);
    if(l<j)_qst1(l,j);
}
struct treap_node
{
    int l,r;
    double tim;
    int up,ls,rs;
}p[maxq];
struct treap
{
    int root,pp,qq,pq,tot_node;
    double rr;
    inline void _right_rotate(int &i)
    {
        int j=p[i].ls;
        p[i].ls=p[j].rs;
        p[j].rs=i;
        i=j;
    }
    inline void _left_rotate(int &i)
    {
        int j=p[i].rs;
        p[i].rs=p[j].ls;
        p[j].ls=i;
        i=j;
    }
    int _merge(int i,int j)
    {
        if(i==0)return j;
        if(j==0)return i;
        if(p[i].up<p[j].up)
        {
            p[i].rs=_merge(p[i].rs,j);
            return i;
        }
        else 
        {
            p[j].ls=_merge(i,p[j].ls);
            return j;
        }
    }
    void _search(int &i)
    {
        if(p[i].ls!=0&&pp<p[i].l)_search(p[i].ls);
        if(p[i].rs!=0&&qq>p[i].r)_search(p[i].rs);
        if(pp<=p[i].l&&p[i].r<=qq)
        {
            wl[++Q]=p[i].l;
            wr[Q]=p[i].r;
            wt[Q]=rr-p[i].tim;
            wk[Q]=pq;
            i=_merge(p[i].ls,p[i].rs);
        }
    }
    void _search(int tl,int tr,double tim,int tk)
    {
        pp=tl;qq=tr;rr=tim;pq=tk;
        _search(root);
    }
    void _insert(int &i)
    {
        if(i==0)
        {
            i=++tot_node;
            p[i].l=pp;
            p[i].r=qq;
            p[i].tim=rr;
            p[i].up=rand();
            return;
        }
        if(qq<p[i].l)
        {
            _insert(p[i].ls);
            if(p[i].up>p[p[i].ls].up)
                _right_rotate(i);
        }
        else if(pp>p[i].r)
        {
            _insert(p[i].rs);
            if(p[i].up>p[p[i].rs].up)
                _left_rotate(i);
        }
    }
    void _insert(int tl,int tr,double tim)
    {
        pp=tl;qq=tr;rr=tim;
        _insert(root);
    }
    int _find_node(int tx)
    {
        int l=1,r=N,i=root;
        while(i!=0)
        {
            if(tx<p[i].l)r=p[i].l-1,i=p[i].ls;
            else if(tx>p[i].r)l=p[i].r+1,i=p[i].rs;
            else return i;
        }
        return -1;
    }
    void _split(int tx)
    {
        int i=_find_node(tx),tr;
        if(i==-1)
        {
            printf("treap!\n");
            exit(0);
        }
        if(tx==p[i].r)return;
        tr=p[i].r;
        p[i].r=tx;
        _insert(tx+1,tr,p[i].tim);
    }
}T;
void _qst2(int l,int r)
{
    int i,j,t;
    double m,tt;
    i=l;j=r;
    m=wt[(i+j)>>1];
    while(i<=j)
    {
        while(wt[i]<m)i++;
        while(wt[j]>m)j--;
        if(i<=j)
        {
            tt=wt[i];wt[i]=wt[j];wt[j]=tt;
            t=wl[i];wl[i]=wl[j];wl[j]=t;
            t=wr[i];wr[i]=wr[j];wr[j]=t;
            t=wk[i];wk[i]=wk[j];wk[j]=t;
            i++;j--;
        }
    }
    if(i<r)_qst2(i,r);
    if(l<j)_qst2(l,j);
}
void _qst3(int l,int r)
{
    int i,j,t;
    double m,tt;
    i=l;j=r;
    m=ut[(i+j)>>1];
    while(i<=j)
    {
        while(ut[i]<m)i++;
        while(ut[j]>m)j--;
        if(i<=j)
        {
            tt=ut[i];ut[i]=ut[j];ut[j]=tt;
            t=uk[i];uk[i]=uk[j];uk[j]=t;
            i++;j--;
        }
    }
    if(i<r)_qst3(i,r);
    if(l<j)_qst3(l,j);
}
int main()
{
    //freopen("datax.in","r",stdin);
    //freopen("my.out","w",stdout);
    srand(12345);
    int i,j,k,t;
    long long tt;
    _getnum(N);
    for(i=1;i<=N;i++)
    {
        _getnum(t);_getnum(hm[i]);_getnum(hd[i]);
        T._insert(i,i,(double)(-t)/(double)(hd[i]));
        uk[i]=i;ut[i]=(double)(hm[i])/(double)(hd[i]);
    }
    _getnum(M);
    for(i=1;i<=M;i++)
    {
        _getnum(qt[i]);qk[i]=i;
        _getnum(ql[i]);_getnum(qr[i]);
    }
    _qst1(1,M);
    for(i=1;i<=M;i++)
    {
        if(ql[i]>1)T._split(ql[i]-1);
        if(qr[i]<N)T._split(qr[i]);
        T._search(ql[i],qr[i],(double)(qt[i]),qk[i]);
        T._insert(ql[i],qr[i],(double)(qt[i]));
    }
    _qst2(1,Q);
    _qst3(1,N);
    for(i=1;i<=N;i++)
        for(j=i,t=hd[i];j<=N;j+=(j&(-j)))
            cd[j]+=t;
    for(i=k=1;i<=Q;i++)
    {
        for(;k<=N&&ut[k]<=wt[i];k++)
        {
            for(j=uk[k],t=hd[uk[k]];j<=N;j+=(j&(-j)))cd[j]-=t;
            for(j=uk[k],t=hm[uk[k]];j<=N;j+=(j&(-j)))cm[j]+=t;
        }
        tt=0;
        for(j=wr[i];j>=1;j-=(j&(-j)))tt+=cm[j];
        for(j=wl[i]-1;j>=1;j-=(j&(-j)))tt-=cm[j];
        qans[wk[i]]+=tt;tt=0;
        for(j=wr[i];j>=1;j-=(j&(-j)))tt+=cd[j];
        for(j=wl[i]-1;j>=1;j-=(j&(-j)))tt-=cd[j];
        qans[wk[i]]+=(long long)(wt[i]*tt+0.5);
    }
    for(i=1;i<=M;i++)_putnum(qans[i]),putchar('\n');
    return 0;
}