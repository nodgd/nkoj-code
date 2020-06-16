#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 200000 + 5;

int a[MAX_N];
int E, ey[MAX_N << 1], enext[MAX_N << 1], elast[MAX_N];
int prime[MAX_N], pn, is_prime[MAX_N];

void init_prime(int n) {
    for (int i = 2; i <= n; is_prime[i ++] = 1);
    for (int i = 2; i <= n; i ++) {
        if (is_prime[i]) {
            prime[++ pn] = i;
        }
        for (int j = 1; j <= pn && i * prime[j] <= n; j ++) {
            is_prime[i * prime[j]] = 0;
            if (i % prime[j] == 0) {
                break;
            }
        }
    }
}

void add_edge(int x, int y) {
    ey[++ E] = y;
    enext[E] = elast[x];
    elast[x] = E;
    ey[++ E] = x;
    enext[E] = elast[y];
    elast[y] = E;
}

int main() {
    srand(time(0));
    for (int i = 1; i <= 1e9; i += rand());
    freopen("data/data10.in", "w", stdout);
    int N = 200000;
    int A = 200000;
    init_prime(A);
    for (int i = 1; i <= N; i ++) {
        int j = (rand() << 15 | rand()) % i + 1;
        a[i] = a[j];
        a[j] = i;
    }
    for (int i = 2; i <= N; i ++) {
        int j = i >> 1;
        if (i > N * 0.25) j = i - 1 - rand() % 5;
        if (i > N * 0.50) j = N * 0.3 + rand() % 3;
        if (i > N * 0.75) j = (rand() << 15 | rand()) % (i - 1) + 1;
        j = max(1, min(i - 1, j));
        add_edge(a[i], a[j]);
    }
    for (int i = 1; i <= N; i ++) {
        a[i] = 1;
    }
    for (int i = 1; i <= pn; i ++) {
        int p = prime[i];
        if (rand() % 10) {
            continue;
        }
        for (int i = 1; i * i <= p; i ++) {
            int u = (rand() << 15 | rand()) % N + 1;
            if (1ll * a[u] * p > A) {
                if (rand() % 50) {
                    i --;
                }
                continue;
            }
            queue<int> q;
            q.push(u);
            while (q.size()) {
                u = q.front();
                q.pop();
                for (int j = elast[u]; j; j = enext[j]) {
                    int v = ey[j];
                    if (a[v] % p && 1ll * a[v] * p <= A && (rand() << 15 | rand()) % 2345) {
                        a[v] *= p;
                        q.push(v);
                    }
                }
            }
        }
    }
    printf("%d\n", N);
    for (int i = 1; i <= N; i ++) {
        printf("%d%c", a[i], i < N ? ' ' : '\n');
    }
    for (int i = 1, j = 1; i < N; i ++, j += 2) {
        printf("%d %d\n", ey[j], ey[j + 1]);
    }
    return 0;
}