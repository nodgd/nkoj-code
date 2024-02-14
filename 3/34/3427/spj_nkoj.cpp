#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>

using namespace std;

FILE *fin, *fout, *fans;
void quitf(double sco, const char* rep) {
    printf("%.1lf\n", sco);
    // printf("%s\n", rep);
    exit(0);
}

//////////////////////////////////////////////////////////////// By nodgd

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

const int MAX_N = 100000 + 5;
const int INF32 = 1e9;

int N;
int ax[MAX_N], ay[MAX_N], ai[MAX_N];
int go[MAX_N][5], gof[MAX_N][5], lcnt[MAX_N], rcnt[MAX_N];

void init_go() {
    for (int i = 0; i <= N; i ++) {
        for (int j = 0; j <= 4; j ++) {
            go[i][j] = -1;
        }
    }
    // go[i][1] = 左上
    sort(ai, ai + 1 + N, [] (int i, int j) {
        return ax[i] + ay[i] < ax[j] + ay[j] || ax[i] + ay[i] == ax[j] + ay[j] && ay[i] < ay[j];
    });
    for (int i = 1; i <= N; i ++) {
        if (ax[ai[i - 1]] + ay[ai[i - 1]] == ax[ai[i]] + ay[ai[i]]) {
            go[ai[i - 1]][1] = ai[i];
        }
    }
    // go[i][2] = 上
    sort(ai, ai + 1 + N, [] (int i, int j) {
        return ax[i] < ax[j] || ax[i] == ax[j] && ay[i] < ay[j];
    });
    for (int i = 1; i <= N; i ++) {
        if (ax[ai[i - 1]] == ax[ai[i]]) {
            go[ai[i - 1]][2] = ai[i];
        }
    }
    // go[i][3] = 右上
    sort(ai, ai + 1 + N, [] (int i, int j) {
        return ax[i] - ay[i] < ax[j] - ay[j] || ax[i] - ay[i] == ax[j] - ay[j] && ay[i] < ay[j];
    });
    for (int i = 1; i <= N; i ++) {
        if (ax[ai[i - 1]] - ay[ai[i - 1]] == ax[ai[i]] - ay[ai[i]]) {
            go[ai[i - 1]][3] = ai[i];
        }
    }
    // go[i][0] = 左  go[i][4] = 右
    sort(ai, ai + 1 + N, [] (int i, int j) {
        return ay[i] < ay[j] || ay[i] == ay[j] && ax[i] < ax[j];
    });
    for (int i = 1; i <= N; i ++) {
        if (ay[ai[i - 1]] == ay[ai[i]]) {
            go[ai[i]][0] = ai[i - 1];
            go[ai[i - 1]][4] = ai[i];
            lcnt[ai[i]] = lcnt[ai[i - 1]] + 1;
        }
    }
    for (int i = N - 1; i >= 0; i --) {
        if (ay[ai[i + 1]] == ay[ai[i]]) {
            rcnt[ai[i]] = rcnt[ai[i + 1]] + 1;
        }
    }
}
namespace Task1 {
    const int MAX_V = 200000 + 5;
    const int MAX_E = 600000 + 5;
    int E, V, S, T, elast[MAX_V];
    struct Edge {
        int y, z, next;
    } e[MAX_E];
    int deg[MAX_V], q[MAX_V], qh, qt;
    int dis_S[MAX_V], dis_T[MAX_V];

