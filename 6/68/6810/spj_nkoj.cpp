#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <queue>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void quitf(int sco, const char* rep) {
    printf("%d\n", sco);
    // printf("%s\n", rep);
    exit(0);
}

const int MAX_N = 90 + 5;
const int MAX_M = 5000 + 5;

int N, M;
int ex[MAX_M], ey[MAX_M];
char e[MAX_N][MAX_N];

namespace luogu_bot_3 {
    int n,m;
    int ver[1000005],ne[1000005],head[100005],tot=1,val[1000005],cost[1000005];
    int min(int x, int y) {
        return x < y ? x : y;
    }
    inline void link(int x,int y,int v,int c){
        ver[++tot]=y;
        ne[tot]=head[x];
        head[x]=tot;val[tot]=v;
    }
    int dis[100005],s,t,cnt;
    queue<int> q;
    bool vis[100005];
    inline bool bfs(){
        for(int i=1;i<=cnt;i++)dis[i]=1e9;
        dis[t]=0;q.push(t);vis[t]=1;
        while(!q.empty()){
            int x=q.front();q.pop();vis[x]=0;
            for(int i=head[x];i;i=ne[i]){
                int u=ver[i];
                if(val[i^1]&&dis[u]>dis[x]+cost[i]){
                    dis[u]=dis[x]+cost[i];
                    if(!vis[u])q.push(u);vis[u]=1;
                }
            }
        }
        return dis[s]!=1e9;
    }
    int dfs(int x,int cap){
        if(x==t||!cap)return cap;
        int res=0;vis[x]=1;
        for(int i=head[x];i;i=ne[i]){
            int u=ver[i];
            if(vis[u]||dis[u]!=dis[x]+cost[i])continue;
            int tmp=dfs(u,min(val[i],cap));
            cap-=tmp;res+=tmp;val[i]-=tmp;val[i^1]+=tmp;
        }
        if(!res)dis[x]=1e9;vis[x]=0;
        return res;
    }
    inline int water(){
        int res=0;
        while(bfs())res+=dfs(s,1e9);
        return res;
    }
    bool tag[105][105];
    int mp[105],id[105][105],ans[105][105],loc[105],out[105];
    int main(){
        // scanf("%d%d",&n,&m);
        n = N, m = M;
        s=++cnt;t=++cnt;
        for(int i=1;i<=n;i++){
            mp[i]=++cnt;
            for(int j=i+1;j<=n;j++){
                id[i][j]=id[j][i]=++cnt;
                link(s,id[i][j],1,0);link(id[i][j],s,0,0);
            }
            link(mp[i],t,1,-1);link(t,mp[i],0,1);loc[i]=1;out[i]=tot;
        }
        for(int i=1;i<=M;i++){
            int x = ex[i],y = ey[i];
            // scanf("%d%d",&x,&y);
            tag[x][y]=tag[y][x]=1;
            link(id[x][y],mp[x],1,0);link(mp[x],id[x][y],0,0);ans[x][y]=tot;
        }
        for(int i=1;i<=n;i++){
            for(int j=i+1;j<=n;j++){
                if(tag[i][j])continue;
                link(id[i][j],mp[i],1,0);link(mp[i],id[i][j],0,0);ans[i][j]=tot;
                link(id[i][j],mp[j],1,0);link(mp[j],id[i][j],0,0);ans[j][i]=tot;
            }
        }
        int res=0;
        while(res!=n*(n-1)/2){
            res+=water();
            for(int i=1;i<=n;i++){
                if(val[out[i]]){
                    link(mp[i],t,1,loc[i]*loc[i]-(loc[i]+1)*(loc[i]+1));
                    link(t,mp[i],0,(loc[i]+1)*(loc[i]+1)-loc[i]*loc[i]);loc[i]++;out[i]=tot;
                }
            }
        }
        int Res = 0;
        for (int x = 1; x <= n; x ++) {
            for (int y = 1; y <= n; y ++) {
                if (!val[ans[x][y]]) continue;
                for (int z = 1; z <= n; z ++) {
                    if (val[ans[y][z]] && val[ans[z][x]]) {
                        Res ++;
                    }
                }
            }
        }
        // for(int i=1;i<=n;i++){
        //     for(int j=1;j<=n;j++)printf("%d",val[ans[i][j]]);
        //     puts("");
        // }
        return Res;
    }
}

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    fscanf(fin, "%d%d", &N, &M);
    for (int i = 1; i <= M; i ++) {
        fscanf(fin, "%d%d", &ex[i], &ey[i]);
    }

    int Ans = luogu_bot_3::main();
    for (int i = 1; i <= N; i ++) {
        if (fscanf(fout, "%s", buf) != 1 || strlen(buf) != N) {
            quitf(0, "read line failed");
        }
        for (int j = 1; j <= N; j ++) {
            char c = buf[j - 1];
            if (c < '0' || c > '1') {
                quitf(0, "line invalid [1]");
            }
            if (i == j && c != '0')  {
                quitf(0, "line invalid [2]");
            }
            e[i][j] = c;
            if (i > j && e[i][j] == e[j][i]) {
                quitf(0, "line invalid [3]");
            }
        }
    }
    for (int i = 1; i <= M; i ++) {
        int x = ex[i], y = ey[i];
        if (e[x][y] != '1') {
            quitf(0, "line invalid [4]");
        }
    }
    if (fscanf(fout, "%s", buf) != -1) {
        quitf(0, "extra output");
    }
    int ans = 0;
    for (int x = 1; x <= N; x ++) {
        for (int y = 1; y <= N; y ++) {
            if (e[x][y] != '1') continue;
            for (int z = 1; z <= N; z ++) {
                if (e[y][z] == '1' && e[z][x] == '1') {
                    ans ++;
                }
            }
        }
    }
    if (ans != Ans) {
        quitf(0, "wrong answer");
    }
    quitf(1, "ok");
    return 0;
}