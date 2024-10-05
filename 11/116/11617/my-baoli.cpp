#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 300000 + 5;

int N, Q;
int f[MAX_N];
vector<int> e[MAX_N];

int main() {
    scanf("%d%d", &N, &Q);
    for (int i = 1; i < N; i ++) {
        int x, y;
        scanf("%d%d", &x, &y);
        e[x].push_back(y);
        e[y].push_back(x);
    }
    for (int i = 1; i <= Q; i ++) {
        if (i % 50000 == 0) {
            fprintf(stderr, "i=%d, clock=%d\n", i, clock());
        }
        int op, x;
        scanf("%d", &op);
        if (op == 0) {
            scanf("%d", &x);
            f[x] = 0;
        } else if (op == 1) {
            scanf("%d", &x);
            f[x] = 1;
        } else {
            for (int y = 1; y <= N; y ++) {
                for (int z: e[y]) {
                    if (f[z] & 1) {
                        f[y] |= 2;
                        break;
                    } 
                }
            }
            for (int y = 1; y <= N; y ++) {
                f[y] >>= 1;
            }
        }
        int res = 0;
        for (int j = 1; j <= N; j ++) {
            res += f[j];
        }
        printf("%d\n", res);
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}