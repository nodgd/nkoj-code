#include <bits/stdc++.h>

using namespace std;

const int P = 998244353;
int a[100000 + 5];

int sn = 0, sm = 0;
void gen(int N, int M, int ty = 1) {
    sn += N;
    sm += M;
    printf("%d %d\n", N, M);
    assert(ty == 0 || ty == 1);
    for (int i = 0; i <= N; i ++) {
        if (i == 0) {
            a[i] = (rand() << 15 | rand()) % (P - 1) + 1;
            a[i] *= ty;
        } else {
            a[i] = (rand() << 15 | rand()) % P;
        }
        printf("%d%c", a[i], i < N ? ' ' : '\n');
    }
    printf("\n");
}

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    freopen("data1.in", "w", stdout);
    gen(100000, 100000);
    gen(100, 10000, 0);
    gen(16384, 16383);
    gen(16383, 16384);
    for (int i = 0; i <= 10; i ++) {
        for (int j = 0; j <= 20; j ++) {
            gen(i, j);
        }
    }
    gen(100000, 1000);
    gen(1000, 100, 0);
    gen(100000, 100000);
    gen(1000, 1000);
    for (int i = 11; i <= 20; i ++) {
        for (int j = 0; j <= 20; j ++) {
            gen(i, j);
        }
    }
    gen(16383, 16383);
    gen(10000, 1000, 0);
    gen(16384, 16384);
    gen(1000, 100000);
    gen(100, 100);
    gen(10000, 10000);
    gen(100000, 100000);
    printf("-1 -1\n");
    fprintf(stderr, "sn=%d, sm=%d\n", sn, sm);
    return 0;
}