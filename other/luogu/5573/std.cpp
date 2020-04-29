#include<algorithm>
#include<cstring>
#include<cstdio>
#include<vector>
#include<ctime>
#define MaxN 40500
#define MaxT 80500
using namespace std;
namespace IO
{
    const unsigned int Buffsize=1<<15;
    static char Ch[Buffsize],*S=Ch,*T=Ch;
    inline char getc()
    {
        return((S==T)&&(T=(S=Ch)+fread(Ch,1,Buffsize,stdin),S==T)?0:*S++);
    }
    inline int read()
    {
      int X=0;char ch=0,minus=0;
      while(ch<48||ch>57)ch=getc(),minus|=ch=='-';
      while(ch>=48&&ch<=57)X=X*10+(ch^48),ch=getc();
      return minus ? -X:X;
    }

}using namespace IO;

int n,q;
struct Line
{int f,t,c;};
bool cmpLine(Line A,Line B)
{return A.c<B.c;}
struct BCJ
{
  int f[MaxT];
  void Init()
  {for (int i=1;i<=n+n;i++)f[i]=i;}
  int findf(int x)
  {return f[x]==x ? x :f[x]=findf(f[x]);}
  bool check(int x,int y)
  {
    x=findf(x);y=findf(y);
    return x==y;
  }
  inline void marge(int x,int y)
  {f[x]=y;}
};
struct KlTree
{
  Line l[MaxN];BCJ S;
  int in[MaxT],out[MaxT],id[MaxT],tim,tot;
  int f[MaxT][17],cc[MaxT];
  vector<int> g[MaxT];
  void dfs(int num)
  {
    in[num]=tim;
    if (num<=n)id[num]=tim++;
    for (int i=0,v;i<g[num].size();i++)
     if (!in[v=g[num][i]])
      dfs(v);
    out[num]=tim-1;
  }
  void build()
  {
    S.Init();tot=n;tim=1;
    sort(l+1,l+n,cmpLine);
    for (int i=1,u,v;i<n;i++)
     if (!S.check(u=l[i].f,v=l[i].t)){
       cc[++tot]=l[i].c;
       S.marge(u=S.findf(u),tot);
       S.marge(v=S.findf(v),tot);
       f[u][0]=f[v][0]=tot;
       g[u].push_back(tot);
       g[v].push_back(tot);
       g[tot].push_back(u);
       g[tot].push_back(v);
     }
    dfs(tot);
    for (int j=1;j<16;j++)
     for (int i=1;i<=n+n;i++)
      f[i][j]=f[f[i][j-1]][j-1];
    cc[0]=1<<30;
  }
  inline Line up(int x,int lim)
  {
    int k=16;
    while(k--)
      while(cc[f[x][k]]<=lim)
        x=f[x][k];
    return (Line){in[x],out[x]};
  }
}ka,kb,kc;
struct Trie_Node
{int l,r,c;};
int aaa;
struct Trie_Graph
{
  Trie_Node t[MaxN*29];
  Line *l;
  int tn,tot;
  void clear(Line *arr)
  {
    memset(t,0,sizeof(Trie_Node)*(tn+5));
    tn=1;l=arr;tot=0;
  }
  void add(int num,int x,int pos)
  {
    for (int i=1<<27;i;i>>=1){
      aaa++;
      t[num].c++;
      if (x&i){
        if (!t[num].r)t[num].r=++tn;
          num=t[num].r;
        }else {
          if (!t[num].l)t[num].l=++tn;
          num=t[num].l;
        }
    }
    if (t[num].c)
      l[++tot]=(Line){t[num].c,pos,0};
    else t[num].c=pos;
  }
  void query(int num,int x,int d,int from)
  {
    if (d==-1){
      tl=(Line){from,t[num].c,0};
      return ;
    }int ansx=0;
    for (int i=1<<d;i;i>>=1){
      if (x&i)if (t[num].r){num=t[num].r;ansx|=i;}
        else num=t[num].l;
      else if (!t[num].l){num=t[num].r;ansx|=i;}
        else num=t[num].l;
      }
    x^=ansx;
    if (x<minn){
      minn=x;
      tl=(Line){from,t[num].c,x};
    }
  }
  int minn;
  Line tl;
  void tmarge(int num,int qnum,int d,int val,int sd)
  {
    if (d==-1)query(qnum,val,sd,t[num].c);
    if (t[num].l)tmarge(t[num].l,qnum,d-1,val,sd);
    if (t[num].r)tmarge(t[num].r,qnum,d-1,val|(1<<d),sd);
  }
  void dfs(int num,int d)
  {
    if (d==-1)return ;
    if (t[num].l)dfs(t[num].l,d-1);
    if (t[num].r)dfs(t[num].r,d-1);
    if (!t[num].l||!t[num].r)return ;
    minn=1<<30;
    if (t[t[num].l].c<t[t[num].r].c)
      tmarge(t[num].l,t[num].r,d-1,0,d-1);
    else tmarge(t[num].r,t[num].l,d-1,0,d-1);
    tl.c+=1<<d;
    l[++tot]=tl;
  }
}t;
int sav[MaxT];
void buildTree()
{
  t.clear(ka.l);
  for (int i=1;i<=n;i++)t.add(1,read(),i);
  t.dfs(1,27);
  t.clear(kb.l);
  for (int i=1;i<=n;i++)t.add(1,read(),i);
  t.dfs(1,27);
  t.clear(kc.l);
  for (int i=1;i<=n;i++)t.add(1,read(),i);
  t.dfs(1,27);
  ka.build();kb.build();kc.build();
  for (int i=1;i<=n;i++)sav[ka.id[i]]=i;
  for (int i=1;i<=n;i++)ka.id[i]=kc.id[sav[i]];
  for (int i=1;i<=n;i++)sav[kb.id[i]]=i;
  for (int i=1;i<=n;i++)kb.id[i]=kc.id[sav[i]];
}
int ans[MaxT];
struct Data
{int p1,p2,l,r,pos;}
b[MaxT<<2];
int tn,BS;
bool cmpData(Data A,Data B)
{return A.p1/BS==B.p1/BS ? A.p2<B.p2 : A.p1<B.p1;}
int o[MaxN],bo[MaxN],nBS;
inline void add(int pos)
{
  o[pos]++;
  bo[(pos-1)/nBS]+=o[pos]==2;
}
inline void del(int pos)
{
  bo[(pos-1)/nBS]-=o[pos]==2;
  o[pos]--;
}
void moQueue()
{
  while(BS*BS<=q)BS++;
  while(nBS*nBS<=n)nBS++;
  BS=n/BS+10;nBS+=10;
  sort(b+1,b+tn+1,cmpData);
  int p1=0,p2=0,ll,rr,sum;
  for (int i=1;i<=tn;i++){
    while(b[i].p1<p1)del(ka.id[p1--]);
    while(p1<b[i].p1)add(ka.id[++p1]);
    while(b[i].p2<p2)del(kb.id[p2--]);
    while(p2<b[i].p2)add(kb.id[++p2]);
    sum=0;
    if (b[i].r-b[i].l<=2*nBS){
      for (int j=b[i].l;j<=b[i].r;j++)if (o[j]==2)sum++;
    }else {
      ll=(b[i].l-1)/nBS+1;rr=(b[i].r-1)/nBS;
      for (int j=b[i].l;j<=ll*nBS;j++)if (o[j]==2)sum++;
      for (int j=rr*nBS+1;j<=b[i].r;j++)if (o[j]==2)sum++;
      for (int j=ll;j<rr;j++)sum+=bo[j];
    }if (b[i].pos<0)ans[-b[i].pos]-=sum;
    else ans[b[i].pos]+=sum;
  }
}
int main()
{
  n=read();q=read();
  buildTree();
  Line la,lb,lc;
  for (int i=1,A,B,C,u;i<=q;i++){
    A=read();u=read(); la=ka.up(u,A);
    B=read();u=read(); lb=kb.up(u,B);
    C=read();u=read(); lc=kc.up(u,C);
    la.f--;lb.f--;
    b[++tn]=(Data){la.f,lb.f,lc.f,lc.t,i};
    b[++tn]=(Data){la.t,lb.f,lc.f,lc.t,-i};
    b[++tn]=(Data){la.f,lb.t,lc.f,lc.t,-i};
    b[++tn]=(Data){la.t,lb.t,lc.f,lc.t,i};
  }moQueue();
  for (int i=1;i<=q;i++)
    printf("%d\n",ans[i]);
  return 0;
}