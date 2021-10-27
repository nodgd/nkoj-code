#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000000 + 5;

int N, A, W;
int a[MAX_N];

int main() {
    srand(time(0));
    for (int i = 1; i <= 1e9; i += rand());
    
    N = 100000;
    int L = 6;
    int K = N / L + (rand() << 15 | rand()) % (N / (L - 1) - N / L);
    W = 1e9;
    A = W / L;
    int B = sqrt(A);
    printf("expect: K=%d\n", K);
    
    W = -1;
    for (int i = 0; i * K + 1 <= N; i ++) {
        int l = i * K + 1, r = min(N, (i + 1) * K);
        int d = (rand() << 15 | rand()) % (A / 2 - B) + A / 2 + 1;
        int u = d + B;
        for (int j = l; j <= r; j ++) {
            a[j] = (rand() << 15 | rand()) % (u - d + 1) + d;
        }
        for (int j = 0; j < i * 5; j ++) {
            if (rand() % 3 == 0) {
                a[l + j] = (rand() << 15 | rand()) % B + 1;
            }
            if (rand() % 3 == 0) {
                a[r - j] = (rand() << 15 | rand()) % B + 1;
            }
        }
        W += u + 1;
    }
    W += (rand() << 15 | rand()) % (B * 4 + 1);

    freopen("datax.in", "w", stdout);
    printf("%d %d\n", N, W);
    for (int i = 1; i <= N; i ++) {
        printf("%d%c", a[i], i < N ? ' ' : '\n');
    }
    return 0;
}