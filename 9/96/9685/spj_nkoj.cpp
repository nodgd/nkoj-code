#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace std;

const int BUFFER_SIZE = 1 << 20;
FILE *fin, *fout;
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

int N;
int b[25][25];
int p[1 << 20 | 5];
char vis[1 << 20 | 5];
int a[1 << 20 | 5][25];

void judge_exit(int sco, const char* rep) {
    printf("%d\n", sco);
    // printf("%s\n", rep);
    exit(0);
}

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) judge_exit(0, "file error");

    N = read_int();
    for (int i = 0; i < 1 << N; i ++) {
        if (fscanf(fout, "%d", &p[i]) != 1) judge_exit(0, "p[i] read error");
        if (p[i] < 0 || p[i] >= 1 << N || vis[p[i]]) judge_exit(0, "p[i] range error");
        vis[p[i]] = 1;
    }
    if (fscanf(fout, "%s", vis) != -1) judge_exit(0, "extra output");
    fclose(fout);
    for (int i = 0; i < 1 << N; i ++) {
        for (int j = 0, k = p[i]; j < N; j ++) {
            a[k][j] = read_int();
        }
    }
    fclose(fin);

    for (int i = 1; i < 1 << N; i ++) {
        for (int j = 0; j < N; j ++) {
            a[i][j] -= a[0][j];
        }
    }
    long long la = -1, t;
    for (int k = 0; k < N; k ++) {
        t = 0;
        for (int j = 0, i = 1 << k; j < N; j ++) {
            b[k][j] = a[i][j];
            t += 1ll * b[k][j] * b[k][j];
        }
        la = la == -1 ? t : la;
        if (la != t) judge_exit(0, "len error");
    }
    for (int k1 = 0; k1 < N; k1 ++) {
        for (int k2 = k1 + 1; k2 < N; k2 ++) {
            t = 0;
            for (int j = 0; j < N; j ++) {
                t += 1ll * b[k1][j] * b[k2][j];
            }
            if (t) judge_exit(0, "dot error");
        }
    }
    for (int i = 1; i < 1 << N; i ++) {
        for (int k = 0; k < N; k ++) {
            if (i >> k & 1) {
                for (int j = 0; j < N; j ++) {
                    a[i][j] -= b[k][j];
                }
            }
        }
        for (int j = 0; j < N; j ++) {
            if (a[i][j]) judge_exit(0, "val error");
        }
    }
    judge_exit(1, "ok");
    return 0;
}