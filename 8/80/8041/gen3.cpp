#include <bits/stdc++.h>

using namespace std;

int N, M, A;
int a[100000 + 5];
struct Query {
    int op, l, r, x;
} q[100000 + 5];

bool is_prime(int x) {
    if (x < 2) return false;
    for (int i = 2; i * i <= x; i ++) {
        if (x % i == 0) {
            return false;
        }
    }
    return true;
}

int main(int argc, char* argv[]) {
    {
        int x = 1;
        FILE *f = fopen("gen.in", "r");
        if (f) {
            fscanf(f, "%d", &x);
            fclose(f);
        }
        f = fopen("gen.in", "w");
        fprintf(f, "%d\n", x + 1);
        srand(x);
        for (int i = 1; i <= 1e9; i += rand());
    }
    assert(argc == 2);
    int T = atoi(argv[1]);
    freopen("datax.in", "w", stdout);

    int N, M, A;
    if (T == 1) N = M = A = 300;
    if (T == 2) N = M = A = 2000;
    if (T == 3) N = M = 1e5, A = 100;
    if (T >= 4) N = M = A = 1e5;
    printf("%d %d\n", N, M);
    for (int i = 1; i <= N; i ++) {
        a[i] = (rand() << 15 | rand()) % (A + 1);
        if (T == 9) continue;
        if (T == 4) a[i] &= ~1;
        if (T != 4) {
            if (T == 5 || i > N * 0.1) a[i] &= ~1;
            if (i > N * 0.5) a[i] = 1 << rand() % ((int)log2(A) + 1), a[i] &= ~1;
            if (i > N * 0.7) for (; !is_prime(a[i]); a[i] = (rand() << 15 | rand()) % (A + 1));
        }
        if (rand() % 30 == 0) a[i] = 0;
    }
    for (int i = 1; i <= N; i ++) {
        assert(0 <= a[i] && a[i] <= A);
        printf("%d%c", a[i], i < N ? ' ' : '\n');
    }
    for (int i = 1, op, l, r, x; i <= M; i ++) {
        if (i < M * 0.9 || rand() % 30 == 0) {
            op = rand() % 4 + 1;
            if (T == 6) op = rand() % 2 + 1;
            if (T == 7) op = 3;
            if (T == 8) op = 4;
            l = (rand() << 15 | rand()) % N + 1;
            if (T == 4 || T == 5) l = 1;
            r = (rand() << 15 | rand()) % N + 1;
            if (T == 4) r = N;
            if (l > r) swap(l, r);
            x = (rand() << 15 | rand()) % (A + 1);
            if (T != 9) {
                if (rand() % 2) x = (rand() << 15 | rand()) % ((int)sqrt(A) + 1);
                if (op >= 3 && rand() % 30 == 0) x = 0;
                if (op >= 3 && rand() % 30 == 0) x = 1;
                if (op == 3 && rand() % 3 == 0) {
                    for (int t = 1; t <= 1e5; t ++) {
                        int j = (rand() << 15 | rand()) % (r - l + 1) + l;
                        int k = (rand() << 15 | rand()) % (r - l + 1) + l;
                        if (1ll * a[j] * a[k] <= A) {
                            x = a[j] * a[k];
                            break;
                        }
                    }
                }
            }
        }
        q[i] = (Query) {op, l, r, x};
    }
    random_shuffle(q + 1, q + 1 + M);
    for (int i = 1; i <= M; i ++) {
        assert(1 <= q[i].op && q[i].op <= 4);
        assert(1 <= q[i].l && q[i].l <= q[i].r && q[i].r <= N);
        assert(0 <= q[i].x && q[i].x <= A);
        printf("%d %d %d %d\n", q[i].op, q[i].l, q[i].r, q[i].x);
    }
    return 0;
}