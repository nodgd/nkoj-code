#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <algorithm>

using namespace std;

FILE *fsave;
#ifdef LOCAL
const char* SAVE = "nodgd_akioi_P12519_CEOI2025_D2T3.txt";
#else
const char* SAVE = "C:/Website/TouchStone/App_Data/Judge/nodgd_akioi_P12519_CEOI2025_D2T3.txt";
#endif
char buf[1 << 20];

const int MAX_T = 100 + 5;
const int MAX_N = 10000 + 5;
const int MAX_Q = 800000 + 5;

int T;
struct Graph {
    int n, m, t;
    vector<pair<int,int>> nei[MAX_N];
} graph[MAX_T];
int Q, qry[MAX_Q];

int main() {
    fsave = fopen(SAVE, "r");
    if (fscanf(fsave, "%s", buf) != 1 || strcmp(buf, "error") == 0) return 0;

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

    // 生成用户输入
    printf("travel %d\n", Q);
    for (int i = 1; i <= Q; i ++) {
        auto &g = graph[qry[i] >> 16];
        int u = qry[i] & 0xffff, deg = g.nei[u].size();
        printf("%d %d %d\n", g.n, u, deg);
        random_shuffle(g.nei[u].begin(), g.nei[u].end());
        for (int j = 0; j < deg; j ++) {
            printf("%d %d\n", g.nei[u][j].first, g.nei[u][j].second);
        }
    }
    return 0;
}