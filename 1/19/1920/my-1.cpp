#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 26 + 5;

int N, K;
int e[MAX_N], c[MAX_N], cc[MAX_N];
char s[MAX_N];

void dfs(int u) {
    if (u == 26) {
        printf("%d\n", K);
        exit(0);
    }
    if (!e[u]) {
        dfs(u + 1);
    }
    for (int i = 1; i <= K; i ++) {
        bool ok = true;
        for (int v = 0; v < 26; v ++) {
            if ((e[u] >> v & 1) && c[v] == i) {
                ok = false;
                break;
            }
        }
        if (ok) {
            c[u] = i, cc[i] ++;
            dfs(u + 1);
            c[u] = 0, cc[i] --;
        }
        if (cc[i] == 0) break;
    }
}

int main() {
    scanf("%d", &N);
    for (int i = 0; i < N; i ++) {
        scanf("%s", s);
        int u = s[0] - 'A';
        for (int i = 2; s[i]; i ++) {
            int v = s[i] - 'A';
            e[u] |= 1 << v;
        }
    }
    for (K = 1; K <= N; K ++) {
        dfs(0);
    }
    return 0;
}