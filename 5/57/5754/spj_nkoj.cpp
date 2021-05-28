#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace std;

const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, stdin), rp = rb, *rp ++) : *rp ++;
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

const int MAX_N = 10000 + 5;
const int MAX_M = 100000 + 5;

int T, N, M, ex[MAX_M], ey[MAX_M];
int A, a[MAX_N], B, b[MAX_N], c[MAX_N], d[MAX_N];

int main() {
    freopen("input.txt", "r", stdin);
    FILE *fout = fopen("output.txt", "r");
    T = read_int();
    for (; T --; ) {
        N = read_int(), M = read_int();
        for (int i = 1; i <= M; i ++) {
            ex[i] = read_int(), ey[i] = read_int();
        }
        if (fscanf(fout, "%d", &A) != 1 || A < 0 || A > N) puts("0"), exit(0);
        for (int i = 1; i <= A; i ++) {
            if (fscanf(fout, "%d", &a[i]) != 1 || a[i] < 1 || a[i] > N) puts("0"), exit(0);
            if (c[a[i]] ++) puts("0"), exit(0);
        }
        for (int i = 1; i <= M; i ++) d[ex[i]] += c[ey[i]], d[ey[i]] += c[ex[i]];
        int p = 1e9;
        for (int i = 1; i <= A; i ++) p = p > d[a[i]] ? d[a[i]] : p;
        for (int i = 1; i <= N; i ++) c[i] = d[i] = 0;
        if (fscanf(fout, "%d", &B) != 1 || B < 0 || B > N) puts("0"), exit(0);
        for (int i = 1; i <= B; i ++) {
            if (fscanf(fout, "%d", &b[i]) != 1 || b[i] < 1 || b[i] > N) puts("0"), exit(0);
            if (c[b[i]] ++) puts("0"), exit(0);
        }
        for (int i = 1; i <= M; i ++) if (c[ex[i]] && c[ey[i]]) puts("0"), exit(0);
        int q = B;
        for (int i = 1; i <= N; i ++) c[i] = 0;
        if (N / (p + 1) > q || N / (q + 1) > p) puts("0"), exit(0);
    }
    puts("1"), exit(0);
    return 0;
}