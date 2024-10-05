#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <algorithm>
#include <queue>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void quitf(int sco, const char* rep) {
    printf("%d\n", sco);
    printf("%s\n", rep);
    exit(0);
}

const int MAX_N = 100000 + 5;

int N, Ans, ans, p[MAX_N], vis[MAX_N];
vector<int> a[MAX_N];

namespace qoj_std_code {
    constexpr int N=100000,M=200000;
    constexpr int tN=N*3+1,tM=N+M+N*3+N*2;
    vector<int> vec[N+10];
    int n,val[N+10],vtop;
    int getid(int x){
        int rv=lower_bound(val+1,val+1+vtop,x)-val;
        if(val[rv]==x) return rv;
        return -1;
    }
    struct EDGE{
        int to,next,w;
    }e[tM*2+20];
    int head[tN+10],etop,headc[tN+10];
    void adde(int u,int v,int w){
        e[etop].to=v;
        e[etop].next=head[u];
        e[etop].w=w;
        head[u]=etop++;
    }
    void add(int u,int v,int w){
        adde(u,v,w);
        adde(v,u,0);
    }
    int dis[tN+10],vis[tN+10];
    deque<int> q;
    void bfs(int x){
        memset(dis,63,sizeof(dis));
        dis[x]=0;
        q.push_back(x);
        int i;
        while(!q.empty()){
            x=q.front();
            q.pop_front();
            for(i=head[x];~i;i=e[i].next){
                if(!e[i^1].w) continue;
                if(dis[e[i].to]>dis[x]+1){
                    dis[e[i].to]=dis[x]+1;
                    q.push_back(e[i].to);
                }
            }
        }
    }
    int dfs(int s,int t,int w){
        if(s==t) return w;
        vis[s]=1;
        int b=w,tmp;
        for(int &i=head[s];~i;i=e[i].next){
            if(!e[i].w) continue;
            if(vis[e[i].to]) continue;
            if(dis[e[i].to]!=dis[s]-1) continue;
            tmp=dfs(e[i].to,t,min(w,e[i].w));
            w-=tmp;
            e[i].w-=tmp;
            e[i^1].w+=tmp;
            if(!w) break;
        }
        vis[s]=0;
        return b-w;
    }
    int Dinic(int s,int t){
        memcpy(headc,head,sizeof(head));
        int sum=0,flow;
        while(1){
            bfs(t);
            if(dis[s]>=1e7) break;
            sum+=flow=dfs(s,t,(int)1e9);
            memcpy(head,headc,sizeof(head));
        }
        return sum;
    }
    int b[N+10],btop,abab[tM*2+10];
    void dfs(int x){
        if(1<=x&&x<=n) b[++btop]=x;
        if(x==tN) return;
        for(int&i=head[x];~i;i=e[i].next){
            if(abab[i]!=1){
                if(!e[i^1].w) continue;
                if(vis[e[i].to]) continue;
                if(i&1) continue;
                if(abab[i]==2) continue;
            }
            --e[i^1].w;
            dfs(e[i].to);
            break;
        }
    }
    int nxt[N+10],vval[N+10],vvis[N+10];
    int main(){
        memset(head,255,sizeof(head));
        // ios::sync_with_stdio(0);
        // cin.tie(0);
        n = ::N;// cin>>n;
        int i;
        for(i=1;i<=n;++i){
            int k;
            k = ::a[i].size();// cin>>k;
            vec[i].resize(k);
            for(int j=0;j<k;++j) {
                vec[i][j] = ::a[i][j];// cin>>vec[i][j];
            }
            sort(vec[i].begin(),vec[i].end());
            val[++vtop]=vec[i].back();
        }
        sort(val+1,val+1+vtop);
        vtop=unique(val+1,val+1+vtop)-val-1;
        val[vtop+1]=1e9;
        for(i=1;i<=n;++i){
            add(i,n+getid(vec[i].back()),1);
            for(auto j:vec[i]){
                int o=getid(j);
                if(o!=-1&&j!=vec[i].back()){
                    add(n+vtop+o,i,1);
                }
            }
        }
        for(i=1;i<=vtop;++i){
            add(n+i,tN+2,1);
            add(tN+1,n+vtop+i,1);
            add(n+i,n+vtop+i,n);
            abab[etop-2]=1;
            abab[etop-1]=2;
        }
        for(i=1;i<=n;++i){
            add(0,i,1);
        }
        for(i=1;i<=vtop;++i){
            add(n+vtop+i,tN,1);
        }
        add(tN,0,n);
        int tmp=Dinic(tN+1,tN+2);
        // assert(tmp==vtop);
        tmp=e[etop-1].w;
        vis[tN+1]=vis[tN+2]=1;
        e[etop-2].w=e[etop-1].w=0;
        tmp-=Dinic(tN,0);
        return n-tmp;
        // cout<<n-tmp<<'\n';
        // for(int i=0;i<n;++i){
        //     dfs(0);
        // }
        // static bool vvis[tN+10];
        // static vector<int>V[tN+10];
        // for(int i=1;i<=btop;++i){
        //     vvis[b[i]]=1;
        // }
        // for(int i=1;i<=n;++i)
        //     if(!vvis[i])V[getid(vec[i].back())].emplace_back(i);
        // for(int i=1;i<=btop;++i){
        //     cout<<b[i]<<' ';
        //     auto&v=V[getid(vec[b[i]].back())];
        //     for(int x:v)cout<<x<<' ';
        //     v.clear();
        // }
        // for(int i=1;i<=vtop;++i)
        //     for(int x:V[i])
        //         cout<<x<<' ';
        // cout<<'\n';
        // return 0;
    }
}


int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    fscanf(fin, "%d", &N);
    if (fscanf(fout, "%d", &ans) != 1 || 
        ans < 0 || ans >= N) {
        quitf(0, "invalid output, read answer failed");
    }
    for (int i = 1; i <= N; i ++) {
        if (fscanf(fout, "%d", &p[i]) != 1 || 
            p[i] < 1 || p[i] > N || vis[p[i]]) {
            quitf(0, "invalid output, read permutation failed");
        }
        vis[p[i]] = 1;
    }
    if (fscanf(fout, "%s", buf) != -1) {
        quitf(0, "extra output");
    }
    
    for (int i = 1; i <= N; i ++) {
        int k, x;
        fscanf(fin, "%d", &k);
        for (int j = 0; j < k; j ++) {
            fscanf(fin, "%d", &x);
            a[i].push_back(x);
        }
        sort(a[i].begin(), a[i].end());
    }
    Ans = qoj_std_code::main();
    if (ans != Ans) {
        quitf(0, "wrong answer, ans != Ans");
    }

    ans = 0;
    for (int i = 1; i < N; i ++) {
        int x = a[p[i]].back();
        auto &b = a[p[i + 1]];
        auto it = lower_bound(b.begin(), b.end(), x);
        if (it != b.end() && *it == x) {
            ans ++;
        }
    }
    if (ans != Ans) {
        quitf(0, "wrong answer, bad permutation");
    }
    quitf(1, "ok");
    return 0;
}