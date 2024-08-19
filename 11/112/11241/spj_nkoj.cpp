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

const int MAX_N = 500 + 5;
const int MAX_M = 250000 + 5;
int T, N, M, e[MAX_M][3], vis[MAX_N * 2];

namespace GouJingyu {
    #define pii pair<int,int>
    #define fi first
    #define se second
    #define pb push_back
    int N,M;
    int pu[250005],pv[250005],col[250005],res[250005];
    vector<pii>road[505],road1[1005];
    int lk[505],vis[505],id[505];
    bool find(int u,int cl){
        for(auto v:road[u]){
            if(vis[v.fi]==cl)continue;vis[v.fi]=cl;
            if(!lk[v.fi]||find(lk[v.fi],cl)){lk[v.fi]=u,id[v.fi]=v.se;return 1;}
        }return 0;
    }
    int stk[10005],tail,Rt;
    bool vis1[1005],fl=0;
    void print(){for(int i=1;i<=M;++i)if(res[i])printf("%d ",i);puts("");}
    void dfs(int u,int w){
        if(fl)return;
        vis1[u]=1;
        for(auto v:road1[u]){
            if(fl)return;
            if(v.fi==Rt&&(w^col[v.se])==1){
                stk[++tail]=v.se,fl=1;int ct=0;
                while(tail)ct+=res[stk[tail]],res[stk[tail]]^=1,--tail;
                return;
            }
            if(!vis1[v.fi]){
                stk[++tail]=v.se;
                dfs(v.fi,(w^col[v.se]));
                if(fl)return;
                --tail;
            }
        }
    }
    int solve(){
        //scanf("%d%d",&N,&M);
        N = ::N;
        M = ::M;
        fl=0;
        for(int i=1;i<=N;++i)lk[i]=vis[i]=0,road[i].clear();
        for(int i=1;i<=(N<<1);++i)road1[i].clear();
        for(int i=1;i<=M;++i){
            //scanf("%d%d%d",&pu[i],&pv[i],&col[i]);
            pu[i] = ::e[i][0];
            pv[i] = ::e[i][1];
            col[i] = ::e[i][2];
            pv[i]-=N,res[i]=0;
            road[pu[i]].pb(make_pair(pv[i],i));
        }
        int rs=0,ct=0;
        for(int i=1;i<=N;++i)rs+=find(i,i);
        if(rs<N){
            //puts("-1");return;
            return -1;
        }
        for(int i=1;i<=N;++i)res[id[i]]=1,ct^=col[id[i]];
        if(!ct){
            // print();return;
            return 1;
        }
        for(int i=1;i<=M;++i){
            if(res[i])road1[pv[i]+N].pb(make_pair(pu[i],i));
            else road1[pu[i]].pb(make_pair(pv[i]+N,i));
        }
        for(int i=1;i<=(N<<1);++i){
            tail=fl=0;
            for(int j=1;j<=(N<<1);++j)vis1[j]=0;Rt=i;
            dfs(i,0);
            if(fl){
                // print();return;
                return 1;
            }
        }
        // puts("-1");
        return -1;
    }
}

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    fscanf(fin, "%d", &T);
    for (int tid = 1; tid <= T; tid ++) {
        fscanf(fin, "%d%d", &N, &M);
        for (int i = 1; i <= M; i ++) {
            int x, y, c;
            fscanf(fin, "%d%d%d", &x, &y, &c);
            e[i][0] = x;
            e[i][1] = y;
            e[i][2] = c;
        }
        int Ans = GouJingyu::solve(), ans = 0;
        if (Ans == -1) {
            if (fscanf(fout, "%d", &ans) != 1 || ans != -1) {
                sprintf(buf, "Case %d: expect -1 but find %d.", tid, ans);
                quitf(0, buf);
            }
        } else {
            for (int i = 1, j; i <= N; i ++) {
                if (fscanf(fout, "%d", &j) != 1 || j < 1 || j > M) {
                    sprintf(buf, "Case %d: expect edge_id in [1,M] but find %d", tid, j);
                    quitf(0, buf);
                }
                if (vis[e[j][0]] == tid || vis[e[j][1]] == tid) {
                    sprintf(buf, "Case %d: vertex %d appear more than once", tid, vis[e[j][0]] == tid ? e[j][0] : e[j][1]);
                    quitf(0, buf);
                }
                vis[e[j][0]] = tid, vis[e[j][1]] = tid;
                ans += e[j][2];
            }
            if (ans & 1) {
                sprintf(buf, "Case %d: %d black edge(s) in total", tid, ans);
                quitf(0, buf);
            }
        }
    }

    if (fscanf(fout, "%s", buf) != -1) {
        quitf(0, "extra output");
    }
    quitf(1, "ok");
    return 0;
}