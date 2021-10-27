#include <bits/stdc++.h>

using namespace std;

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
inline void write_int(int x) {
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

const int MAX_N = 100 + 5;

int N, a[MAX_N][MAX_N], b[MAX_N][MAX_N], K;

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            scanf("%d", &a[i][j]);
        }
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            scanf("%d", &b[i][j]);
            K += abs(a[i][j] - b[i][j]);
        }
    }
    write_int(K), write_char('\n');
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            int d = abs(a[i][j] - b[i][j]);
            char c = a[i][j] > b[i][j] ? '+' : '-';
            for (; d --; ) {
                write_int(i), write_char(' ');
                write_int(j), write_char(' ');
                write_char(c), write_char('\n');
            }
        }
    }
    write_flush();
    return 0;
}