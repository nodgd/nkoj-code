#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 400000 + 5;
const int P = 1000000008;

int N, M;
int a[MAX_N], b[MAX_N], c[MAX_N];

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 0; i < N; i ++) {
        scanf("%d", &a[i]);
    }
    for (int j = 0; j < M; j ++) {
        scanf("%d", &b[j]);
    }
    for (int i = 0; i < N; i ++) {
        for (int j = 0; j < M; j ++) {
            c[i + j] = (c[i + j] + 1ll * a[i] * b[j]) % P;
        }
    }
    for (int i = 0; i < N + M - 1; i ++) {
        printf("%d%c", c[i], i < N + M - 2 ? ' ' : '\n');
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}