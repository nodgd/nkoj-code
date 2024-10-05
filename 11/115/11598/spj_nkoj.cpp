#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>
#include <vector>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void quitf(int sco, const char* rep) {
    printf("%d\n", sco);
    // printf("%s\n", rep);
    exit(0);
}

const int MAX_N = 300 + 5;
const int MAX_E = 180000 + 5;
const int INF32 = 1e9;

int Testcase, N, M;
int flow_give[MAX_N][MAX_N], flow_real[MAX_N][MAX_N];
pair<int,int> edge[MAX_E];
int fath[MAX_N], ver[MAX_N];
int S, T, E, F;
int elast[MAX_N], ecur[MAX_N], dis[MAX_N], vis[MAX_N], vis_;
struct Edge {
    int y, c, next;
} e[MAX_E];
int TE;
struct TreeEdge {
    int x, y, z;
    bool operator < (const TreeEdge &t) const {
        return z > t.z;
    }
} te[MAX_N];
vector<int> tv[MAX_N];

int get_fath(int i) {
    return fath[i] == i ? i : fath[i] = get_fath(fath[i]);
}
bool merge_edges(int f) {
    for (int i = 1; i <= N; i ++) {
        for (int j = i + 1; j <= N; j ++) {
            if (flow_give[i][j] == f) {
                int u = get_fath(i), v = get_fath(j);
                if (u != v) {
                    fath[u] = v;
                    ver[v] += ver[u];
                }
            }
        }
    }
    // printf("merge(f=%d):\n", f);
    // for (int i = 1; i <= N; i ++) {
    //     if (fath[i] == i) {
    //         printf("([%d,v=%d]:", i, ver[i]);
    //         for (int j = 1; j <= N; j ++) {
    //             if (get_fath(j) == i) {
    //                 printf("%d,", j);
    //             }
    //         }
    //         printf(") ");
    //     }
    // }
    // printf("\n");
    for (int i = 1; i <= N; i ++) {
        for (int j = i + 1; j <= N; j ++) {
            if (get_fath(i) == get_fath(j) && flow_give[i][j] < f) {
                return false;
            }
        }
    }
    return true;
}
bool check_matrix() {
    // 检查主对角线、检查对称性
    for (int i = 1; i <= N; i ++) {
        if (flow_give[i][i] != 0) {
            return false;
        }
        for (int j = i + 1; j <= N; j ++) {
            if (flow_give[i][j] != flow_give[j][i]) {
                return false;
            }
        }
    }

    for (int i = 1; i <= N; i ++) {
        fath[i] = i;
        ver[i] = 1;
    }
    // 合并边三检查矩阵，备份并查集
    if (!merge_edges(3)) {
        return false;
    }
    static int f3[MAX_N], v3[MAX_N];
    for (int i = 1; i <= N; i ++) {
        f3[i] = get_fath(i);
        v3[i] = f3[i] == i ? ver[i] : 0;
    }
    // 合并边双检查矩阵，分组检查边三
    if (!merge_edges(2)) {
        return false;
    }
    for (int i = 1; i <= N; i ++) {
        if (get_fath(i) != i) continue;
        vector<int> s;
        int good = 0;
        for (int j = 1; j <= N; j ++) {
            if (f3[j] == j && get_fath(j) == i) {
                s.push_back(v3[j]);
                good += v3[j] == 1 || v3[j] >= 4;
            }
        }
        sort(s.begin(), s.end());
        if (s.size() == 1) {
            if (s[0] == 2 || s[0] == 3) {
                return false;
            }
        } else {
            if (good < 2) {
                return false;
            }
            if (s.size() == 2 && s[0] == 1 && s[1] == 1) {
                return false;
            }
        }
    }
    // 最后再合并连通块检查矩阵
    if (!merge_edges(1)) {
        return false;
    }
    return true;
}

