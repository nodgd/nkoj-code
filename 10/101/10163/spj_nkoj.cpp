#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void quitf(int sco) {
    printf("%d\n", sco);
    exit(0);
}

const int MAX_N = 1000 + 5;
const int MAX_M = 50 + 5;

int N, M;
int elast[MAX_N], dis[MAX_N], val[MAX_N][MAX_M];
struct Edge {
    int y, z, next;
} e[MAX_N << 1];

void dfs(int u, int fa) {
    for (int j = elast[u], v; j; j = e[j].next) {
        if ((v = e[j].y) != fa) {
            dis[v] = dis[u] + e[j].z;
            dfs(v, u);
        }
    }
}

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) quitf(0);
    fscanf(fin, "%d", &N);
    if (fscanf(fout, "%d", &M) != 1 || M < 1 || M > 50) quitf(0);
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            if (fscanf(fout, "%d", &val[i][j]) != 1 || 
                val[i][j] < -1e9 || val[i][j] > 1e9) {
                quitf(0);
            }
        }
    }
    for (int i = 1, j = 1; i < N; i ++) {
        int x, y, z;
        fscanf(fin, "%d%d%d", &x, &y, &z);
        e[j].y = y, e[j].z = z, e[j].next = elast[x], elast[x] = j ++;
        e[j].y = x, e[j].z = z, e[j].next = elast[y], elast[y] = j ++;
    }
    for (int x = 1; x <= N; x ++) {
        dis[x] = 0, dfs(x, 0);
        for (int y = 1; y <= N; y ++) {
            int s = 0, t;
            for (int i = 1; i <= M; i ++) {
                t = val[x][i] - val[y][i];
                t = t > 0 ? t : -t;
                s = s < t ? t : s;
            }
            if (dis[y] != s) quitf(0);
        }
    }
    if (fscanf(fout, "%s", buf) != -1) quitf(0);
    quitf(1);
    return 0;
}