#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000 + 5;

int K, N, n;
char m[MAX_N][MAX_N];

int main() {
    scanf("%d", &K);
    auto edge = [] (int i, int j) {
        if (i != j) m[i][j] = m[j][i] = 'Y';
    };
    edge(1, 3), edge(1, 4), n = 4;
    for (int i = 0; 1 << (i + 1) <= K; i ++) {
        int j = i * 2 + 3;
        edge(j, j + 2), edge(j + 1, j + 2);
        edge(j, j + 3), edge(j + 1, j + 3);
        n = max(n, j + 3);
    }
    N = n;
    for (int i = 0; 1 << i <= K; i ++) {
        N ++;
        if (i) edge(N - 1, N);
        if (K >> i & 1) edge(i * 2 + 3, N);
    }
    edge(N, 2);
    printf("%d\n", N);
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            if (!m[i][j]) m[i][j] = 'N';
        }
        printf("%s\n", m[i] + 1);
    }
    return 0;
}