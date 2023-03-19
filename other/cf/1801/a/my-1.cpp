#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
const int BUFFER_SIZE = 1 << 20;
char wb[BUFFER_SIZE], *wp = wb;
inline void write_flush() {
    fwrite(wb, 1, wp - wb, stdout);
    wp = wb;
}
inline void write_char(char c) {
    *wp ++ = c;
    if (wp == wb + BUFFER_SIZE) {
        write_flush();
    }
}
inline void write_int(i64 x) {
    if (x == 0) {
        write_char('0');
    } else if (x < 0) {
        write_char('-');
        x = -x;
    }
    static char b[32], i;
    for (i = 1; x; i ++) {
        b[i] = x % 10 + '0';
        x /= 10;
    }
    for (i --; i; i --) {
        write_char(b[i]);
    }
}

typedef long long i64;
const int MAX_N = 200 + 5;
const int MAX_N2 = 40000 + 5;

mt19937_64 Rand(0xcf1810a);
int T, N, M;
i64 a[MAX_N][MAX_N], b[MAX_N2];

int main() {
    for (scanf("%d", &T); T --; ) {
        scanf("%d%d", &N, &M);
        while (1) {
            int n = 0;
            i64 x = Rand() >> 1;
            for (int i = 1; i <= N; i ++) {
                for (int j = 1; j <= M; j ++) {
                    if (i == 1 || j == 1) {
                        a[i][j] = Rand() >> 32;
                    } else {
                        a[i][j] = x ^ a[i][j - 1] ^ a[i - 1][j] ^ a[i - 1][j - 1];
                    }
                    b[n ++] = a[i][j];
                }
            }
            sort(b, b + n);
            n = unique(b, b + n) - b;
            if (n == N * M) {
                break;
            }
        }
        write_int(N * M), write_char('\n');
        for (int i = 1; i <= N; i ++) {
            for (int j = 1; j <= M; j ++) {
                write_int(a[i][j]), write_char(j < M ? ' ' : '\n');
            }
        }
    }
    write_flush();
    return 0;
}