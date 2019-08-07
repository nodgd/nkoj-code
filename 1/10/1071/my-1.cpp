//米勒拉宾+记忆化
#include <cstdio>

using namespace std;

const int MAX_N = 23 + 5;
const int MAX_T = 1 << 20;

int N;
int K;
int a[MAX_N];
int ans;
int last_check[MAX_T];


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
    const int bn = 3;
    const int b[] = {2, 7, 61};
    if (p <= 6) {
        return p == 2 || p == 3 || p == 5;
    }
    if (last_check[p & 0xfffff] == p) {
        return true;
    } else if (last_check[p & 0xfffff] == -p) {
        return false;
    }
    int pa, pb;
    for (pa = p - 1, pb = 0; ~pa & 1; pa >>= 1, pb ++);
    for (int i = 0; i < bn && b[i] < p; i ++) {
        int t = power_mod(b[i], pa, p);
        for (int j = 1; j <= pb && t != 1; j ++) {
            int nt = 1ll * t * t % p;
            if (nt == 1 && t != p - 1) {
                last_check[p & 0xfffff] = -p;
                return false;
            }
            t = nt;
        }
        if (t != 1) {
            last_check[p & 0xfffff] = -p;
            return false;
        }
    }
    last_check[p & 0xfffff] = p;
    return true;
}

void dfs(int i, int c, int s) {
    if (i > N) {
        if (is_prime(s)) {
            ans ++;
        }
        return;
    }
    if (c < K) {
        dfs(i + 1, c + 1, s + a[i]);
    }
    if (c + N - i >= K) {
        dfs(i + 1, c, s);
    }
}

int main() {
    scanf("%d%d", &N, &K);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", a + i);
    }
    ans = 0;
    dfs(1, 0, 0);
    printf("%d\n", ans);
    return 0;
}