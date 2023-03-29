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

typedef long long i64;
const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, fin), rp = rb, *rp ++) : *rp ++;
}
inline i64 read_int() {
    i64 x = 0;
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

const int MAX_N = 2000000 + 5;

int N;
i64 Lim;
int x[MAX_N], y[MAX_N], z[MAX_N], p[MAX_N];
char vis[MAX_N];

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    if (fscanf(fout, "%s", buf) != 1 || strcmp(buf, "TWE")) {
        quitf(0, "wrong answer, line 1");
    }
    N = read_int(), Lim = read_int();
    for (int i = 1; i <= N; i ++) {
        if (fscanf(fout, "%d", &p[i]) != 1 || 
            p[i] < 1 || p[i] > N || vis[p[i]]) {
            quitf(0, "invalid output, line 2");
        }
        vis[p[i]] = 1;
    }
    if (fscanf(fout, "%s", buf) != -1) {
        quitf(0, "extra output");
    }
    for (int i = 1; i <= N; i ++) {
        x[i] = read_int(), y[i] = read_int(), z[i] = read_int();
    }
    long long d = 0;
    for (int i = 2; i <= N; i ++) {
        int j = p[i - 1], k = p[i];
        d += abs(x[j] - x[k]) + abs(y[j] - y[k]) + abs(z[j] - z[k]);
        if (d > Lim) break;
    }
    if (d > Lim) {
        quitf(0, "wrong answer, d > Lim");
    }
    quitf(1, "ok");
    return 0;
}