#include <cstdio>

using namespace std;

const int MAX_N = 60 + 5;

int N, Q;
long long M, R, C;
char op[MAX_N];

bool fold_check(long long x, long long y) {
    long long layer_now = 0, layer_all = 1;
    long long r = R, c = C;
    for (int i = 0; i < N; i ++) {
        layer_all <<= 1;
        if (op[i] == 'u') {
            r >>= 1;
            if (x >= r) {
                x = r + r - 1 - x;
                layer_now = layer_all - 1 - layer_now;
            }
        } else if (op[i] == 'd') {
            r >>= 1;
            if (x < r) {
                x = r - 1 - x;
                layer_now = layer_all - 1 - layer_now;
            } else {
                x -= r;
            }
        } else if (op[i] == 'l') {
            c >>= 1;
            if (y >= c) {
                y = c + c - 1 - y;
                layer_now = layer_all - 1 - layer_now;
            }
        } else if (op[i] == 'r') {
            c >>= 1;
            if (y < c) {
                y = c - 1 - y;
                layer_now = layer_all - 1 - layer_now;
            } else {
                y -= c;
            }
        }
    }
    return layer_now >= layer_all - M;
}

int main() {
    scanf("%d%lld%d", &N, &M, &Q);
    scanf("%s", op);
    R = 1, C = 1;
    for (int i = 0; i < N; i ++) {
        if (op[i] == 'u' || op[i] == 'd') {
            R <<= 1;
        } else {
            C <<= 1;
        }
    }
    for (int i = 1; i <= Q; i ++) {
        long long x, y, layer;
        scanf("%lld%lld", &x, &y);
        if (fold_check(x, y)) {
            printf("yes\n");
        } else {
            printf("no\n");
        }
    }
    return 0;
}