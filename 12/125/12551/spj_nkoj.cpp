#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void quitf(int sco, const char* rep) {
    printf("%d\n", sco);
    // printf("%s\n", rep);
    exit(0);
}

const int MAX_N = 300 + 5;

int N, M, Ans, ans;
char mp[MAX_N][MAX_N];

namespace STD {
    const int N = 311,M=3e6+10;

    int n, m;
    int dx[9] = {0, 0, 1, 0, -1, 1, -1, 1, -1},
        dy[9] = {0, 1, 0, -1, 0, -1, 1, 1, -1};
    char a[N][N];

    struct Queue {
        int x, y;
    }q[M], lst[N * N]; int head = 1, tail = 0; bool inqueue[N][N], vis[N][N];

    int S, T, qu[M], lev[N * N], cur[N * N], mf, node_sz;
    int _1conn[N][N], fillsz;
    int fl[N][N];
    bool Sset[N * N];
    struct edge {
        int u, v, w, next;
    }e[N * N << 3]; int h[N * N], e_sz = 1;

    void cnt(int u, int v, int w) {
        e[++e_sz].u = u, e[e_sz].v = v, e[e_sz].w = w, e[e_sz].next = h[u], h[u] = e_sz;
        return;
    }

    void flow_cnt(int u, int v, int w) {
        cnt(u, v, w), cnt(v, u, 0);
        return;
    }

    bool bfs() {
        head = 1, tail = 0;
        for(int i = 1; i <= node_sz; i++)
            lev[i] = 0, cur[i] = h[i];
        qu[++tail] = S;
        lev[S] = 1;
        while(head <= tail) {
            int x = qu[head++];
            for(int i = h[x]; i; i = e[i].next) {
                int v = e[i].v, w = e[i].w;
                if(lev[v] || !w) continue;
                lev[v] = lev[x] + 1;
                qu[++tail] = v;
            }
        }
        return lev[T];
    }

    int dfs(int x, int input) {
        if(x == T) return input;
        int left = input;
        for(int i = cur[x]; i && left; i = e[i].next) {
            cur[x] = i;
            int v = e[i].v, w = e[i].w;
            if(lev[v] == lev[x] + 1) {
                int cost = dfs(v, min(left, w));
                cost = min(cost, min(left, w));
                left -= cost, e[i].w -= cost;
                e[i ^ 1].w += cost;
            }
        }
        return input - left;
    }

    void dinic() {
        while(bfs())
            mf += dfs(S, 0x3f3f3f3f);
        return;
    }

    void gS(int x) {
        Sset[x] = 1;
        for(int i = h[x]; i; i = e[i].next) {
            int v = e[i].v, w = e[i].w;
            if(!Sset[v] && w)
                gS(v);
        }
        return;
    }

