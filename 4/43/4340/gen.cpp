#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000000 + 5;
int vis[MAX_N];

int main() {
    srand(time(0));
    freopen("datax.in", "w", stdout);
    int N = 5;
    int M = 5;
    printf("%d %d\n", N, M);
    for (int i = 1; i <= N; i ++) {
        vis[i] = 1;
    }
    for (int i = 1; i <= M; i ++) {
        int op = rand() % 4 + 1, x, y;
        do x = (rand() << 15 | rand()) % (N * 2) + 1;
        while (!vis[x]);
        if (op == 1) {
            do y = (rand() << 15 | rand()) % (N * 2) + 1;
            while (vis[y]);
            printf("%d %d %d\n", op, x, y);
            vis[x] = 0, vis[y] = 1;
        } else {
            if (op == 4) x = (rand() << 15 | rand()) % M + 1;
            printf("%d %d\n", op, x);
        }
    }
    return 0;
}