    void add_edge(int x, int y, int z) {
        e[E].y = y, e[E].z = z;
        e[E].next = elast[x], elast[x] = E ++;
    }
    int solve() {
        // 先建个DAG
        E = 1, V = N << 2 | 3;
        S = 3, T = 2;
        add_edge(S, T, 0);
        for (int d = 1, j; d <= 3; d ++) {
            if ((j = go[0][d]) != -1) {
                add_edge(S, j << 2 | 0, 1);
            }
        }
        for (int i = 1, j; i <= N; i ++) {
            add_edge(i << 2 | 0, i << 2 | 1, 0);
            add_edge(i << 2 | 0, i << 2 | 2, 0);
            add_edge(i << 2 | 1, i << 2 | 3, 0);
            add_edge(i << 2 | 2, i << 2 | 3, 0);
            add_edge(i << 2 | 3, T, 0);
            if ((j = go[i][0]) != -1) {
                add_edge(i << 2 | 1, j << 2 | 1, 1);
                if (rcnt[i]) {
                    add_edge(i << 2 | 0, j << 2 | 1, rcnt[i] + 1);
                }
            }
            if ((j = go[i][4]) != -1) {
                add_edge(i << 2 | 2, j << 2 | 2, 1);
                if (lcnt[i]) {
                    add_edge(i << 2 | 0, j << 2 | 2, lcnt[i] + 1);
                }
            }
            for (int d = 1; d <= 3; d ++) {
                if ((j = go[i][d]) != -1) {
                    add_edge(i << 2 | 3, j << 2 | 0, 1);
                }
            }
        }

        // 先搞个拓扑序出来
        for (int i = 1; i < E; i ++) {
            deg[e[i].y] ++;
        }
        qh = qt = 0;
        for (int i = 1; i <= V; i ++) {
            if (!deg[i]) {
                q[qt ++] = i;
            }
        }
        while (qh != qt) {
            int u = q[qh ++];
            for (int j = elast[u], v; j; j = e[j].next) {
                if (!-- deg[v = e[j].y]) {
                    q[qt ++] = v;
                }
            }
        }

        // 然后再算dis_S和dis_T
        for (int i = 1; i <= V; i ++) {
            dis_S[i] = dis_T[i] = -INF32;
        }
        dis_S[S] = 0, dis_T[T] = 0;
        for (int i = 0, u; i < qh; i ++) {
            for (int j = elast[u = q[i]], v; v = e[j].y, j; j = e[j].next) {
                dis_S[v] = max(dis_S[v], dis_S[u] + e[j].z);
            }
        }
        for (int i = qh - 1, u; i >= 0; i --) {
            for (int j = elast[u = q[i]], v; v = e[j].y, j; j = e[j].next) {
                dis_T[u] = max(dis_T[u], dis_T[v] + e[j].z);
            }
        }

        // 打印路径
        // printf("%d\n", dis_T[S]);
        // for (int u = S; u != T; ) {
        //     for (int j = elast[u], v; v = e[j].y, j; j = e[j].next) {
        //         if (dis_T[u] == dis_T[v] + e[j].z) {
        //             if (e[j].z) {
        //                 if (e[j].z > 1 && go[u >> 2][4] == (v >> 2)){
        //                     for (int x = go[u >> 2][0]; x != -1; x = go[x][0]) {
        //                         printf("%d ", x);
        //                     }
        //                 } else if (e[j].z > 1) {
        //                     for (int x = go[u >> 2][4]; x != -1; x = go[x][4]) {
        //                         printf("%d ", x);
        //                     }
        //                 }
        //                 printf("%d%c", v >> 2, dis_T[v] ? ' ' : '\n');
        //             }
        //             u = v;
        //             break;
        //         }
        //     }
        // }
        // 为Task2做准备
        for (int u = 3; u <= V; u += 4) {
            for (int j = elast[u], v; j; j = e[j].next) {
                int t = dis_S[u] + e[j].z + dis_T[v = e[j].y];
                if (t == dis_T[S] && v != T) {
                    int x = u >> 2, y = v >> 2;
                    for (int d = 1; d <= 3; d ++) {
                        if (go[x][d] == y) {
                            gof[x][d] = 1;
                        }
                    }
                }
            }
        }
        return dis_T[S];
    }
}

namespace Task2 {
    const int MAX_V = 50000 + 15;
    const int MAX_E = 600000 + 4;

