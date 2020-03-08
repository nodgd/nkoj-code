#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;
int h[MAX_N];

int main() {
    srand(time(0));
    int N, M, H, V;
    freopen("data/data4.in", "w", stdout);
    N = 10000;
    M = 10000;
    H = 1000000000;
    V = 1000000;
    for (int i = 0; i <= N; i ++) {
        h[i] = (rand() << 15 | rand()) % H + 1;
        if (i > 0 && rand() % 10 == 0) {
            h[i] = h[i - 1];
        }
    }
    for (int i = 1; i <= 20; i ++) {
        int l = (rand() << 15 | rand()) % (N + 1);
        int r = (rand() << 15 | rand()) % (N + 1);
        if (l > r) swap(l, r);
        if (r > l + N / 20) {
            r = l + N / 20;
        }
        if (rand() % 2) {
            sort(h + l, h + 1 + r);
        } else {
            sort(h + l, h + 1 + r, greater<int>());
        }
    }
    printf("%d\n", N);
    for (int i = 0; i <= N; i ++) {
        printf("%d%c", h[i], i < N ? ' ' : '\n');
    }
    printf("%d\n", M);
    for (int i = 1; i <= M; i ++) {
        int k, v0, vx, vy, vm;
        k = (rand() << 15 | rand()) % (N + 1);
        v0 = (rand() << 15 | rand()) % (V + 1);
        vx = (rand() << 15 | rand()) % (V + 1) / (rand() % 10 + 1);
        vy = (rand() << 15 | rand()) % (V + 1) / (rand() % 10 + 1);
        vm = (rand() << 15 | rand()) % (V + 1);
        if (rand() % 2 == 0) {
            k = rand() % 10;
            v0 = V / 2 + rand() % 100 - rand() % 100;
            vx = rand() % 3;
            vy = rand() % 3;
            vm = V - rand() % 100;
        }
        if (vm < v0 && rand() % 10 != 0) swap(v0, vm);
        printf("%d %d %d %d %d\n", k, v0, vx, vy, vm);
    }
    return 0;
}