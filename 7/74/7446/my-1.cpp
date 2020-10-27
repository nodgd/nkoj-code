#include <cstdio>

using namespace std;

const int LEN = 25;
const int MOD = 100000000;

struct BigInt {
    int x[25];
    BigInt(int x_ = 0) {
        for (int i = 0; i < 25; i ++) {
            x[i] = x_ % MOD;
            x_ /= MOD;
        }
    }
    void print() {
        int i = LEN - 1;
        for (; i >= 0 && !x[i]; i --);
        if (i < 0) {
            printf("0");
        } else {
            printf("%d", x[i]);
        }
        for (i --; i >= 0; i --) {
            printf("%08d", x[i]);
        }
    }
    BigInt operator + (const BigInt &b) const {
        BigInt c;
        for (int i = 0, ov = 0; i < LEN; i ++) {
            ov += x[i] + b.x[i];
            c.x[i] = ov % MOD;
            ov /= MOD;
        }
        return c;
    }
};

int N, K, N2;
BigInt b[10];

int main() {
    scanf("%d%d", &N, &K);
    for (N2 = 1; N2 < N; N2 <<= 1);
    for (K = 0; 1 << K < N2; K ++);
    BigInt x(1);
    for (int i = 0; i < N2; i ++) {
        for (int j = 0; 1 << j < N2; j ++) {
            if ((i & (1 << j + 1) - 1) < 1 << j) {
                b[j] = b[j] + x;
            }
        }
        x = x + x;
    }
    printf("%d\n", K);
    for (int j = 0; 1 << j < N2; j ++) {
        printf("A=((A&");
        b[j].print();
        printf(")+((A>>%d)&", 1 << j);
        b[j].print();
        printf("))\n");
    }
    return 0;
}