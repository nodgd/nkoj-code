#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace std;

FILE *fin, *fout;
char buf[1 << 25];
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

const int MAX_N = 300000 + 5;

int T, N, M;
int c[MAX_N], f[MAX_N];
int get_f(int i) {
    return f[i] == i ? i : f[i] = get_f(f[i]);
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
        if (fscanf(fout, "%s", buf + 1) != 1) {
            quitf(0, "read string failed");
        }
        if (strlen(buf + 1) != N) {
            quitf(0, "wrong answer, string length");
        }
        int vc[5] = {}, es = 0, ek = 0;
        for (int i = 1; i <= N; i ++) {
            c[i] = buf[i] == 'R' ? 1 : 
                   buf[i] == 'G' ? 2 : 
                   buf[i] == 'B' ? 3 : 
                   0;
            if (!c[i]) {
                quitf(0, "wrong answer, not RGB string");
            }
            vc[c[i]] ++;
            f[i] = i;
        }
        for (int i = 1, x, y; i <= M; i ++) {
            x = read_int(), y = read_int();
            if (c[x] != c[y]) {
                x = get_f(x), y = get_f(y);
                f[x] = y, ek += x != y;
            } else {
                es |= 1 << c[x];
            }
        }
        if (ek != N - 1) {
            quitf(0, "wrong answer, black edges are not connected");
        }
        if (vc[1] == vc[2] && vc[1] == vc[3]) continue;
        if (vc[1] >= vc[2] && vc[1] >= vc[3] && (~es >> 1 & 1)) continue;
        if (vc[2] >= vc[1] && vc[2] >= vc[3] && (~es >> 2 & 1)) continue;
        if (vc[3] >= vc[1] && vc[3] >= vc[2] && (~es >> 3 & 1)) continue;
        quitf(0, "wrong answer, neight [1] nor [2]");
    }
    if (fscanf(fout, "%*s") != -1) {
        quitf(0, "extra output");
    }
    quitf(1, "ok");
    return 0;
}