#include <bits/stdc++.h>

using namespace std;

const int BASE = 1e9;
struct BigInt {
    int x[8];
    BigInt operator + (const BigInt &b) const {
        BigInt c;
        for (int i = 0, ov = 0; i < 8; i ++) {
            c.x[i] = x[i] + b.x[i] + ov;
            ov = c.x[i] / BASE;
            c.x[i] -= ov * BASE;
        }
        return c;
    }
    void print() {
        int i = 7;
        for (; i >= 0 && !x[i]; i --);
        printf("%d", x[i]);
        for (i --; i >= 0; i --) {
            printf("%09d", x[i]);
        }
        printf("\n");
    }
} f[10000005];

int N;
vector<int> n;

int main() {
    for (int x; scanf("%d", &x) == 1; N = N < x ? x : N, n.push_back(x));
    f[0].x[0] = f[1].x[0] = 1;
    for (int i = 2; i <= N; i ++) {
        f[i] = i & 1 ? f[i - 1] : f[i - 1] + f[i >> 1];
    }
    for (int x: n) {
        f[x].print();
    }
    return 0;
}