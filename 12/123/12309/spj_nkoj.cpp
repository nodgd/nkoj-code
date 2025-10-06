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

const int MAX_N = 500000 + 5;

int T, N, K;

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    T = read_int();
    for (int tid = 1; tid <= T; tid ++) {
        int xl, xr, yl, yr, zl, zr, x, y, z, c = 0;
        if (fscanf(fout, "%d%d%d%d%d%d", &xl, &yl, &zl, &xr, &yr, &zr) != 6 ||
            0 > xl || xl > xr || xr > 1e9 ||
            0 > yl || yl > yr || yr > 1e9 ||
            0 > zl || zl > zr || zr > 1e9) {
            quitf(0, "read failed, expect 6 integers in [0,1e9]");
        }

        N = read_int(), K = read_int();
        for (int i = 1; i <= N; i ++) {
            x = read_int(), y = read_int(), z = read_int();
            c += xl <= x && x <= xr && yl <= y && y <= yr && zl <= z && z <= zr;
        }
        if (c < K || c > (K * 3 + 1 >> 1)) {
            quitf(0, "wrong answer, cnt<K||cnt>ceil(1.5*K)");
        }
    }
    if (fscanf(fout, "%*s", buf) != -1) {
        quitf(0, "extra output");
    }
    quitf(1, "ok");
    return 0;    
}