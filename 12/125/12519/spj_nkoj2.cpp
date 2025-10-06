#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <algorithm>
#include <cstring>

using namespace std;

FILE *fin, *fout, *fsave;
#ifdef LOCAL
const char* SAVE = "nodgd_akioi_P12519_CEOI2025_D2T3.txt";
#else
const char* SAVE = "C:/Website/TouchStone/App_Data/Judge/nodgd_akioi_P12519_CEOI2025_D2T3.txt";
#endif
char buf[1 << 20];
void quitf(int sco, const char* rep) {
    printf("%d\n", sco);
#ifdef LOCAL
    printf("%s\n", rep);
#endif
    exit(0);
}

const int MAX_T = 100 + 5;
const int MAX_N = 10000 + 5;
const int MAX_Q = 800000 + 5;
const int C = 14;

int T;
struct Graph {
    int n, m, t, go[MAX_N];
    vector<pair<int,int>> nei[MAX_N];
    void check() {
        // 先检查go[]是否形成一棵树，计算每个节点深度
        static vector<int> son[MAX_N];
        static int qh, qt, q[MAX_N], dep[MAX_N], dis[MAX_N];
        for (int i = 1; i <= n; i ++) {
            son[i].clear();
            dep[i] = 1e9;
            dis[i] = 1e9;
        }
        for (int i = 1; i <= n; i ++) {
            if (i == t) continue;
            son[go[i]].push_back(i);
        }
        q[qh = 0] = t, qt = 1, dep[t] = 0;
        while (qh != qt) {
            int u = q[qh ++];
            for (int v: son[u]) {
                if (dep[v] > dep[u]) {
                    dep[v] = dep[u] + 1;
                    q[qt ++] = v;
                }
            }
        }
        if (qh != n) {
            quitf(0, "wrong answer, not tree");
        }

        // 再计算原图最短路径树
        q[qh = 0] = t, qt = 1, dis[t] = 0;
        while (qh != qt) {
            int u = q[qh ++];
            for (auto e: nei[u]) {
                if (dis[e.first] > dis[u] + 1) {
                    dis[e.first] = dis[u] + 1;
                    q[qt ++] = e.first;
                }
            }
        }
        for (int i = 1; i <= n; i ++) {
            if (dep[i] > dis[i] + C) {
                quitf(0, "wrong answer, out of limit (min+C)");
            }
        }
    }
} graph[MAX_T];
int Q, qry[MAX_Q];

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    fsave = fopen(SAVE, "r");
    if (fscanf(fsave, "%s", buf) != 1 || strcmp(buf, "error") == 0) {
        quitf(0, "pass");
    }

    // 读所有图，生成询问顺序
    sscanf(buf, "%d", &T);
    for (int tid = 1; tid <= T; tid ++) {
        auto &g = graph[tid];
        fscanf(fsave, "%d%d%d", &g.n, &g.m, &g.t);
        for (int i = 0; i < g.m; i ++) {
            int x, y, z;
            fscanf(fsave, "%d%d%d", &x, &y, &z);
            g.nei[x].push_back(make_pair(y, z));
            g.nei[y].push_back(make_pair(x, z));
        }
        for (int i = 1; i <= g.n; i ++) {
            if (i == g.t) continue;
            qry[++ Q] = tid << 16 | i;
            qry[++ Q] = tid << 16 | i;
        }
    }
    srand(0x12519);
    random_shuffle(qry + 1, qry + 1 + Q);

    // 读用户输出，检查移动合法性
    for (int i = 1; i <= Q; i ++) {
        auto &g = graph[qry[i] >> 16];
        int u = qry[i] & 0xffff, v, ok = 0;
        int sub = (qry[i] + 14) / 15;
        if (fscanf(fout, "%d", &v) != 1 || v < 1 || v > g.n) {
            quitf(0, "read int failed");
        }
        for (auto e: g.nei[u]) {
            if (e.first == v) {
                ok = 1;
                break;
            }
        }
        if (!ok) {
            quitf(0, "illegal move");
        }
        if (g.go[u] && g.go[u] != v) {
            quitf(0, "different answers between same queries");
        }
        g.go[u] = v;
    }
    // 每张图检查能否移动到目的地
    for (int tid = 1; tid <= T; tid ++) {
        graph[tid].check();
    }
    quitf(1, "ok");
    return 0;
}