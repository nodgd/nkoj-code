#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000000 + 5;

int T, N, X, P;
int vis[MAX_N];

int main() {
    for (scanf("%d", &T); T --; ) {
        scanf("%d%d%d", &N, &X, &P);
        for (int k = 1; k <= N * 2 && k <= P; k ++) {
            X = (X + k) % N;
            vis[X] = 1;
        }
        printf(vis[0] ? "Yes\n" : "No\n");
        for (int i = 0; i < N; i ++) vis[i] = 0;
    }
    return 0;
}