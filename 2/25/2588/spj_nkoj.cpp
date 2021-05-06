#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace std;

FILE *fio;
const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb, reof = 0, rnull = 0;
inline char read_char() {
    if (reof) return -1;
    if (rp == rt) rt = rb + fread(rp = rb, 1, BUFFER_SIZE, fio);
    if (rp == rt) return reof = -1;
    return *rp ++;
}
inline int read_int() {
    int x = 0;
    char ch = 0, flag = 0;
    for (; (ch = read_char()) != -1 && ch != '-' && (ch < '0' || ch > '9'); );
    if (ch == '-') flag = 1, ch = read_char();
    if (ch == -1) return rnull = -1;
    for (x = 0; ch >= '0' && ch <= '9'; ch = read_char()) x = x * 10 + (ch - '0');
    return flag ? -x : x;
}
inline int read_string(char* s) {
    char* s0 = s, ch;
    for (; (ch = read_char()) > ' '; *s ++ = ch);
    return s - s0 == 0 ? rnull = -1 : s - s0;
}

const int MAX_N = 2000 + 5;

int N, maxM;
int M, p[MAX_N << 1], vis[MAX_N];
char e[MAX_N][MAX_N];
char buf[1 << 20];

void judge_exit(double sco, const char* rep) {
    printf("%.10lf\n", sco);
    printf("%s\n", rep);
    exit(0);
}

int main() {
    fio = fopen("input.txt", "r");
    N = read_int();
    for (int i = 2; i <= N; i ++) {
        read_string(e[i] + 1);
        for (int j = 1; j < i; j ++) {
            e[j][i] = e[i][j];
        }
    }
    fclose(fio);

    fio = fopen("output.txt", "r"), reof = rnull = 0;
    for (int i = 1; i <= N; i ++) {
        M = read_int();
        if (rnull) judge_exit(0, "format error");
        if (M < N || M > N + N) judge_exit(0, "M out of range");
        for (int j = 1; j <= M; j ++) {
            p[j] = read_int();
            if (rnull) judge_exit(0, "format error");
            if (p[j] < 1 || p[j] > N) judge_exit(0, "vertex id out of range");
            if (j == 1 && p[j] != i) judge_exit(0, "start vertex error");
            if (j > 1 && p[j] == p[j - 1]) judge_exit(0, "self loop error");
            vis[p[j]] = i;
        }
        for (int j = 1; j <= N; j ++) {
            if (vis[j] != i) judge_exit(0, "some vertexs was not visited");
        }
        int clast = e[p[1]][p[2]], cflag = 0;
        for (int j = 2; j < M; j ++) {
            int c = e[p[j]][p[j + 1]];
            cflag += c != clast;
            clast = c;
        }
        if (cflag > 1) judge_exit(0, "path color error");
        maxM = maxM < M ? M : maxM;
    }
    if (read_string(buf) > 0) judge_exit(0, "extra output");
    if (maxM == N) judge_exit(1, "ok");
    int sco = 32 + 32 * (2 * N - maxM) / (N - 1);
    sprintf(buf, "not best answer: N=%d, maxM=%d\n", N, maxM);
    judge_exit(sco * 0.01, buf);
    return 0;
}