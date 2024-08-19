#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>
#include <vector>
#include <map>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void quitf(int sco, const char* rep) {
    printf("%d\n", sco);
    // printf("%s\n", rep);
    exit(0);
}

const int MAX_N = 1050 + 5;
const int PC = 12, PR[PC] = {
    1000000007,1000000009,1000000021,1000000033,
    1000000087,1000000093,1000000097,1000000103,
    1000000123,1000000181,1000000207,1000000223,
};

int K, Q, X, Y;
int N;
struct Grid {
    int x, y, i;
    int l, u, f[PC];
    bool operator < (const Grid &t) const {
        return x < t.x || x == t.x && y < t.y;
    }
} g[MAX_N];
int gi[MAX_N];

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    fscanf(fin, "%d%d%d%d", &K, &Q, &X, &Y);
    if (fscanf(fout, "%d", &N) != 1) {
        quitf(0, "read n failed");
    }
    if (N < 1 || N > X) {
        quitf(0, "n out of range [1, X]");
    }

    // 把标记的格子读进来
    for (int i = 1; i <= N; i ++) {
        int x, y;
        if (fscanf(fout, "%d%d", &x, &y) != 2) {
            quitf(0, "Grid: read x,y failed");
        }
        if (x < 1 || x > N || y < 1 || y > N) {
            quitf(0, "Grid: x,y out of range [1, n]");
        }
        g[i].x = x;
        g[i].y = y;
        g[i].i = i;
    }

    // 排序之后对每个模数DP
    sort(g + 1, g + 1 + N);
    if (g[1].x != 1 || g[1].y != 1) {
        quitf(0, "Grid: (1,1) not marked");
    }
    for (int i = 2, j = 1; i <= N; i ++) {
        gi[g[i].i] = i;
        if (g[i - 1].x == g[i].x && g[i - 1].y == g[i].y - 1) g[i].l = i - 1;
        for (; g[j].x < g[i].x - 1 || g[j].x == g[i].x - 1 && g[j].y < g[i].y; j ++);
        if (g[j].x == g[i].x - 1 && g[j].y == g[i].y) g[i].u = j;
    }
    for (int k = 0; k < PC; k ++) {
        int P = PR[k];
        g[1].f[k] = 1;
        for (int i = 2; i <= N; i ++) {
            if (g[i].l) g[i].f[k] += g[g[i].l].f[k];
            if (g[i].u) g[i].f[k] += g[g[i].u].f[k];
            g[i].f[k] -= g[i].f[k] >= P ? P : 0;
        }
    }

    // 检查每次询问
    for (int j = 1; j <= Q; j ++) {
        // 检查01串的合法性
        if (fscanf(fout, "%s", buf + 1) != 1) {
            sprintf(buf, "Answer %d: read 01 string failed", j);
            quitf(0, buf);
        }
        if (strlen(buf + 1) != N) {
            sprintf(buf, "Answer %d: invalid, string.length != n", j);
            quitf(0, buf);
        }
        int cnt = 0;
        for (int i = 1; i <= N; i ++) {
            if (buf[i] < '0' || buf[i] > '1') {
                sprintf(buf, "Answer %d: something is neither '0' nor '1'", j);
                quitf(0, buf);
            }
            cnt += buf[i] == '1';
        }
        if (cnt > Y) {
            sprintf(buf, "Answer %d: invalid, string.count('1') > Y", j);
            quitf(0, buf);
        }

        // 计算这些格子的方案数之和
        int f[PC] = {}, ff[PC] = {};
        for (int ii = 1; ii <= N; ii ++) {
            if (buf[ii] == '0') continue;
            int i = gi[ii];
            for (int k = 0; k < PC; k ++) {
                f[k] += g[i].f[k];
                f[k] -= f[k] >= PR[k] ? PR[k] : 0;
            }
        }

        // 枚举模数，检查方案数是否符合要求
        fscanf(fin, "%s", buf);
        for (int i = 0; buf[i]; i ++) {
            for (int k = 0; k < PC; k ++) {
                ff[k] = (ff[k] * 10ll + (buf[i] - '0')) % PR[k];
            }
        }
        for (int k = 0; k < PC; k ++) {
            if (ff[k] != f[k]) {
                sprintf(buf, "Answer %d: wrong answer", j);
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