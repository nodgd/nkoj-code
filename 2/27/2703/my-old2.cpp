//nodgd早年代码 + 适合当前NKOJ的读入优化
#include <cstdio>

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


#include <cstdlib>
using namespace std;
const int maxn=100005;
const int maxm=200005;
const int maxt=10000005;
const double sheep=0.8;
int Tt,N,M=1,rOot=1,ln,A[maxn],C[maxn],R[maxn],fath[maxn];
int f[maxn][20],deep[maxn];
long long g[maxn][20];
int pre[maxn],size[maxn],pathid[maxn];
int Q[maxn],F[maxn],troot,lImit[maxn];
int Zi[maxn],Zf[maxn],Zp[maxn],maxsize[maxn],go[maxn];
long long Zd[maxn];
int x[maxm],y[maxm],z[maxm],next[maxm],last[maxn];
long long lastans=0;
struct AVL_node{long long num;int ls,rs,fath,hei,count,T;}p[maxt],nul;
int Zrib[maxt],tot_rib,Z[100],top,Que[maxn];
struct AVL
{
    int root;
    int _max(int num1,int num2)
    {
        if(num1>num2)return num1;
        else return num2;
    }
    void _left_rotate(int j)
    {
        int i=p[j].rs,k=p[j].fath;
        if(j==root)root=i;
        else if(j==p[k].ls)p[k].ls=i;
        else p[k].rs=i;
        p[i].fath=k;
        p[j].fath=i;
        p[p[i].ls].fath=j;
        p[j].rs=p[i].ls;
        p[i].ls=j;
        p[i].count=p[j].count;
        p[j].count=p[p[j].ls].count+p[p[j].rs].count+p[j].T;
        p[j].hei=_max(p[p[j].ls].hei,p[p[j].rs].hei)+1;
        p[i].hei=_max(p[p[i].ls].hei,p[p[i].rs].hei)+1;
    }
    void _right_rotate(int j)
    {
        int i=p[j].ls,k=p[j].fath;
        if(j==root)root=i;
        else if(j==p[k].ls)p[k].ls=i;
        else p[k].rs=i;
        p[i].fath=k;
        p[j].fath=i;
        p[p[i].rs].fath=j;
        p[j].ls=p[i].rs;
        p[i].rs=j;
        p[i].count=p[j].count;
        p[j].count=p[p[j].ls].count+p[p[j].rs].count+p[j].T;
        p[j].hei=_max(p[p[j].ls].hei,p[p[j].rs].hei)+1;
        p[i].hei=_max(p[p[i].ls].hei,p[p[i].rs].hei)+1;
    }
    void _rebalance()
    {
        int i,j,k;
        while(top>0)
        {
            i=Z[--top];
            j=p[i].ls;
            k=p[i].rs;
            if(p[j].hei==p[k].hei+2)
            {
                if(p[j].hei==p[p[j].rs].hei+1)_left_rotate(j);
                else _right_rotate(i);
            }
            else if(p[j].hei==p[k].hei-2)
            {
                if(p[k].hei==p[p[k].ls].hei+1)_right_rotate(k);
                else _left_rotate(i);
            }
            else p[i].hei=_max(p[j].hei,p[k].hei)+1;
        }
    }
    int _find_big(long long key)
    {
        int i=root,t=0;
        while(i!=0)
        {
            if(key>p[i].num)i=p[i].rs;
            else if(key==p[i].num)
            {
                t+=p[p[i].rs].count+p[i].T;
                break;
            }
            else 
            {
                t+=p[p[i].rs].count+p[i].T;
                i=p[i].ls;
            }
        }
        return t;
    }
    int _find_small(long long key)
    {
        int i=root,t=0;
        while(i!=0)
        {
            if(key<p[i].num)i=p[i].ls;
            else if(key==p[i].num)
            {
                t+=p[p[i].ls].count+p[i].T;
                break;
            }
            else 
            {
                t+=p[p[i].ls].count+p[i].T;
                i=p[i].rs;
            }
        }
        return t;
    }
    void _insert(long long key)
    {
        int i=root,j;
        if(i==0)
        {
            i=root=Zrib[--tot_rib];
            p[i].num=key;
            p[i].count=p[i].T=p[i].hei=1;
            return;
        }
        top=0;
        while(i!=0)
        {
            Z[top++]=i;
            p[i].count++;
            if(key<p[i].num)
            {
                if(p[i].ls!=0)i=p[i].ls;
                else 
                {
                    j=Zrib[--tot_rib];
                    p[j].num=key;
                    p[j].fath=i;
                    p[i].ls=j;
                    p[j].count=p[j].T=p[j].hei=1;
                    _rebalance();
                    return;
                }
            }
            else if(key>p[i].num)
            {
                if(p[i].rs!=0)i=p[i].rs;
                else 
                {
                    j=Zrib[--tot_rib];
                    p[j].num=key;
                    p[j].fath=i;
                    p[i].rs=j;
                    p[j].count=p[j].T=p[j].hei=1;
                    _rebalance();
                    return;
                }
            }
            else 
            {
                p[i].T++;
                return;
            }
        }
    }
    void _clear()
    {
        if(root==0)return;
        int head=1,bottom=0,t,j;
        Que[0]=root;
        while(head>bottom)
        {
            t=Que[bottom++];
            if(p[t].ls!=0)Que[head++]=p[t].ls;
            if(p[t].rs!=0)Que[head++]=p[t].rs;
            p[t]=nul;
            Zrib[tot_rib++]=t;
        }
        root=0;
    }
}Ta[maxn],Tb[maxm],TL,TR;
void _getnum(int &xx)
{
    xx = read_int();
    // char tt=getchar();
    // while(tt<'0'||tt>'9')tt=getchar();
    // for(xx=0;tt>='0'&&tt<='9';tt=getchar())xx=xx*10+(tt-'0');
}
char o[35];
void _putnum(long long xx)
{
    printf("%lld", xx);
    // if(xx<0){putchar('-');xx=0-xx;}
    // if(xx==0){putchar('0');return;}
    // int i;
    // for(i=0;xx!=0;i++,xx/=10)o[i]=xx%10+'0';
    // for(i--;i>=0;i--)putchar(o[i]);
}
void _addpath(int a,int b,long long c)
{
    x[M]=a;y[M]=b;z[M]=c;
    next[M]=last[a];last[a]=M++;
    x[M]=b;y[M]=a;z[M]=c;
    next[M]=last[b];last[b]=M++;
}
/**********************************************************************************1,2,3,4*/
void _bfs(int S)
{
    int j,t,head=1,bottom=0;
    long long td;
    Q[0]=S;Zd[0]=0;
    F[S]=S;
    while(head>bottom)
    {
        t=Q[bottom];
        td=Zd[bottom++];
        for(j=last[t];j>0;j=next[j])
            if(F[y[j]]!=S)
            {
                if(td+z[j]<=R[S]+R[y[j]])lastans++;
                F[y[j]]=S;
                Q[head]=y[j];
                Zd[head++]=td+z[j];
            }
    }
}
void _prog1234()
{
    int i,j,k,A,C;
    _getnum(N);
    for(i=1;i<=N;i++)
    {
        _getnum(A);_getnum(C);_getnum(R[i]);
        A=(((int)(lastans%1000000000))^A);
        fath[i]=A;
        if(i!=1)_addpath(i,fath[i],C);
        _bfs(i);
        _putnum(lastans);putchar('\n');
    }
}
/*******************************************************************************5,6,7,8*/
long long dis[maxn];
void _prog5678()
{
    int i,k,t,A,C;
    bool asd=false;
    for(i=0;i<=10000000;i++)Zrib[i]=i;
    tot_rib=10000001;
    scanf("%d",&N);
    for(i=1;i<=N;i++)
    {
        _getnum(A);_getnum(C);_getnum(R[i]);
        A=(((int)(lastans%1000000000))^A);
        fath[i]=A;
        if(i==1)dis[i]=0;
        else if(fath[i]==1)
        {
            if(asd==false)
            {
                asd=true;
                dis[i]=0-C;
                t=TL._find_small(dis[i]+R[i]);
                lastans+=(long long)(t);
            }
            else 
            {
                dis[i]=C;
                t=TR._find_big(dis[i]-R[i]);
                lastans+=(long long)(t);
            }
        }
        else
        {
            if(dis[fath[i]]<0)
            {
                dis[i]=dis[fath[i]]-C;
                t=TL._find_small(dis[i]+R[i]);
                lastans+=(long long)(t);
            }
            else 
            {
                dis[i]=dis[fath[i]]+C;
                t=TR._find_big(dis[i]-R[i]);
                lastans+=(long long)(t);
            }
        }
        TL._insert(dis[i]-R[i]);
        TR._insert(dis[i]+R[i]);
        _putnum(lastans);putchar('\n');
    }
}
/*********************************************************************************9,10*/
void _bfs_910(int S)
{
    int j,t,td,head=1,bottom=0;
    Q[0]=S;Zd[0]=0;
    F[S]=S;
    while(head>bottom)
    {
        t=Q[bottom];
        td=Zd[bottom];
        bottom++;
        for(j=last[t];j>0;j=next[j])
            if(F[y[j]]!=S&&td+z[j]<=21)
            {
                if(td+z[j]<=R[S]+R[y[j]])lastans++;
                F[y[j]]=S;
                Q[head]=y[j];
                Zd[head]=td+z[j];
                head++;
            }
    }
}
void _prog910()
{
    int i,k,A,C;
    scanf("%d",&N);
    for(i=1;i<=N;i++)
    {
        _getnum(A);_getnum(C);_getnum(R[i]);
        A=(((int)(lastans%1000000000))^A);
        fath[i]=A;
        if(i!=1)_addpath(i,fath[i],C);
        _bfs_910(i);
        _putnum(lastans);putchar('\n');
    }
}
/*******************************************************************************other*/
long long _lcadis(int X,int Y)
{
    int t,j;
    long long asd=0;
    if(deep[X]<deep[Y])t=X,X=Y,Y=t;
    for(j=ln;j>=0;j--)
        if(deep[f[X][j]]>=deep[Y])
        {
            asd+=g[X][j];
            X=f[X][j];
        }
    for(j=ln;j>=0;j--)
        if(f[X][j]!=f[Y][j])
        {
            asd+=g[X][j]+g[Y][j];
            X=f[X][j];
            Y=f[Y][j];
        }
    if(X!=Y)asd+=g[X][0]+g[Y][0];
    return asd;
}
/*
void _dfs_root(int i,int fa,int n,int tIme)
{
    int j,maxsize=0;
    size[i]=1;
    for(j=last[i];j>0;j=next[j])
        if(y[j]!=fa&&F[y[j]]==tIme)
        {
            _dfs_root(y[j],i,n,tIme);
            size[i]+=size[y[j]];
            if(maxsize<size[y[j]])maxsize=size[y[j]];
        }
    if(maxsize<n-size[i])maxsize=n-size[i];
    if((maxsize<<1)<=n)troot=i;
}*/
void _dfs_root(int i,int fa,int n,int tIme)
{
    int j,top=1;
    bool asd;
    Zi[0]=i;Zf[0]=fa;Zp[0]=last[i];
    go[i]=0;asd=false;
    while(top>0)
    {
        i=Zi[--top];fa=Zf[top];j=Zp[top];
        if(asd==false)size[i]=1,maxsize[i]=0;
        for(;j>0;j=next[j])
            if(y[j]!=fa&&F[y[j]]==tIme)
            {
                if(go[i]==y[j])
                {
                    size[i]+=size[y[j]];
                    if(maxsize[i]<size[y[j]])maxsize[i]=size[y[j]];
                    go[i]=0;
                }
                else
                {
                    go[i]=y[j];asd=false;
                    Zi[top]=i;Zf[top]=fa;Zp[top++]=j;
                    Zi[top]=y[j];Zf[top]=i;Zp[top++]=last[y[j]];
                    break;
                }
            }
        if(j==0)
        {
            if(maxsize[i]<n-size[i])maxsize[i]=n-size[i];
            if((maxsize[i]<<1)<=n)troot=i;
            asd=true;
        }
    }
}
/*
void _dfs_dis1(int i,int fa,long long d,int rot,int tIme)
{
    int j;
    Ta[rot]._insert(d-R[i]);
    for(j=last[i];j>0;j=next[j])
        if(y[j]!=fa&&F[y[j]]==tIme)
            _dfs_dis1(y[j],i,d+z[j],rot,tIme);
}
*/
void _dfs_dis1(int i,int fa,long long d,int rot,int tIme)
{
    int j,top=1;
    bool asd;
    Zi[0]=i;Zf[0]=fa;Zp[0]=last[i];Zd[0]=d;
    asd=false;
    while(top>0)
    {
        i=Zi[--top];fa=Zf[top];j=Zp[top];d=Zd[top];
        if(asd==false)Ta[rot]._insert(d-R[i]);
        for(;j>0;j=next[j])
            if(y[j]!=fa&&F[y[j]]==tIme)
            {
                Zi[top]=i;Zf[top]=fa;Zd[top]=d;Zp[top++]=next[j];
                Zi[top]=y[j];Zf[top]=i;Zd[top]=d+z[j];Zp[top++]=last[y[j]];
                asd=false;
                break;
            }
        if(j==0)asd=true;
    }
}
/*
void _dfs_dis2(int i,int fa,long long d,int rot,int tIme)
{
    int j;
    Tb[rot]._insert(d-R[i]);
    for(j=last[i];j>0;j=next[j])
        if(y[j]!=fa&&F[y[j]]==tIme)
            _dfs_dis2(y[j],i,d+z[j],rot,tIme);
}
*/
void _dfs_dis2(int i,int fa,long long d,int rot,int tIme)
{
    int j,top=1;
    bool asd;
    Zi[0]=i;Zf[0]=fa;Zp[0]=last[i];Zd[0]=d;
    asd=false;
    while(top>0)
    {
        i=Zi[--top];fa=Zf[top];j=Zp[top];d=Zd[top];
        if(asd==false)Tb[rot]._insert(d-R[i]);
        for(;j>0;j=next[j])
            if(y[j]!=fa&&F[y[j]]==tIme)
            {
                Zi[top]=i;Zf[top]=fa;Zd[top]=d;Zp[top++]=next[j];
                Zi[top]=y[j];Zf[top]=i;Zd[top]=d+z[j];Zp[top++]=last[y[j]];
                asd=false;
                break;
            }
        if(j==0)asd=true;
    }
}
int _build(int i,int n,int tIme)
{
    int j,t,head=1,bottom=0;
    _dfs_root(i,0,n,tIme);
    i=troot;
    F[i]=0;
    _dfs_dis1(i,0,0,i,tIme);
    for(j=last[i];j>0;j=next[j])
    {
        if(F[y[j]]!=tIme)continue;
        t=size[y[j]];
        if(size[y[j]]>size[i])t=n-size[i];
        _dfs_dis2(y[j],i,0,j,tIme);
        t=_build(y[j],t,tIme);
        pre[t]=i;
        pathid[t]=j;
    }
    size[i]=n;
    return i;
}
void _rebuild(int rot,int tIme)
{
    int head=1,bottom=0,t,j,pathid0=pathid[rot],pre0=pre[rot];
    for(j=pre[rot];j!=0;j=pre[j])lImit[j]=tIme;
    Q[0]=rot;F[rot]=tIme;
    while(head>bottom)
    {
        t=Q[bottom++];
        for(j=last[t];j>0;j=next[j])
            if(lImit[y[j]]!=tIme&&F[y[j]]!=tIme)
            {
                F[y[j]]=tIme;
                Q[head++]=y[j];
            }
    }
    for(j=0;j<head;j++)
    {
        t=Q[j];
        Ta[t]._clear();
        Tb[pathid[t]]._clear();
        pre[t]=size[t]=pathid[t]=0;
    }
    if(rot!=rOot)_dfs_dis2(y[pathid0],0,0,pathid0,tIme);
    t=_build(Q[0],head,tIme);
    if(rot==rOot)rOot=t;
    pre[t]=pre0;
    pathid[t]=pathid0;
}
void _prog_other()
{
    int i,j,k,A,C;
    long long t;
    for(i=0;i<=10000000;i++)Zrib[i]=i;
    tot_rib=10000001;
    _getnum(N);
    for(ln=0;(N>>ln)!=0;ln++);ln--;
    for(i=1;i<=N;i++)
    {
        _getnum(A);_getnum(C);_getnum(R[i]);
        A=(((int)(lastans%1000000000))^A);
        if(i!=1)
        {
            fath[i]=pre[i]=A;
            pathid[i]=M+1;
            _addpath(i,fath[i],C);
        }
        deep[i]=deep[fath[i]]+1;
        f[i][0]=fath[i];g[i][0]=C;
        for(j=1;j<=ln;j++)
        {
            f[i][j]=f[f[i][j-1]][j-1];
            g[i][j]=g[i][j-1]+g[f[i][j-1]][j-1];
        }
        Ta[i]._insert(0-R[i]);
        for(j=i,k=0;j!=rOot;j=pre[j])
        {
            size[j]++;
            if(pre[j]!=0&&size[j]>sheep*(size[pre[j]]+1))k=j;
            t=(long long)(R[i])-_lcadis(i,pre[j]);
            lastans+=Ta[pre[j]]._find_small(t);
            Ta[pre[j]]._insert(0-t);
            t=(long long)(R[i])-_lcadis(i,y[pathid[j]]);
            lastans-=Tb[pathid[j]]._find_small(t-2*_lcadis(y[pathid[j]],pre[j]));
            Tb[pathid[j]]._insert(0-t);
        }
        size[rOot]++;
        _putnum(lastans);putchar('\n');
        if(k!=0)_rebuild(pre[k],i);
    }
}
/********************************************************************************main*/
int main()
{
    _getnum(Tt);
    if(Tt<=4)_prog1234();
    else if(5<=Tt&&Tt<=8)_prog5678();
    else if(9<=Tt&&Tt<=10)_prog910();
    else _prog_other();
    return 0;
}