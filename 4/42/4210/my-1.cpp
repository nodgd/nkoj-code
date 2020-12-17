#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 3000 + 5;
const int P = 998244353;

inline int power_mod(int a, int b) {
    int c = 1;
    for (; b; b >>= 1) {
        c = b & 1 ? 1ll * c * a % P : c;
        a = 1ll * a * a % P;
    }
    return c;
}

int poly_eval(int n, int a[], int x) {  //y = A(x)
    int y = 0;
    for (int i = n; i >= 0; i --) {
        y = (1ll * y * x + a[i]) % P;
    }
    return y;
}
void poly_update(int n, int a[], int b[], int c) { //A(x) += B(x) * c;
    for (int i = 0; i <= n; i ++) {
        a[i] = (a[i] + 1ll * b[i] * c) % P;
    }
}
void poly_expend(int n, int a[], int x) {   //A(x) *= (x - xi)
    x = P - x;
    for (int i = n; i >= 0; i --) {
        a[i + 1] = (a[i] + 1ll * a[i + 1] * x) % P;
    }
    a[0] = 1ll * a[0] * x % P;
}

int main() {
    static int Q, n, g[MAX_N], f[MAX_N];
    scanf("%d", &Q);
    g[0] = 1;
    while (Q --) {
        int op, x, y, t;
        scanf("%d%d", &op, &x);
        if (op == 1) {
            scanf("%d", &y);
            y -= poly_eval(n - 1, f, x);
            y += y < 0 ? P : 0;
            t = poly_eval(n, g, x);
            y = 1ll * y * power_mod(t, P - 2) % P;
            poly_update(n, f, g, y);
            poly_expend(n, g, x);
            n ++;
        } else {
            y = poly_eval(n - 1, f, x);
            printf("%d\n", y);
        }
    }
    return 0;
}