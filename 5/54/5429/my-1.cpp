#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 200 + 5;

int N, a[MAX_N];
int B, b[MAX_N], C, c[MAX_N];
int e[MAX_N][MAX_N], vis[MAX_N], vis_, lnk[MAX_N];

inline int is_prime(register int x) {
    if (x < 2 || x > 2 && (~x & 1)) {
        return 0;
    }
    for (register int i = 3; i * i <= x; i += 2) {
        if (x % i == 0) {
            return 0;
        }
    }
    return 1;
}
int hungary(int u) {
    for (int v = 1; v <= C; v ++) {
        if (vis[v] != vis_ && e[u][v]) {
            vis[v] = vis_;
            if (!lnk[v] || hungary(lnk[v])) {
                lnk[v] = u;
                return 1;
            }
        }
    }
    return 0;
}

int main() {
    scanf("%d", &N);
    for (int i = 1, x; i <= N; i ++) {
        scanf("%d", &x);
        a[i * 2 - 1] = x;
        a[i * 2] = x + 1;
    }
    N <<= 1;
    sort(a + 1, a + 1 + N);
    for (int i = 1; i <= N; i ++) {
        (a[i] & 1 ? b[B && a[i] == b[B] ? B -- : ++ B] : c[C && a[i] == c[C] ? C -- : ++ C]) = a[i];
    }
    for (int i = 1; i <= B; i ++) {
        for (int j = 1; j <= C; j ++) {
            e[i][j] = is_prime(abs(b[i] - c[j]));
        }
    }
    N = 0;
    for (int i = 1; i <= B; i ++) {
        vis_ = i;
        N += hungary(i);
    }
    // printf("B=%d, C=%d, N=%d\n", B, C, N);
    B -= N, C -= N;
    N += B + C + (B & 1);
    printf("%d\n", N);
    return 0;
}