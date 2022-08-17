#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>
#include <vector>
#include <map>
#include <set>
using namespace std;
const int BS=1<<20;
FILE *fin,*fout;
char buf[BS],*P1,*P2;
void judge_exit(int sco, const char* rep) {
    printf("%d\n", sco);
    // printf("%s\n", rep);
    exit(0);
}
inline char gc(){
    if(P1==P2)P2=(P1=buf)+fread(buf,1,BS,stdin);
    return P1==P2?EOF:*(P1++);
}
inline int in(){
    int x=0,f=1;char ch=gc();
    while(ch<'0'||ch>'9'){if(ch=='-')f=-1;ch=gc();}
    while(ch>='0'&&ch<='9')x=x*10+ch-48,ch=gc();
    return x*f;
}
typedef long long ll;
const int N=2e5+5,mod=998999999,sd1=97,sd2=19260817;
inline int add(int a,int b){return a+b>=mod?a+b-mod:a+b;}
inline int mul(int a,int b){return (long long)a*b%mod;}
int k,n,m;
int fa[N];
map<int,int> mp[N];
int eid[N],lx[N],ly[N];
vector<int> e[N];
int dfn[N],dfn1[N],dfp[N],D;
void dfs(int x){
    dfn[x]=++D,dfp[D]=x;
    for(int y:e[x]){
        dfs(y);
    }
    dfn1[x]=D;
}
int pre[N];
vector<int> v3[N<<2];
vector<int> v[N];
int opt[N];
void insert(int p,int l,int r,int ql,int qr,int v){
    if(ql<=l&&r<=qr){
        v3[p].push_back(v);
        return;
    }
    int mid=l+r>>1;
    if(ql<=mid)insert(p<<1,l,mid,ql,qr,v);
    if(mid<qr)insert(p<<1|1,mid+1,r,ql,qr,v);
}
namespace dsu{
    int fa[N],v1[N],v2[N],s1[N],s2[N],sz[N],mn[N];
    int h1,h2;
    int st[N],stmn[N],tp;
    void init(){
        h1=0,h2=0;
        for(int i=1,pw1=1,pw2=1;i<=n;i++,pw1=mul(pw1,sd1),pw2=mul(pw2,sd2)){
            fa[i]=i,sz[i]=1,mn[i]=i;
            v1[i]=pw1;
            h1=add(h1,mul(pw1,i));
            v2[i]=pw2;
            h2=add(h2,mul(pw2,i));
        }
    }
    int gf(int x){return x==fa[x]?x:gf(fa[x]);}
    inline void calc(int x,int v){
        if(v==0)return;
        if(v<0)v+=mod;
        h1=add(h1,mul(v1[x],v));
        h2=add(h2,mul(v1[x],v));
    }
    void merge(int x,int y){
        x=gf(x),y=gf(y);
        if(x==y)return;
        if(sz[x]<sz[y])swap(x,y);
        calc(x,min(mn[x],mn[y])-mn[x]);
        calc(y,min(mn[x],mn[y])-mn[y]);
        v1[x]=add(v1[x],v1[y]);
        v2[x]=add(v2[x],v2[y]);
        fa[y]=x;st[++tp]=y,stmn[tp]=mn[x],sz[x]+=sz[y];
        mn[x]=min(mn[x],mn[y]);
    }
    void back(){
        int y=st[tp],x=fa[y];
        mn[x]=stmn[tp],fa[y]=y,sz[x]-=sz[y];
        v1[x]=add(v1[x],mod-v1[y]);
        v2[x]=add(v2[x],mod-v2[y]);
        calc(x,mn[x]-min(mn[x],mn[y]));
        calc(y,mn[y]-min(mn[x],mn[y]));
        tp--;
    }
}
ll hsh[N];
void solve(int p,int l,int r){
    int tmp=dsu::tp;
    for(int i:v3[p])
        dsu::merge(lx[i],ly[i]);
    if(l==r){
        hsh[dfp[l]]=dsu::h1|(long long)dsu::h2<<31;
        while(dsu::tp>tmp)dsu::back();
        return;
    }
    int mid=l+r>>1;
    solve(p<<1,l,mid),solve(p<<1|1,mid+1,r);
    while(dsu::tp>tmp)dsu::back();
}
void solve(){
    fscanf(fin,"%d%d%d",&k,&n,&m);D=0;
    for(int i=1;i<=n;i++)mp[i].clear();
    for(int i=1;i<=k;i++)e[i].clear();
    for(int i=1;i<=m;i++){
        fscanf(fin,"%d%d",&lx[i],&ly[i]);
        if(lx[i]>ly[i])swap(lx[i],ly[i]);
        v[i].push_back(1);
        v[i].push_back(k+1);
        mp[lx[i]][ly[i]]=i;
    }
    for(int i=2;i<=k;i++){
        int pre;
        fscanf(fin,"%d",&pre);
        e[pre].push_back(i);
        static char op[10];
        fscanf(fin,"%s",&op+1);
        int x,y;
        fscanf(fin,"%d%d",&x,&y);
        if(x>y)swap(x,y);
        if(!mp[x].count(y))mp[x][y]=++m,lx[m]=x,ly[m]=y;
        eid[i]=mp[x][y];
    }
    dfs(1);
    for(int i=2;i<=k;i++){
        v[eid[i]].push_back(dfn[i]);
        v[eid[i]].push_back(dfn1[i]+1);
    }
    for(int i=1;i<=k<<2;i++)v3[i].clear();
    for(int i=1;i<=m;i++){
        int pre=0;
        sort(v[i].begin(),v[i].end());
        for(int j=0,p;j<(int)v[i].size();j=p+1){
            for(p=j;p+1<(int)v[i].size()&&v[i][p+1]==v[i][j];p++);
            if((p-j+1)%2==0)continue;
            if(pre){
                insert(1,1,k,pre,v[i][j]-1,i);
                pre=0;
            }else pre=v[i][j];
        }
    }
    dsu::init();
    solve(1,1,k);
    static int id[N];
    for(int i=1;i<=k;i++)id[i]=i;
    sort(id+1,id+k+1,[](int a,int b){return hsh[a]<hsh[b];});
    int o=0;
    for(int i=1,j;i<=k;i=j){
        for(j=i;j<=k&&hsh[id[j]]==hsh[id[i]];j++);
        o++;
    }
    set<set<int>>s;
    set<int>t;
    int group;
    if(fscanf(fout,"%d",&group)==-1) {
        judge_exit(0,"read group failed");
    }
    if(group<0||group>k) {
        judge_exit(0,"group out of range");
    }
    while(group--) {
        int cnt;
        if(fscanf(fout,"%d",&cnt)==-1) {
            judge_exit(0,"read cnt failed");
        }
        if(cnt<0||cnt>k) {
            judge_exit(0,"cnt out of range");
        }
        set<int>ss;
        while(cnt--) {
            int x;
            if(fscanf(fout,"%d",&x)==-1) {
                judge_exit(0,"read x failed");
            }
            if(x<0||x>k) {
                judge_exit(0,"x out of range");
            }
            if(t.find(x)!=t.end()) {
                judge_exit(0,"repeated graph");
            }
            t.insert(x);
            ss.insert(x);
        }
        s.insert(ss);
    }
    set<set<int>>ans;
    for(int i=1,j;i<=k;i=j){
        set<int>v;
        for(j=i;j<=k&&hsh[id[j]]==hsh[id[i]];j++)v.insert(id[j]);
        ans.insert(v);
    }
    if(ans!=s) {
        judge_exit(0,"Wrong Answer");
    }
    for(int i=1;i<=m;i++)v[i].clear();
}
int main(){
    fin=fopen("input.txt","r"),fout=fopen("output.txt","r");
    int t;
    fscanf(fin,"%d",&t);
    while(t--)solve();
    judge_exit(1,"Accepted");
    return 0;
}