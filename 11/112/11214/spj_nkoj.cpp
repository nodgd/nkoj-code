#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void quitf(int sco, const char* rep) {
    printf("%d\n", sco);
    // printf("%s\n", rep);
    exit(0);
}

const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, fin), rp = rb, *rp ++) : *rp ++;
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

const int MAX_N = 200000 + 5;
const int MAX_E = 500000 + 5;

int N, M;
int ey[MAX_E], enext[MAX_E], elast[MAX_N];
int K, T, grp[MAX_N], fath[MAX_N];
vector<int> ver[MAX_N];
int get_fath(int i) {
    return fath[i] == i ? i : fath[i] = get_fath(fath[i]);
}

namespace code_std_cpp {
    using namespace std;
    const int maxn=5e5+5,INF=1e9;
    int dfn[maxn],st[maxn],tp=0,T=0,cnt=0,low[maxn],n,m;
    vector<int> e[maxn],e2[maxn];
    void tarjan(int u){
        dfn[u]=low[u]=++T;
        st[++tp]=u;
        for(auto v:e[u]){
            if(!dfn[v]){
                tarjan(v);
                low[u]=min(low[u],low[v]);
                if(dfn[u]==low[v]){
                    ++cnt;
                    for(int x=0;x!=v;--tp){
                        x=st[tp];
                        e2[x].push_back(cnt);
                        e2[cnt].push_back(x);
                    }
                    e2[u].push_back(cnt);
                    e2[cnt].push_back(u);
                }
            }else low[u]=min(low[u],dfn[v]);
        }
    }
    int sze[maxn],f[maxn],g[maxn],msze[maxn],msze2[maxn],d[maxn];
    void dfs1(int u,int fa){
        sze[u]=(u<=n);
        for(auto v:e2[u])if(v!=fa)dfs1(v,u),sze[u]+=sze[v];
        for(auto v:e2[u]){
            if(v==fa)continue;
            if(sze[v]>msze[u])msze2[u]=msze[u],msze[u]=sze[v];
            else if(sze[v]>msze2[u])msze2[u]=sze[v];
        }
    }
    struct qsy{
        int a,b,c;
    };
    bool operator <(qsy x,qsy y){
        return make_pair(x.a,-x.b)<make_pair(y.a,-y.b);
    }
    void calcf(int u,int fa){
        bool cld=0;
        qsy ans={0,INF,-1};
        for(auto v:e2[u]){
            if(v==fa)continue;
            calcf(v,u);
            cld=1;
            if(u<=n)ans=max(ans,(qsy){sze[v],max(f[v],sze[u]-sze[v]),d[v]});
            else ans=max(ans,(qsy){sze[v],max(f[v],sze[v]==msze[u]?msze2[u]:msze[u]),d[v]});
        }
        if(cld==0)f[u]=sze[u],d[u]=u;
        else f[u]=ans.b,d[u]=ans.c;
    }
    int mn=INF,minx,miny;
    void upd(int ans,int x,int y){
        if(x>n||y>n)return ;
        if(ans<mn)mn=ans,minx=x,miny=y;
    }
    int bcnt[maxn];
    void dp(int u,int fa){
        qsy m1={0,INF,-1},m2={0,INF,-1};
        for(auto v:e2[u]){
            if(v==fa)continue;
            dp(v,u);
            qsy cur={sze[v],f[v],d[v]};
            if(m1<cur)m2=m1,m1=cur;
            else if(m2<cur)m2=cur;
        }
        int ans=0;
        if(m2.b==INF){
            if(m1.b==INF){return ;}
            else ans=m1.b;
        }else ans=max(m1.b,m2.b);
        bcnt[m1.a]++,bcnt[m2.a]++;
        int res=0;
        for(auto v:e2[u]){
            if(v==fa)continue;
            if(bcnt[sze[v]]>0)bcnt[sze[v]]--;
            else{
                if(u<=n)res+=sze[v];
                else res=max(res,sze[v]);
            }
        }
        if(u<=n)res+=n-sze[u]+1;
        else res=max(res,n-sze[u]);
        ans=max(ans,res);
        g[u]=ans;int X=m1.c,Y=m2.c;
        if(Y==-1)Y=u;
        upd(g[u],X,Y);
    }
    int main(){
        // scanf("%d%d", &n, &m);
        n = ::N, m = ::M;
        for(int i=1;i<=m;i++){
            int u,v;
            // scanf("%d%d", &u, &v);
            u = ::ey[i << 1 | 1], v = ::ey[i << 1];
            e[u].push_back(v);
            e[v].push_back(u);
        }
        cnt=n;
        for(int i=1;i<=n;i++)if(!dfn[i])tarjan(i);
        dfs1(1,0);
        calcf(1,0);
        dp(1,0);
        return mn;
    }
}

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    // 读图，算答案
    N = read_int(), M = read_int();
    for (int i = 1, j = 2; i <= M; i ++) {
        int x = read_int(), y = read_int();
        ey[j] = y, enext[j] = elast[x], elast[x] = j ++;
        ey[j] = x, enext[j] = elast[y], elast[y] = j ++;
    }
    int Ans = code_std_cpp::main();
    if (fscanf(fout, "%d", &K) != 1) {
        quitf(0, "invalid output: K");
    }
    if (K != Ans) {
        quitf(0, "wrong answer: K");
    }

    // 读方案，验证集合划分
    if (fscanf(fout, "%d", &T) != 1 || T < 1 || T > N) {
        quitf(0, "invalid output: T");
    }
    for (int i = 1, s; i <= T; i ++) {
        if (fscanf(fout, "%d", &s) != 1 || s < 1 || s > K) {
            quitf(0, "invalid output: s[i]");
        }
        for (int x; s --; ) {
            if (fscanf(fout, "%d", &x) != 1 || x < 1 || x > N || grp[x]) {
                quitf(0, "invalid output: ver[i][j]");
            }
            grp[x] = i;
            ver[i].push_back(x);
        }
    }
    for (int i = 1; i <= N; i ++) {
        if (!grp[i]) {
            quitf(0, "invalid output: sum(s[i])!=N");
        }
    }
    if (fscanf(fout, "%s", buf) != -1) {
        quitf(0, "extra output");
    }

    // 验证前缀连通性
    int vc = 0, ec = 0;
    for (int i = 1; i <= N; i ++) {
        fath[i] = i;
    }
    for (int i = 1; i <= T; i ++) {
        vc += ver[i].size();
        for (int u: ver[i]) {
            for (int j = elast[u]; j; j = enext[j]) {
                int v = ey[j];
                if (grp[v] > i) continue;
                int fu = get_fath(u), fv = get_fath(v);
                if (fu != fv) {
                    ec ++, fath[fv] = fu;
                }
            }
        }
        if (ec != vc - 1) {
            quitf(0, "wrong answer, prefix not connect");
        }
    }

    // 验证后缀连通性
    vc = ec = 0;
    for (int i = 1; i <= N; i ++) {
        fath[i] = i;
    }
    for (int i = 1; i <= N; i ++) {
        fath[i] = i;
    }
    for (int i = T; i >= 1; i --) {
        vc += ver[i].size();
        for (int u: ver[i]) {
            for (int j = elast[u]; j; j = enext[j]) {
                int v = ey[j];
                if (grp[v] < i) continue;
                int fu = get_fath(u), fv = get_fath(v);
                if (fu != fv) {
                    ec ++, fath[fv] = fu;
                }
            }
        }
        if (ec != vc - 1) {
            quitf(0, "wrong answer, suffix not connect");
        }
    }
    quitf(1, "ok");
    return 0;
}