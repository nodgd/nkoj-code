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

const int MAX_N = 1 << 20 | 5;

int N, fath[MAX_N];
int ey[MAX_N << 1], enext[MAX_N << 1], elast[MAX_N];

void dfs(int u, int fa) {
    fath[u] = fa;
    for (int j = elast[u]; j; j = enext[j]) {
        if (ey[j] != fa) {
            dfs(ey[j], u);
        }
    }
}

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    N = read_int();
    if (fscanf(fout, "%s", buf) != 1 || strcmp(buf, "YES")) {
        quitf(0, "expect YES");
    }
    int X, Y, Z;
    if (fscanf(fout, "%d%d%d", &X, &Y, &Z) != 3 || 
        X < 1 || X > N || Y < 1 || Y > N || Z < 1 || Z > N ||
        X == Y || Y == Z || X == Z || X + Z != Y * 2) {
        quitf(0, "expect X, Y, Z in range [1, N]");
    }
    if (fscanf(fout, "%s", buf) != -1) {
        quitf(0, "expect end of output file");
    }

    for (int i = 1, j = 1; i < N; i ++) {
        int x = read_int(), y = read_int();
        ey[j] = y, enext[j] = elast[x], elast[x] = j ++;
        ey[j] = x, enext[j] = elast[y], elast[y] = j ++;
    }
    dfs(X, 0);
    for (; Z != Y && Z != X; Z = fath[Z]);
    if (Z != Y) quitf(0, "wrong answer");
    quitf(1, "ok");
    return 0;
}