void add_edge(int x, int y) {
    e[E].y = y, e[E].c = 1, e[E].next = elast[x], elast[x] = E ++;
    e[E].y = x, e[E].c = 1, e[E].next = elast[y], elast[y] = E ++;
}
bool bfs() {
    static int q[MAX_N], qh, qt;
    for (int i = 1; i <= N; i ++) {
        dis[i] = INF32;
        ecur[i] = elast[i];
    }
    dis[q[0] = T] = 0;
    qh = 0, qt = 1;
    while (qh != qt) {
        int u = q[qh ++];
        for (int j = elast[u], v; j; j = e[j].next) {
            if (e[j ^ 1].c && dis[v = e[j].y] > dis[u] + 1) {
                dis[v] = dis[u] + 1;
                q[qt ++] = v;
            }
        }
    }
    return dis[S] < INF32;
}
int dfs(int u, int flow) {
    if (u == T) {
        return flow;
    }
    int flow_now = 0;
    for (int &j = ecur[u], v; j; j = e[j].next) {
        if (e[j].c && dis[u] == dis[v = e[j].y] + 1) {
            int f = dfs(v, min(e[j].c, flow - flow_now));
            flow_now += f, e[j].c -= f, e[j ^ 1].c += f;
            if (flow == flow_now) {
                return flow_now;
            }
        }
    }
    return flow_now;
}
void min_cut_tree(int l, int r) {
    if (l == r) return;
    
    // 重新建图Dinic
    S = ver[l], T = ver[r], E = 2, F = 0;
    for (int i = 1; i <= M; i ++) {
        add_edge(edge[i].first, edge[i].second);
    }
    for (; bfs(); F += dfs(S, INF32));
    for (int i = 1; i <= N; i ++) {
        elast[i] = 0;
    }
    te[++ TE] = (TreeEdge){S, T, F};

    // 划分点集
    sort(ver + l, ver + r + 1, [] (int i, int j) {
        return dis[i] > dis[j];
    });
    int mid = r;
    for (; dis[ver[mid]] < INF32; mid --);
    for (int i = l; i <= mid; i ++) {
        for (int j = r; j > mid; j --) {
            int x = ver[i], y = ver[j];
            if (x > y) swap(x, y);
            flow_real[x][y] = min(flow_real[x][y], F);
        }
    }
    min_cut_tree(l, mid);
    min_cut_tree(mid + 1, r);
}

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    fscanf(fin, "%d\n", &Testcase);
    for (int tid = 1; tid <= Testcase; tid ++) {
        // 先把输入读进来
        fscanf(fin, "%d\n", &N);
        for (int i = 1; i <= N; i ++) {
            fscanf(fin, "%[^\n]\n", buf);
            for (int j = 1; j <= N; j ++) {
                flow_give[i][j] = buf[j - 1 << 1] - '0';
            }
        }

        // 判断是Yes还是No
        bool Ans = check_matrix();
        
        if (!Ans) {
            // 读取No
            if (fscanf(fout, "%s", buf) != 1 || 
                strcmp(buf, "No")) {
                quitf(0, "wrong answer, expect No");
            }
        } else {
            // 读取Yes
            if (fscanf(fout, "%s", buf) != 1 ||
                strcmp(buf, "Yes")) {
                quitf(0, "wrong answer, expect Yes");
            }
            // 读边，检查自环
            if (fscanf(fout, "%d", &M) != 1 ||
                M < 0 || M > N * (N - 1) / 2) {
                quitf(0, "invalid output, read M failed, or out of range");
            }
            for (int i = 1; i <= M; i ++) {
                int x = 0, y = 0;
                if (fscanf(fout, "%d%d", &x, &y) != 2 ||
                    x < 1 || x > N || y < 1 || y > N || x ==  y) {
                    quitf(0, "invalid output, read x,y filaed, or out of range, or self loop");
                }
                if (x > y) swap(x, y);
                edge[i] = make_pair(x, y);
            }

            // 检查重边
            sort(edge + 1, edge + M);
            for (int i = 1, j = 2; i <= M; i ++) {
                if (i > 1 && edge[i] == edge[i - 1]) {
                    quitf(0, "invalid output, not simple graph");
                }
            }

            // 跑最小割树
            for (int i = 1; i <= N; i ++) {
                ver[i] = i;
            }
            min_cut_tree(1, N);

            // 最小割树还原矩阵
            sort(te + 1, te + TE + 1);
            for (int i = 1; i <= N; i ++) {
                tv[i].clear();
                tv[i].push_back(i);
                fath[i] = i;
            }
            for (int i = 1; i <= TE; i ++) {
                int u = get_fath(te[i].x), v = get_fath(te[i].y);
                if (tv[u].size() < tv[v].size()) swap(u, v);
                for (int x: tv[u]) {
                    for (int y: tv[v]) {
                        flow_real[x][y] = te[i].z;
                        flow_real[y][x] = te[i].z;
                    }
                }
                tv[u].insert(tv[u].end(), tv[v].begin(), tv[v].end());
                fath[v] = u;
            }

            for (int i = 1; i <= N; i ++) {
                for (int j = i + 1; j <= N; j ++) {
                    if (flow_real[i][j] != flow_give[i][j]) {
                        printf("i=%d,j=%d\n", i, j);
                        quitf(0, "wrong answer, flow_real != flow_give");
                    }
                }
            }
            TE = 0;
        }
    }
    if (fscanf(fout, "%s", buf) != -1) {
        quitf(0, "extra output");
    }
    quitf(1, "ok");
    return 0;
}