    void fill(int stpx, int stpy) {
        memset(vis, 0, sizeof(vis));
        head = 1, tail = 0;
        q[++tail].x = stpx, q[tail].y = stpy;
        vis[stpx][stpy] = 1;
        int f1, f2, f3;
        f1 = f2 = f3 = 0;
        while(head <= tail) {
            Queue x = q[head++];
            bool tag = 0;
            for(int dir = 1; dir <= 8; dir++) {
                int nx = x.x + dx[dir], ny = x.y + dy[dir];
                if(vis[nx][ny]) continue;
                if(a[nx][ny] == '0') continue;
                if(a[nx][ny] == '1' && dir <= 4) {
                    tag = 1;
                    if(f1 == 0) f1 = _1conn[nx][ny];
                    else if(_1conn[nx][ny] != f1 && f2 == 0) f2 = _1conn[nx][ny];
                    else if(_1conn[nx][ny] != f1 && _1conn[nx][ny] != f2 && f3 == 0) f3 = _1conn[nx][ny];
                }
                if(a[nx][ny] == '?') {
                    vis[nx][ny] = 1;
                    q[++tail].x = nx, q[tail].y = ny;
                }
            }
            if(tag)
                a[x.x][x.y] = 0;
        }
        bool isu = 0;
        for(int i = 1; i <= tail; i++) {
            Queue x = q[i];
            if(a[x.x][x.y] == '?')
                isu = 1;
        }
        if(!isu) {
            if(f1 && f2) {
                for(int i = 1; i <= tail; i++) {
                    Queue x = q[i];
                    if(a[x.x][x.y] == 0)
                        a[x.x][x.y] = '0';
                }
                return;
            }
            for(int i = 1; i <= tail; i++) {
                Queue x = q[i];
                if(a[x.x][x.y] == 0)
                    a[x.x][x.y] = '1';
            }
            return;
        }
        else {
            for(int i = 1; i <= tail; i++) {
                Queue x = q[i];
                if(a[x.x][x.y] == 0)
                    a[x.x][x.y] = '0';
            }
        }
        S = 1, T = 2;
        for(int i = 1; i <= node_sz; i++)
            h[i] = 0, Sset[i] = 0;
        node_sz = 2;
        e_sz = 1;
        mf = 0;
        for(int i = 1; i <= tail; i++) {
            if(a[q[i].x][q[i].y] == '?') {
                if(!fl[q[i].x][q[i].y])
                    ++node_sz, fl[q[i].x][q[i].y] = node_sz,
                    lst[node_sz].x = q[i].x, lst[node_sz].y = q[i].y;
                if((q[i].x + q[i].y) % 2 == 0)
                    flow_cnt(S, fl[q[i].x][q[i].y], 1);
                else
                    flow_cnt(fl[q[i].x][q[i].y], T, 1);
                
                for(int dir = 1; dir <= 4; dir++) {
                    int nx = q[i].x + dx[dir], ny = q[i].y + dy[dir];
                    if(nx < 1 || nx > n || ny < 1 || ny > m || a[nx][ny] != '?')
                        continue;
                    if(!fl[nx][ny])
                        ++node_sz, fl[nx][ny] = node_sz,
                        lst[node_sz].x = nx, lst[node_sz].y = ny;
                    if((q[i].x + q[i].y) % 2 == 0)
                        flow_cnt(fl[q[i].x][q[i].y], fl[nx][ny], 0x3f3f3f3f);
                }
            }
        }
        dinic();
        gS(S);
        for(int i = 2; i <= e_sz; i += 2) {
            int u = e[i].u, v = e[i].v;
            if(u != S && u != T && v != T && v != S) continue;
            if(Sset[u] == Sset[v]) {
                if(u == S)
                    a[lst[v].x][lst[v].y] = '1';
                if(v == T)
                    a[lst[u].x][lst[u].y] = '1';
                if(u == T)
                    a[lst[v].x][lst[v].y] = '1';
                if(v == S)
                    a[lst[u].x][lst[u].y] = '1';
            }
            else {
                if(u == S)
                    a[lst[v].x][lst[v].y] = '0';
                if(v == T)
                    a[lst[u].x][lst[u].y] = '0';
                if(u == T)
                    a[lst[v].x][lst[v].y] = '0';
                if(v == S)
                    a[lst[u].x][lst[u].y] = '0';
            }
        }
        return;
    }

    void fill1(int x, int y) {
        _1conn[x][y] = ++fillsz;
        head = 1, tail = 0;
        q[++tail].x = x, q[tail].y = y;
        while(head <= tail) {
            Queue x = q[head++];
            for(int dir = 1; dir <= 4; dir++) {
                int nx = x.x + dx[dir], ny = x.y + dy[dir];
                if(nx < 0 || nx > n + 1 || ny < 0 || ny > m + 1 || _1conn[nx][ny]) continue;
                if(a[nx][ny] == '0' || a[nx][ny] == '?') continue;
                _1conn[nx][ny] = _1conn[x.x][x.y];
                q[++tail].x = nx, q[tail].y = ny;
            }
        }
        return;
    }

