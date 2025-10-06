#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void quitf(int sco, const char* rep) {
    printf("%d\n", sco);
    // printf("%s\n", rep);
    exit(0);
}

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

const int MAX_N = 1000000 + 5;

int N, p[MAX_N];
int ey[MAX_N << 1], enext[MAX_N << 1], elast[MAX_N];
int q[MAX_N], qh, qt, fa[MAX_N];
int f[MAX_N][2], g[MAX_N][2];

inline void upd(int a[2], int b[2], int c) {
    if (a[0] < b[0] + c) {
        a[0] = b[0] + c, a[1] = b[1];
    } else if (a[0] == b[0] + c) {
        a[1] = -1;
    }
}

bool solve() {
    // 有解返回true
    return true;
}

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    N = read_int();
    for (int i = 1; i <= N; i ++) {
        p[i] = read_int();
    }

    if (!solve()) {
        if (fscanf(fout, "%s", buf) != 1 || strcmp(buf, "Impossible")) {
            quitf(0, "wrong answer, expect 'Impossible'");
        }
        if (fscanf(fout, "%*s") != -1) {
            quitf(0, "extra output");
        }
    } else {
        if (fscanf(fout, "%s", buf) != 1 || strcmp(buf, "Possible")) {
            quitf(0, "wrong answer, expect 'Possible'");
        }
        for (int i = 1, j = 2, x, y; i < N; i ++) {
            if (fscanf(fout, "%d%d", &x, &y) != 2 || 
                x < 1 || x > N || y < 1 || y > N || x == y) {
                quitf(0, "invalid output, read x,y");
            }
            ey[j] = y, enext[j] = elast[x], elast[x] = j, j ++;
            ey[j] = x, enext[j] = elast[y], elast[y] = j, j ++;
        }
        if (fscanf(fout, "%*s") != -1) {
            quitf(0, "extra output");
        }

        // 先BFS，在按拓扑序进行非递归的换根DP
        for (q[qh = fa[1] = 1] = 1, qt = 2; qh != qt; ) {
            for (int u = q[qh ++], j = elast[u]; j; j = enext[j]) {
                if (!fa[ey[j]]) fa[q[qt ++] = ey[j]] = u;
            }
        }
        if (qt != N + 1) quitf(0, "wrong answer, not tree");
        for (int i = 1; i <= N; i ++) f[i][1] = g[i][1] = i;
        for (int i = N; i >= 2; i --) upd(f[fa[q[i]]], f[q[i]], 1);
        for (int il = 2, ir = 2; il <= N; il = ir) {
            int u = fa[q[il]], v, t[2] = {g[u][0] + 1, g[u][1]};
            for (; ir <= N && fa[q[ir]] == u; ir ++);
            for (int i = il; i < ir; i ++) upd(g[q[i]], t, 0), upd(t, f[q[i]], 2);
            t[0] = -233, t[1] = 0;
            for (int i = ir - 1; i >= il; i --) upd(g[q[i]], t, 0), upd(t, f[q[i]], 2);
        }
        for (int i = 1; i <= N; i ++) {
            if (g[i][0]) upd(f[i], g[i], 0);
            if (f[i][1] != p[i]) quitf(0, "wrong answer");
        }
    }
    quitf(1, "ok");
    return 0;
}