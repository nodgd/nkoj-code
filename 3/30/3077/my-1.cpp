#include <bits/stdc++.h>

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

const int MAX_N = 100 + 5;
const int P = 1000000007;

int N, B, W;
int ab[MAX_N][MAX_N];
int aw[MAX_N][MAX_N];
int a[MAX_N][MAX_N];
int fv[MAX_N];

int power_mod(int a, int b) {
    int c = 1;
    for (; b; b >>= 1) {
        c = b & 1 ? 1ll * c * a % P : c;
        a = 1ll * a * a % P;
    }
    return c;
}

int main() {
    N = read_int();
    W = read_int();
    B = read_int();
    for (int i = 1; i <= W; i ++) {
        int x = read_int();
        int y = read_int();
        aw[x][x] ++;
        aw[x][y] --;
        aw[y][x] --;
        aw[y][y] ++;
    }
    for (int i = 1; i <= B; i ++) {
        int x = read_int();
        int y = read_int();
        ab[x][x] ++;
        ab[x][y] --;
        ab[y][x] --;
        ab[y][y] ++;
    }
    for (int v = 1; v <= N; v ++) {
        for (int i = 1; i <= N; i ++) {
            for (int j = 1; j <= N; j ++) {
                a[i][j] = aw[i][j] + ab[i][j] * v;
                a[i][j] += a[i][j] < 0 ? P : 0;
            }
        }
        int res = 1;
        for (int i = 1, k; i < N; i ++) {
            for (k = i; k < N && !a[k][i]; k ++);
            if (k >= N) {
                res = 0;
                break;
            }
            if (k != i) {
                for (int j = N - 1; j >= i; j --) {
                    swap(a[i][j], a[k][j]);
                }
                res = P - res;
            }
            res = 1ll * res * a[i][i] % P;
            int t = power_mod(a[i][i], P - 2);
            for (int j = N - 1; j >= i; j --) {
                a[i][j] = 1ll * a[i][j] * t % P;
            }
            for (k = i + 1; k < N; k ++) {
                if (a[k][i]) {
                    t = P - a[k][i];
                    for (int j = N - 1; j >= i; j --) {
                        a[k][j] = (a[k][j] + 1ll * a[i][j] * t) % P;
                    }
                }
            }
        }
        fv[v] = res;
    }
    for (int i = 1; i <= N; i ++) {
        a[i][1] = 1;
        for (int j = 2; j <= N; j ++) {
            a[i][j] = 1ll * a[i][j - 1] * i % P;
        }
        a[i][N + 1] = fv[i];
    }
    for (int i = 1, k; i <= N; i ++) {
        for (k = i; k <= N && !a[k][i]; k ++);
        if (k > N) {
            continue;
        }
        if (i != k) {
            for (int j = N + 1; j >= i; j --) {
                swap(a[i][j], a[k][j]);
            }
        }
        int t = power_mod(a[i][i], P - 2);
        for (int j = N + 1; j >= i; j --) {
            a[i][j] = 1ll * a[i][j] * t % P;
        }
        for (k = i + 1; k <= N; k ++) {
            if (a[k][i]) {
                t = P - a[k][i];
                for (int j = N + 1; j >= i; j --) {
                    a[k][j] = (a[k][j] + 1ll * a[i][j] * t) % P;
                }
            }
        }
    }
    for (int i = N; i >= 1; i --) {
        int t = P - a[i][N + 1];
        for (int k = i - 1; k >= 1; k --) {
            a[k][N + 1] = (a[k][N + 1] + 1ll * a[k][i] * t) % P;
        }
    }
    for (int i = 1; i <= N; i ++) {
        printf("%d\n", a[i][N + 1]);
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}