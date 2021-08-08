#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 45000 + 5;

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    for (int T = 10; T <= 10; T ++) {

        int N, M, Q, A, B, V;
        N = T <= 3 ? 300 : 45000;
        M = T <= 2 ? 300 : 45000;
        Q = T == 1 || T == 4 ? 300 : 45000;
        A = 4 <= T && T <= 6 ? 300 : 45000;
        B = 4 <= T && T <= 5 ? 300 : 45000;
        V = 7 <= T && T <= 8 ? 100000 : 2000000000;

        static int a[MAX_N], b[MAX_N], s;
        s = 1e5;
        for (int i = 1; i <= N; i ++) {
            if (i <= 150) a[i] = i;
            else a[i] = (rand() << 15 | rand()) % (s - (N - i) >> 1) + 1;
            a[i] = max(min(a[i], A), 1);
            s -= a[i];
        }
        assert(s >= 0);
        random_shuffle(a + 1, a + 1 + N);
        random_shuffle(a + 1, a + 1 + N);
        s = 1e5;
        for (int i = 1; i <= M; i ++) {
            if (i <= 150) b[i] = i;
            else b[i] = (rand() << 15 | rand()) % (s - (M - i) >> 1) + 1;
            b[i] = max(min(b[i], B), 1);
            s -= b[i];
        }
        assert(s >= 0);
        random_shuffle(b + 1, b + 1 + N);
        random_shuffle(b + 1, b + 1 + N);

        static char fn[100];
        sprintf(fn, "data/sample%d.in", T);
        FILE *f = fopen(fn, "w");
        fprintf(f, "%d\n", N);
        for (int i = 1; i <= N; i ++) {
            fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
        }
        fprintf(f, "%d\n", M);
        for (int i = 1; i <= M; i ++) {
            fprintf(f, "%d%c", b[i], i < M ? ' ' : '\n');
        }
        fprintf(f, "%d\n", Q);
        for (int i = 1; i <= Q; i ++) {
            int l, r, p, q, u, v;
            l = (rand() << 15 | rand()) % N + 1;
            r = (rand() << 15 | rand()) % N + 1;
            if (l > r) swap(l, r);
            p = (rand() << 15 | rand()) % M + 1;
            q = (rand() << 15 | rand()) % M + 1;
            if (p > q) swap(p, q);
            u = (rand() << 16 ^ rand() << 15 ^ rand()) % V + 1;
            v = (rand() << 16 ^ rand() << 15 ^ rand()) % V + 1;
            if (rand() % 10) u = (rand() << 15 | rand()) % 1000 + 1;
            if (u > v) swap(u, v);
            if (i <= 3) l = 1, r = N;
            if (i <= 2) p = 1, q = M;
            if (i <= 1) u = 1, v = V;
            fprintf(f, "%d %d %d %d %d %d\n", l, r, p, q, u, v);
        }
        fclose(f);
    }
    return 0;
}