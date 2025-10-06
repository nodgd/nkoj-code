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

const int MAX_N = 1000 + 5;

int T, N;
int da[MAX_N][MAX_N], db[MAX_N][MAX_N];
int elast[MAX_N], fath[MAX_N];
int fa[MAX_N], fb[MAX_N];
vector<int> ver[MAX_N];
struct Edge {
    int y, next, a, b;
} e[MAX_N << 1];

int get_fath(int i) {
    return fath[i] == i ? i : fath[i] = get_fath(fath[i]);
}
void dfs(int u, int f) {
    ver[u].push_back(u);
    for (int j = elast[u], v; j; j = e[j].next) {
        if ((v = e[j].y) != f) {
            fa[v] = fa[u] + e[j].a;
            fb[v] = fb[u] + e[j].b;
            dfs(v, u);
            for (int x: ver[u]) {
                for (int y: ver[v]) {
                    int ta = fa[x] + fa[y] - fa[u] * 2;
                    int tb = fb[x] + fb[y] - fb[u] * 2;
                    if (ta > tb) swap(ta, tb);
                    if (ta != da[x][y] || tb != db[x][y]) {
                        quitf(0, "wrong answer");
                    }
                }
            }
            for (int y: ver[v]) ver[u].push_back(y);
            vector<int>().swap(ver[v]);
        }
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
        N = read_int();
        for (int i = 1; i <= N; i ++) {
            for (int j = 1; j <= N; j ++) {
                da[i][j] = read_int();
            }
        }
        for (int i = 1; i <= N; i ++) {
            for (int j = 1; j <= N; j ++) {
                db[i][j] = read_int();
                if (da[i][j] > db[i][j]) {
                    swap(da[i][j], db[i][j]);
                }
            }
        }

        for (int i = 1; i <= N; i ++) {
            elast[i] = 0;
            fath[i] = i;
            ver[i].clear();
        }
        for (int i = 1, j = 2; i < N; i ++) {
            int x, y, a, b;
            if (fscanf(fout, "%d%d%d%d", &x, &y, &a, &b) != 4 ||
                x < 1 || x > N || y < 1 || y > N || 
                get_fath(x) == get_fath(y) ||
                a < 0 || a > 1e9 || b < 0 || b > 1e9) {
                quitf(0, "read edge failed");
            }
            fath[get_fath(x)] = get_fath(y);
            e[j] = (Edge){y, elast[x], a, b}, elast[x] = j ++;
            e[j] = (Edge){x, elast[y], a, b}, elast[y] = j ++;
        }

        dfs(1, 0);
    }
    if (fscanf(fout, "%*s") != -1) {
        quitf(0, "extra output");
    }
    quitf(1, "ok");
    return 0;
}