#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>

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

const int MAX_N = 100000 + 15;
typedef long double f80;

int T, N, K;
f80 v[MAX_N], m[MAX_N];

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
            v[i] = read_int();
        }
        for (int i = 1; i <= N; i ++) {
            m[i] = read_int();
        }

        K = -1;
        if (fscanf(fout, "%d\n", &K) != 1 || K < 0 || K > 2) {
            quitf(0, "read K error");
        }
        for (int i = 1; i <= K; i ++) {
            int j = -1;
            double p = -1;
            if (fscanf(fout, "%d %lf\n", &j, &p) != 2 ||
                j < 1 || j > N || p < 0 || p > 1) {
                quitf(0, "read j and p error");
            }
            N ++;
            v[N] = (1 - p) * v[j];
            m[N] = (1 - p) * m[j];
            v[j] *= p;
            m[j] *= p;
        }

        if (fscanf(fout, "%[^\n]\n", buf) != 1) {
            quitf(0, "read 01 sequence error");
        }
        int len = strlen(buf);
        if (len < N * 2 - 1 || len > N * 2) {
            quitf(0, "read 01 sequence error");
        }
        f80 sv[2] = {}, sm[2] = {}, eps = 0;
        for (int i = 1; i <= N; i ++) {
            int j = buf[i * 2 - 2] - '0';
            sv[j] += v[i];
            sm[j] += m[i];
        }
        eps += abs(sv[0] - sv[1]) / (sv[0] + sv[1]);
        eps += abs(sm[0] - sm[1]) / (sm[0] + sm[1]);
        printf("eps=%.20lf\n", (double)eps);
        if (eps > 1e-6) {
            quitf(0, "wrong answer, eps > 1e-6");
        }
    }
    if (fscanf(fout, "%s", buf) != -1) {
        quitf(0, "extra output");
    }
    quitf(1, "ok");
    return 0;
}