    int V, E, S, T, Flow, Vcnt;
    int fi[MAX_V], fo[MAX_V];
    int q[MAX_V], qh, qt, elast[MAX_V], ecur[MAX_V], dis[MAX_V], gap[MAX_V];
    struct Edge {
        int y, c, next;
    } e[MAX_E];
    void add_edge(int x, int y, int c) {
        e[E].y = y, e[E].c = c;
        e[E].next = elast[x], elast[x] = E ++;
        e[E].y = x, e[E].c = 0;
        e[E].next = elast[y], elast[y] = E ++;
    }
    void bfs() {
        Vcnt = 0;
        for (int i = 0; i <= V; i ++) {
            dis[i] = V;
            gap[i] = 0;
            ecur[i] = elast[i];
        }
        dis[T] = 0, q[qh = 0] = T, qt = 1;
        while (qh != qt) {
            int u = q[qh ++];
            for (int j = elast[u], v; j; j = e[j].next) {
                v = e[j].y;
                if (e[j ^ 1].c && dis[v = e[j].y] > dis[u] + 1) {
                    dis[v] = dis[u] + 1;
                    q[qt ++] = v;
                }
            }
        }
        for (int i = 0; i <= V; i ++) {
            gap[dis[i]] ++;
        }
    }
    int isap(int u, int flow) {
        if (u == T) return flow;
        int flow_now = 0;
        for (int &j = ecur[u], v; j; j = e[j].next) {
            if (e[j].c && dis[u] == dis[v = e[j].y] + 1) {
                int f = isap(v, min(e[j].c, flow - flow_now));
                flow_now += f, e[j].c -= f, e[j ^ 1].c += f;
                if (flow_now == flow || dis[S] >= V) return flow_now;
            }
        }
        if (!-- gap[dis[u]]) dis[S] = V;
        ++ gap[++ dis[u]], ecur[u] = elast[u], Vcnt ++;
        return flow_now;
    }
    int solve() {
        E = 2, V = N + 3;
        S = 0, T = N + 1;
        for (int i = 0; i <= N; i ++) {
            for (int d = 1, j; d <= 3; d ++) {
                if ((j = go[i][d]) != -1 && gof[i][d]) {
                    add_edge(i, j, INF32);
                    fo[i] += 1;
                    fi[j] += 1;
                }
            }
        }
        for (int i = 1; i <= N; i ++) {
            if (fo[i] && !fi[i]) {
                add_edge(S, i, INF32);
            } else if (fi[i] && !fo[i]) {
                add_edge(i, T, INF32);
            }
        }
        S = N + 2, T = N + 3;
        for (int i = 0; i <= N; i ++) {
            if (fi[i] > fo[i]) {
                add_edge(S, i, fi[i] - fo[i]);
            } else if (fi[i] < fo[i]) {
                add_edge(i, T, fo[i] - fi[i]);
            }
        }
        add_edge(N + 1, 0, INF32);

        for (bfs(); dis[S] <= V; isap(S, INF32)) {
            if (Vcnt > N >> 2) bfs();
        }
        Flow = e[E - 1].c;
        e[E - 1].c = e[E - 2].c = 0;
        S = N + 1, T = 0;
        for (bfs(); dis[S] <= V; Flow -= isap(S, INF32)) {
            if (Vcnt > N >> 2) bfs();
        }
        // printf("%d\n", Flow);
        return Flow;
    }
}

namespace Checker {
    int ans, vis[MAX_N];
    void run(int Ans1, int Ans2) {
        double score = 0;
        if (fscanf(fout, "%d", &ans) != 1) {
            quitf(score, "invalid output, line 1");
        } else if (ans != Ans1) {
            quitf(score, "wrong answer, line 1");
        }
        score = 0.2;

        for (int i = 1, u = 0, v; i <= ans; i ++) {
            if (fscanf(fout, "%d", &v) != 1 || v < 1 || v > N || vis[v]) {
                quitf(score, "invalid output, line 2");
            }
            int ok = 0, s, t;
            if (ay[u] < ay[v]) {
                for (int d = 1; d <= 3; d ++) {
                    ok |= go[u][d] == v;
                }
            } else if (ax[u] < ax[v]) {
                for (s = u; s != -1 && vis[s]; s = go[s][4]);
                for (; u != s; t = go[u][4], go[u][4] = s, u = t);
                ok |= u == v;
            } else {
                for (s = u; s != -1 && vis[s]; s = go[s][0]);
                for (; u != s; t = go[u][0], go[u][0] = s, u = t);
                ok |= u == v;
            }
            if (!ok) {
                quitf(score, "wrong answer, line 2");
            }
            vis[u = v] = 1;
        }
        score = 0.4;

        if (fscanf(fout, "%d", &ans) != 1) {
            quitf(score, "invalid output, line 3");
        } else if (ans != Ans2) {
            quitf(score, "wrong answer, line 3");
        }
        score = 1.0;
        quitf(score, "ok");
    }
}

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }
    
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        ax[i] = read_int();
        ay[i] = read_int();
        ai[i] = i;
    }
    init_go();
    int Ans1 = Task1::solve();
    int Ans2 = Task2::solve();
    Checker::run(Ans1, Ans2);
    return 0;
}