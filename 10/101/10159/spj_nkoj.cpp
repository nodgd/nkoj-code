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

const int MAX_N = 2000 + 5;
const int MAX_M = 2000 * 2000 / 6 + 5;

int T, N, M;
int mc, c[MAX_M], p[MAX_N], vis[MAX_N], e[MAX_N][MAX_N];

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }
    T = read_int();
    for (int tid = 1; tid <= T; tid ++) {
        N = read_int(), M = read_int(), mc = 0;
        for (int i = 1; i <= M; i ++) {
            c[i] = read_int();
            mc = mc < c[i] ? c[i] : mc;
            for (int j = 1; j <= c[i]; j ++) {
                p[j] = read_int();
                for (int k = 1; k < j; k ++) {
                    e[p[k]][p[j]] = e[p[j]][p[k]] = i;
                }
            }
        }
        if (mc > N * 2 / 3) {
            if (fscanf(fout, "%d", &p[1]) != 1 || p[1] != -1) {
                sprintf(buf, "[Case %d] wrong answer, expect -1", tid);
                quitf(0, buf);
            }
        } else {
            for (int i = 1; i <= N; i ++) {
                if (fscanf(fout, "%d", &p[i]) != 1 ||
                    p[i] < 1 || p[i] > N || vis[p[i]] == tid) {
                    sprintf(buf, "[Case %d] wrong answer, invalid output id=%d", tid, p[i]);
                    quitf(0, buf);
                }
                vis[p[i]] = tid;
            }
            p[0] = p[N], p[N + 1] = p[1];
            for (int i = 1; i <= N; i ++) {
                int x = e[p[i]][p[i - 1]], y = e[p[i]][p[i + 1]];
                if (x && y && x == y) {
                    sprintf(buf, "[Case %d] wrong answer, id=%d,%d,%d, group=%d", tid, p[i - 1], p[i], p[i + 1], x);
                    quitf(0, buf);
                }
            }
        }
        for (int i = 1; i <= N; i ++) {
            for (int j = 1; j <= N; j ++) {
                e[i][j] = 0;
            }
        }
    }
    if (fscanf(fout, "%s", buf) != -1) {
        quitf(0, "extra output");
    }
    quitf(1, "ok");
    return 0;
}