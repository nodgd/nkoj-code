#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;
int N, M;
int a[MAX_N];

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 0; i < N; i ++) {
        scanf("%d", &a[i]);
    }
    for (int i = 1; i <= M; i ++) {
        int op, l, r;
        scanf("%d%d%d", &op, &l, &r);
        if (op == 0 || op == 1) {
            for (int j = l; j <= r; j ++) {
                a[j] = op;
            }
        } else if (op == 2) {
            for (int j = l; j <= r; j ++) {
                a[j] ^= 1;
            }
        } else if (op == 3) {
            int res = 0;
            for (int j = l; j <= r; j ++) {
                res += a[j];
            }
            printf("%d\n", res);
        } else {
            int res = 0, tmp = 0;
            for (int j = l; j <= r; j ++) {
                tmp = a[j] ? tmp + 1 : 0;
                res = res < tmp ? tmp : res;
            }
            printf("%d\n", res);
        }
    }
    return 0;
}