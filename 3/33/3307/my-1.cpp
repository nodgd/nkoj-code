#include <bits/stdc++.h>

using namespace std;

const int MAX_LEN = 100 + 5;
const int BASE = 100000000;

struct BigInt {
    int len, x[MAX_LEN];
    BigInt(int v = 0) :len(0) {
        memset(x, 0, sizeof(x));
        for (int i = 1; v; len = i ++) {
            x[i] = v % BASE;
            v /= BASE;
        }
    }
    void print(const char* suf) {
        printf("%d", x[len]);
        for (int i = len - 1; i >= 1; i --) {
            printf("%08d", x[i]);
        }
        printf("%s", suf);
    }
};
BigInt operator + (const BigInt &a, const BigInt &b) {
    BigInt c;
    for (int i = 1, ov = 0; i <= a.len || i <= b.len || ov; c.len = i ++) {
        ov += a.x[i] + b.x[i];
        c.x[i] = ov % BASE;
        ov /= BASE;
    }
    return c;
}

const int MAX_N = 300 + 5;

int N, M, K;
int op[MAX_N];
BigInt f[2][6][MAX_N], t;

int main() {
    scanf("%d%d%d", &N, &M, &K);
    for (int i = 1, t, x; i <= M; i ++) {
        scanf("%d%d", &t, &x);
        op[x] = 2 - t;
    }
    f[1][0][1] = BigInt(1);
    for (int i = 2; i <= N; i ++) {
        for (int k = 0; k <= K; k ++) {
            if (op[i - 1] == 0) {           //x[i - 1] != x[i]
                t = BigInt(0);
                for (int j = 1; j < i; j ++) {
                    t = t + f[~i & 1][k][j];
                }
                for (int j = 1; j <= i; j ++) {
                    f[i & 1][k][j] = t;
                }
            } else if (op[i - 1] == 2) {    //x[i - 1] < x[i]
                t = BigInt(0);
                for (int j = 1; j <= i; j ++) {
                    f[i & 1][k][j] = t;
                    t = t + f[~i & 1][k][j];
                }
                if (k) {
                    t = BigInt(0);
                    for (int j = i; j >= 1; j --) {
                        t = t + f[~i & 1][k - 1][j];
                        f[i & 1][k][j] = f[i & 1][k][j] + t;
                    }
                }
            } else {                        //x[i - 1] > x[i]
                t = BigInt(0);
                for (int j = i; j >= 1; j --) {
                    t = t + f[~i & 1][k][j];
                    f[i & 1][k][j] = t;
                }
                if (k) {
                    t = BigInt(0);
                    for (int j = 1; j <= i; j ++) {
                        f[i & 1][k][j] = f[i & 1][k][j] + t;
                        t = t + f[~i & 1][k - 1][j];
                    }
                }
            }
        }
    }
    t = BigInt(0);
    for (int k = 0; k <= K; k ++) {
        for (int j = 1; j <= N; j ++) {
            t = t + f[N & 1][k][j];
        }
    }
    t.print("\n");
    return 0;
}