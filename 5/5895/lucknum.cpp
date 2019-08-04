#include <cstdio>
#include <cstdlib>
#include <ctime>

using namespace std;

int p;

int inv(int a) {
    int b = p - 2, c = 1;
    while (b) {
        if (b & 1) {
            c = 1ll * c * a % p;
        }
        a = 1ll * a * a % p;
        b >>= 1;
    }
    return c;
}

int fac(int k) {
    int res = 1;
    for (int i = 2; i <= k; i ++) {
        res = 1ll * res * i % p;
    }
    return res;
}

int comb(int n, int k) {
    return 1ll * fac(n) * inv(1ll * fac(n - k) * fac(k) % p) % p;
}

int main() {
    freopen("lucknum.in", "r", stdin);
    freopen("lucknum.out", "w", stdout);
    int n, m;
    scanf("%d%d%d", &n, &m, &p);
    printf("%d\n", comb(n + m - 1, m - 1));

    const int mem = 240 << 20;
    static char _[mem];
    while (clock() < 950) {
        int i = (rand() << 15 | rand()) % mem;
        _[i] = rand();
    }
    fclose(stdin);
    fclose(stdout);
    printf("%s", _);
    return 0;
}