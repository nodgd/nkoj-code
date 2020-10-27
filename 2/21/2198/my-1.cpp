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

const int MAX_N = 1000000 + 5;

int N, p[MAX_N];
long long ans;

int main() {
    scanf("%d", &N);
    for (int n = N, m; n >= 1; n = m - n - 2) {
        for (m = 1; m <= n; m <<= 1);
        for (int i = m - 1 - n; i <= n; i ++) {
            p[i] = m - 1 - i;
            ans += i ^ p[i];
        }
    }
    printf("%lld\n", ans);
    for (int i = 0; i <= N; i ++) {
        write_int(p[i]), write_char(i < N ? ' ' : '\n');
    }
    write_flush();
    return 0;
}