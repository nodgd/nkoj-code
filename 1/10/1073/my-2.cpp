#include <cstdio>

using namespace std;

int n;

int power_mod(int a, int b, int p) {
    int c = 1;
    while (b) {
        if (b & 1) {
            c = 1ll * c * a % p;
        }
        a = 1ll * a * a % p;
        b >>= 1;
    }
    return c;
}

bool is_prime(int p) {
    static const int bn = 3;
    static const int base[] = {2, 7, 61};
    int pa, pb;
    if (p <= 6) {
        return p == 2 || p == 3 || p == 5;
    }
    for (pa = p - 1, pb = 0; ~pa & 1; pa >>= 1, pb ++);
    for (int i = 0; i < bn; i ++) {
        int t = power_mod(base[i], pa, p);
        for (int j = 1; j <= pb; j ++) {
            int nt = 1ll * t * t % p;
            if (nt == 1 && t != 1 && t != p - 1) {
                return false;
            }
            t = nt;
        }
        if (t != 1) {
            return false;
        }
    }
    return true;
}

void dfs(int i, int v) {
    if (i > n) {
        printf("%d\n", v);
        return;
    }
    if (i == 1) {
        dfs(2, 2);
        dfs(2, 3);
        dfs(2, 5);
        dfs(2, 7);
    } else {
        static const int vi[] = {1, 3, 7, 9};
        for (int j = 0; j < 4; j ++) {
            int nv = v * 10 + vi[j];
            if (is_prime(nv)) {
                dfs(i + 1, nv);
            }
        }
    }
}

int main() {
    scanf("%d", &n);
    dfs(1, 0);
    return 0;
}