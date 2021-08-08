#include <bits/stdc++.h>

using namespace std;

const int MAX_A = 1000000 + 5;

int A, mm, m[MAX_A], f[MAX_A];
int N, a[MAX_A];

void init() {
    for (int i = 1; i <= A; i ++) {
        if (!m[i]) f[i] = 1;
        mm = max(mm, m[i]);
        for (int j = i + i; j <= A; j += i) {
            if ((j & i) == i) {
                m[j] = max(m[j], m[i] + 1);
                f[j] += f[i];
            }
        }
    }
}
bool cmp_by_mf(int x, int y) {
    if (m[x] != m[y]) return m[x] > m[y];
    if (f[x] != f[y]) return f[x] > f[y];
    return x > y;
}

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    freopen("datax.in", "w", stdout);

    N = 100000;
    A = 1e6;
    init();

    int n = 0;
    for (int i = 1; i <= A; i ++) {
        if (m[i] == mm) a[++ n] = i;
    }
    random_shuffle(a + 1, a + 1 + n);
    for (int i = n + 1; i <= N || i <= A; i ++) {
        if (rand() % 20) {
            a[i] = a[(rand() << 15 | rand()) % n + 1];
        } else {
            a[i] = (rand() << 15 | rand()) % A + 1;
        }
    }
    random_shuffle(a + 1, a + 1 + N);
    random_shuffle(a + 1, a + 1 + N);
    if (N > 100) {
        a[1] = A;
        random_shuffle(a + 1, a + 1 + N);
        random_shuffle(a + 1, a + 1 + N);
    }
    
    printf("%d\n", N);
    for (int i = 1; i <= N; i ++) {
        printf("%d%c", a[i], i < N ? ' ' : '\n');
    }
    return 0;
}