    int main() {
        // freopen("optimization.in","r",stdin);
        // freopen("optimization.out","w",stdout);
        // scanf("%d%d%*d", &n, &m);
        n = ::N, m = ::M;
        for(int i = 1; i <= n; i++) {
            // char str = getchar(); int j = 0;
            // while(str < 33 || str > 126) str = getchar();
            // while(str >= 33 && str <= 126) {
            //     a[i][++j] = str;
            //     str = getchar();
            // }
            for (int j = 1; j <= m; j ++) {
                a[i][j] = ::mp[i][j];
            }
        }
        for(int i = 0; i <= n + 1; i++)
            a[i][0] = '1', a[i][m + 1] = '0';
        for(int j = 0; j <= m + 1; j++)
            a[0][j] = '1', a[n + 1][j] = '0';
        for(int i = 1; i <= n; i++) {
            for(int j = 1; j <= m; j++) {
                if(a[i][j] == '?') inqueue[i][j] = 1, q[++tail].x = i, q[tail].y = j;
            }
        }
        while(head <= tail) {
            int px = q[head].x, py = q[head++].y;
            inqueue[px][py] = 0;
            bool A = 0, B = 0;
            for(int dir = 1; dir <= 4; dir++) {
                int nx = px + dx[dir], ny = py + dy[dir];
                if(a[nx][ny] == '?' || a[nx][ny] == '0') continue;
                A = 1; break;
            }
            for(int dir = 1; dir <= 8; dir++) {
                int nx = px + dx[dir], ny = py + dy[dir];
                if(a[nx][ny] == '?' || a[nx][ny] == '1') continue;
                B = 1; break;
            }
            if(!A || !B) continue;
            a[px][py] = '0';
            for(int dir = 1; dir <= 8; dir++) {
                int nx = px + dx[dir], ny = py + dy[dir];
                if(nx < 1 || nx > n || ny < 1 || ny > m || a[nx][ny] == '0' || a[nx][ny] == '1' || inqueue[nx][ny]) continue;
                inqueue[nx][ny] = 1;
                q[++tail].x = nx, q[tail].y = ny;
            }
        }
        for(int i = 0; i <= n + 1; i++) {
            for(int j = 0; j <= m + 1; j++) {
                if(a[i][j] == '1' && !_1conn[i][j]) {
                    fill1(i, j);
                }
            }
        }
        for(int si = 1; si <= n; si++) {
            for(int sj = 1; sj <= m; sj++) {
                if(a[si][sj] != '?' || vis[si][sj]) continue;
                fill(si, sj);
            }
        }
        int finans = 0;
        for(int i = 1; i < n; i++) {
            for(int j = 1; j < m; j++) {
                if(a[i][j + 1] == '0' && a[i + 1][j] == '0' && a[i + 1][j + 1] == '1')
                    finans++;
                if(a[i][j] == '0' && a[i + 1][j] == '1' && a[i][j + 1] == '1' && a[i + 1][j + 1] == '1')
                    finans--;
            }
        }
        return finans;
        // printf("%d\n", finans);
        // for(int i = 1; i <= n; i++) {
        //     for(int j = 1; j <= m; j++)
        //         printf("%c", a[i][j]);
        //     printf("\n");
        // }
        // return 0;
    }
}

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    fscanf(fin, "%d%d%*d", &N, &M);
    for (int i = 1; i <= N; i ++) {
        fscanf(fin, "%s", mp[i] + 1);
    }
    Ans = STD::main();

    if (fscanf(fout, "%d", &ans) != 1 || ans != Ans) {
        quitf(0, "wrong answer, line 1");
    }
    for (int i = 1; i <= N; i ++) {
        if (fscanf(fout, "%s", buf + 1) != 1 || strlen(buf + 1) != M) {
            quitf(0, "read line failed");
        }
        for (int j = 1; j <= M; j ++) {
            if (mp[i][j] == '?' && (buf[j] < '0' || buf[j] > '1') || 
                mp[i][j] != '?' && mp[i][j] != buf[j]) {
                quitf(0, "invalid matrix");
            }
            mp[i][j] = buf[j];
        }
    }
    ans = 0;
    for (int i = 2; i <= N; i ++) {
        for (int j = 2; j <= M; j ++) {
            ans += mp[i][j - 1] == '0' && mp[i - 1][j] == '0' && mp[i][j] == '1';
            ans -= mp[i][j - 1] == '1' && mp[i - 1][j] == '1' && mp[i][j] == '1' && mp[i - 1][j - 1] == '0';
        }
    }
    if (ans != Ans) {
        quitf(0, "wrong answer, matrix");
    }
    quitf(1, "ok");
    return 0;
}