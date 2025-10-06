#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100 + 5;

int T, N;
int a[MAX_N], b[MAX_N], c[MAX_N];

bool go(int x, int y) {
    if (a[x] == y) return 1;
    if (a[x]) return 0;
    a[x] = y;
    if (go(b[y], c[x])) return 1;
    return a[x] = 0;
}
bool dfs(int i) {
    if (i > N) return 1;
    if (a[i]) dfs(i + 1);
    for (int j = 1; j <= N; j ++) {
        if (go(i, j) && dfs(i + 1)) {
            return 1;
        }
    }
    return 0;
}

int main() {
    for (scanf("%d", &T); T --; ) {
        scanf("%d", &N);
        for (int i = 1; i <= N; i ++) scanf("%d", &b[i]);
        for (int i = 1; i <= N; i ++) scanf("%d", &c[i]);
        for (int i = 1; i <= N; i ++) a[i] = 0;
        if (!dfs(1)) {
            printf("-1\n");
        } else {
            for (int i = 1; i <= N; i ++) printf("%d%c", a[i], i < N ? ' ' : '\n');
        }
    }
    return 0;
}