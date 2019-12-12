#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    freopen("datax.in", "w", stdout);
    int N = 6;
    int Q = 5;
    printf("%d %d\n", N, Q);
    for (int i = 1; i <= Q; i ++) {
        int op = rand() % 3 + 1;
        int l = rand() % N + 1;
        int r = rand() % N + 1;
        int c = rand() % 7 + 1;
        int d = rand() % 7 + 1;
        if (l > r) {
            swap(l, r);
        }
        if (op == 1) {
            printf("%d %d %d %d\n", op, l, r, c);
        } else if (op == 2) {
            printf("%d %d %d %d %d\n", op, l, r, c, d);
        } else {
            printf("%d %d %d\n", op, l, r);
        }
    }
    return 0;
}