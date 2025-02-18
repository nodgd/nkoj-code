#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void quitf(int sco, const char* rep) {
    printf("%d\n", sco);
    printf("%s\n", rep);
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

const int MAX_N = 100000 + 5;
const int MAX_M = 200000 + 5;

int T, N, M, K;
struct Edge {
    int x, y, c;
} e[MAX_M];
int c[MAX_N], f[MAX_N][2];

namespace std_by_nodgd {
    int enext[MAX_M], elast[MAX_N];
    int ind[MAX_N], q[MAX_N], qh, qt;
    int solve() {
        for (int i = 1; i <= N; i ++) {
            ind[i] = elast[i] = 0;
        }
        for (int i = 1; i <= M; i ++) {
            int &x = e[i].x, &y = e[i].y, _;
            if (c[x] == c[y]) {
                if (c[x] != e[i].c) return 0;
            } else {
                if (c[x] != e[i].c) {
                    _ = x, x = y, y = _;
                }
                enext[i] = elast[x], elast[x] = i;
                ind[y] ++;
            }
        }
        qh = qt = 0;
        for (int i = 1; i <= N; i ++) {
            if (!ind[i]) {
                q[qt ++] = i;
            }
        }
        while (qh != qt) {
            int u = q[qh ++];
            for (int j = elast[u], v; j; j = enext[j]) {
                if (!-- ind[v = e[j].y]) {
                    q[qt ++] = v;
                }
            }
        }
        return qh == N;
    }
}

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    T = read_int();
    for (int tid = 1; tid <= T; tid ++) {
        N = read_int(), M = read_int();
        for (int i = 1; i <= M; i ++) {
            e[i].x = read_int();
            e[i].y = read_int();
            e[i].c = read_int();
        }
        for (int i = 1; i <= N; i ++) {
            c[i] = read_int();
        }
        int Ans = std_by_nodgd::solve();
        const char ans_str[2][10] = {"NO", "YES"};
        if (fscanf(fout, "%s", buf) != 1 || strcmp(buf, ans_str[Ans])) {
            printf("tid=%d, Ans=%d, buf=%s\n", tid, Ans, buf);
            quitf(0, "wrong answer, YES/NO");
        }
        if (!Ans) continue;
        if (fscanf(fout, "%d", &K) != 1 || K < 0 || K > 1000000) {
            quitf(0, "invalid output, read K");
        }
        for (int i = 1; i <= N; i ++) {
            f[i][0] = 0, f[i][1] = -1;
        }
        for (int i = 1; i <= K; i ++) {
            int x, c;
            if (fscanf(fout, "%d%d", &x, &c) != 2 ||
                x < 1 || x > N || c < 0 || c > 1) {
                quitf(0, "invalid output, read x,c");
            }
            if (f[x][c] < f[x][c ^ 1]) f[x][c] = i;
        }
        for (int i = 1; i <= N; i ++) {
            if (f[i][c[i]] < f[i][c[i] ^ 1]) {
                quitf(0, "wrong answer, vertex color");
            }
        }
        for (int i = 1; i <= M; i ++) {
            int x = e[i].x, y = e[i].y;
            if (c[x] == c[y]) {
                if (c[x] != e[i].c) {
                    quitf(0, "judge error, edge color");
                }
            } else {// c[x] == e[i].c
                if (f[x][c[x]] > f[y][c[y]] || f[y][c[x]] < 0) {
                    quitf(0, "wrong answer, edge color");
                }
            }
        }
    }
    if (fscanf(fout, "%*s") != -1) {
        quitf(0, "extra output");
    }
    quitf(1, "ok");
    return 0;
}