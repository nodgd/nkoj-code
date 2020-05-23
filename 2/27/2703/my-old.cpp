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
const int maxn=200005;
const int maxm=400005;
const int maxt=10000005;
const double sheep=0.8;
int Tt,N,M=1,rOot=1,ln,R[maxn],fath[maxn];   //记录原树的信息
int f[maxn][25],deep[maxn];   //倍增lca用来每次求两个节点之间的距离
long long g[maxn][25];
int pre[maxn],size[maxn],pathid[maxn];   //用来记录点分治的信息。pathid[i]是pre[i]到i所在的块的第一条边的编号
int Q[maxn],F[maxn],troot,lImit[maxn];    //用来暴力重建前的BFS
int x[maxm],y[maxm],z[maxm],next[maxm],last[maxn];   //存边
long long lastans=0;
struct AVL_node{long long num;int ls,rs,fath,hei,count,T;}p[maxt],nul;   //平衡树节点
int Zrib[maxt],tot_rib,Z[100],top,Que[maxn];    //平衡树的垃圾回收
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
    int _find_small(long long key)   //How many num that <=key in the tree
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
            if(p[t].ls!=0)Que[head++]=p[t].ls;    //清空平衡树
            if(p[t].rs!=0)Que[head++]=p[t].rs;
            p[t]=nul;
            Zrib[tot_rib++]=t;    //垃圾回收
        }
        root=0;
    }
}Ta[maxn],Tb[maxm];
void _getnum(int &xx)   //输入优化
{
    xx = read_int();
    // char tt=getchar();
    // while(tt<'0'||tt>'9')tt=getchar();
    // for(xx=0;tt>='0'&&tt<='9';tt=getchar())xx=xx*10+(tt-'0');
}
char o[35];
void _putnum(long long xx)    //输出优化
{
    printf("%lld", xx);
    // if(xx<0){putchar('-');xx=0-xx;}
    // if(xx==0){putchar('0');return;}
    // int i;
    // for(i=0;xx!=0;i++,xx/=10)o[i]=xx%10+'0';
    // for(i--;i>=0;i--)putchar(o[i]);
}
void _addpath(int a,int b,int c)    //添边
{
    x[M]=a;y[M]=b;z[M]=c;
    next[M]=last[a];last[a]=M++;
    x[M]=b;y[M]=a;z[M]=c;
    next[M]=last[b];last[b]=M++;
}
long long _lcadis(int X,int Y)    //LCA求两个节点之间的距离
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
void _dfs_root(int i,int fa,int n,int tIme)    //DFS找重心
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
}
void _dfs_dis1(int i,int fa,long long d,int rot,int tIme)    //DFS将这个分治块的所有节点的dis(i,rot)-R[i]全部放进rot的平衡树
{
    int j;
    Ta[rot]._insert(d-R[i]);
    for(j=last[i];j>0;j=next[j])
        if(y[j]!=fa&&F[y[j]]==tIme)
            _dfs_dis1(y[j],i,d+z[j],rot,tIme);
}
void _dfs_dis2(int i,int fa,long long d,int rot,int tIme)   //同理，放进rot相邻的边的平衡树
{
    int j;
    Tb[rot]._insert(d-R[i]);
    for(j=last[i];j>0;j=next[j])
        if(y[j]!=fa&&F[y[j]]==tIme)
            _dfs_dis2(y[j],i,d+z[j],rot,tIme);
}
int _build(int i,int n,int tIme)    //点分治，每次找重心然后分治下去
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
void _rebuild(int rot,int tIme)   //重建以rot为重心的分治块，tIme是时间标记，为了避免每次都去清空visit标记，我们用整数类型的访问标记来处理
{
    int head=1,bottom=0,t,j,pathid0=pathid[rot],pre0=pre[rot];
    for(j=pre[rot];j!=0;j=pre[j])lImit[j]=tIme;    //标记一下重建的范围
    Q[0]=rot;F[rot]=tIme;
    while(head>bottom)
    {
        t=Q[bottom++];
        for(j=last[t];j>0;j=next[j])
            if(lImit[y[j]]!=tIme&&F[y[j]]!=tIme)   //BFS一次将分治块的所有节点打上标记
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
    t=_build(rot,head,tIme);                                //暴力重建点分治
    if(rot==rOot)rOot=t;
    pre[t]=pre0;
    pathid[t]=pathid0;
}
int main()
{
    int i,j,k,A,C;
    long long t;
    scanf("%d",&Tt);
    for(i=0;i<=10000000;i++)Zrib[i]=i;
    tot_rib=10000001;
    _getnum(N);
    for(ln=0;(N>>ln)!=0;ln++);ln--;
    for(i=1;i<=N;i++)
    {
        _getnum(A);_getnum(C);_getnum(R[i]);
        // A=(((int)(lastans%1000000000))^A);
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
            if(pre[j]!=0&&size[j]>sheep*(size[pre[j]]+1))k=j;    //如果有需要重建的节点，k就会记下其中地位最高的一个。
            t=(long long)(R[i])-_lcadis(i,pre[j]);
            lastans+=Ta[pre[j]]._find_small(t);                       //统计答案
            Ta[pre[j]]._insert(0-t);
            t=(long long)(R[i])-_lcadis(i,y[pathid[j]]);
            lastans-=Tb[pathid[j]]._find_small(t-2*_lcadis(y[pathid[j]],pre[j]));
            Tb[pathid[j]]._insert(0-t);
        }
        size[rOot]++;
        _putnum(lastans);putchar('\n');
        if(k!=0)_rebuild(pre[k],i);   //判断是否需要重建。
    }
    return 0;
}