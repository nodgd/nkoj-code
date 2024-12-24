#include <bits/stdc++.h>

using namespace std;

mt19937_64 Rand(11921);
int pid;
char fn[1000];

typedef long long i64;
int exgcd(int a, int b, int &x, int &y) {
    if (!b) {
        x = 1, y = 0;
        return a;
    } else {
        int c = exgcd(b, a % b, y, x);
        y -= a / b * x;
        return c;
    }
}
i64 solve(int X, int Y, int P, int Q) {
    int A, B, a, b, c, x, y;
    A = P + Q, B = X + Y + X + Y;
    c = exgcd(A, B, x, y);
    a = A / c, b = B / c, y = -y;
    if (x < 0 || y < 0) x += b, y += a;

    // [1] x * A - y * b = c
    // [2] b * A - a * B = 0
    // [?] k * A - m * B = t - s
    // s \in [P, P + Q)
    // t \in [X, X + Y)
    long long ans = LONG_LONG_MAX;
    // Case 1: s = P
    i64 s = P, t = X - X % c + P % c, k;
    t += t < X ? c : 0;
    k = (t - P) / c * x % b;
    k += k < 0 ? b : 0;
    for (; t < X + Y; t += c) {
        ans = min(ans, k * A + P);
        k += x, k -= k >= b ? b : 0;
    }
    // Case 2: t = X
    s = P - P % c + X % c;
    s += s < P ? c : 0;
    k = (X - s) / c * x % b;
    k += k < 0 ? b : 0;
    for (; s < P + Q; s += c) {
        ans = min(ans, k * A + s);
        k -= x, k += k < 0 ? b : 0;
    }
    if (ans == LONG_LONG_MAX) ans = -1;
    return ans;
}

void gen_one(int N) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    int T =  10;
    int M = 1e9;
    int st = 2;
    fprintf(f, "%d\n", T);
    for (int i = 1; i <= T; i ++) {
        int X, Y, P, Q, t, ty;
        do {
            if (pid & 1) {
                do {
                    X = Rand() % M + 1;
                    Y = Rand() % N + 1;
                    P = Rand() % M + 1;
                    Q = Rand() % N + 1;
                    t = __gcd(X + Y << 1, P + Q);
                    if (pid == 9 && t == 1) break;
                    if (pid == 9) t = 1e9;
                } while (t > 50 || t < 20 / (i * i));
            } else {
                int t = Rand() % (M / 6) + 1;
                int pmax = (M + N) / t;
                int xmax = (M + N << 1) / t;
                P = 0, X = 0;
                for (int j = 1; j <= 3; j ++) {
                    Q = Rand() % pmax + 1;
                    do {
                        Y = Rand() % xmax + 1;
                    } while (Y * t & 1);
                    P = max(P, Q * t);
                    X = max(X, Y * t >> 1);
                }
                while (1) {
                    Q = Rand() % N + 1;
                    if (P - Q < 1 || P - Q > M) continue;
                    Y = Rand() % N + 1;
                    if (X - Y < 1 || X - Y > M) continue;
                    P -= Q, X -= Y;
                    break;
                }
            }
            ty = solve(X, Y, P, Q) == -1;
        } while (st < ty);
        st -= ty;
        printf("%d,", __gcd(X + Y << 1, P + Q));
        fprintf(f, "%d %d %d %d\n", X, Y, P, Q);
    }
    printf("\n");
    fclose(f);
    sprintf(fn, "my-1.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(10);
    gen_one(10);
    gen_one(500);
    gen_one(500);
    gen_one(1e5);
    gen_one(1e5);
    gen_one(5e6);
    gen_one(5e6);
    gen_one(2e7);
    gen_one(2e7);
}