#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

int a[MAX_N], v[MAX_N];

int main(int argc, char* argv[]) {
    assert(argc == 2);
    int T = atoi(argv[1]);
    srand(T);
    for (int i = 1; i < 1e9; i += rand());
    char fn[100];
    sprintf(fn, "data/data%d.in", T);
    freopen(fn, "w", stdout);
    if (T == -2) T = 1;
    if (T == -3) T = 5;
    if (T == -4) T = 7;
    if (T == -5) T = 9;

    int N = 1e5;
    int M = 1e5;
    int V = 1e5;
    int VV = 200;
    if (T == 3) V = 2, VV = V;
    if (T == 7) V = 20, VV = V;
    if (T == 9) N = M = 2000;
    if (T == 10) N = M = 50;
    printf("%d %d\n", N, M);

    for (int i = 1; i <= VV; i ++) {
        while (true) {
            v[i] = (rand() << 15 | rand()) % V + 1;
            for (int j = 1; j < i && v[i]; j ++) {
                if (v[i] == v[j]) v[i] = 0;
            }
            if (v[i]) break;
        }
    }
    for (int i = 1; i <= N; i ++) {
        if (rand() % 2) {
            int j = (rand() << 15 | rand()) % VV + 1;
            a[i] = v[j];
        } else {
            a[i] = (rand() << 15 | rand()) % V + 1;
        }
        if (T == 8) a[i] = (rand() << 15 | rand()) % V + 1;
    }
    for (int i = 1; i <= N; i ++) {
        assert(1 <= a[i] && a[i] <= V);
        printf("%d%c", a[i], i < N ? ' ' : '\n');
    }

    for (int i = 1; i <= M; i ++) {
        if (i % 20000 == 0) fprintf(stderr, "gen: i=%d\n", i);
        int op = rand() % 2 + 1;
        if (T == 6) op = i % (N / 20) == 0 ? 1 : 2;
        int l = (rand() << 15 | rand()) % N + 1;
        int r = (rand() << 15 | rand()) % N + 1;
        if (T == 4) l = 1;
        else if (T == 5) l = 1, r = N;
        else {
            if (l > r) swap(l, r);
            if (rand() % 4 == 0) r = (r - l) % 100 + l;
        }
        int x = (rand() << 15 | rand()) % V + 1;
        int y = (rand() << 15 | rand()) % V + 1;
        if (T == 7 && op == 1) {
            x = (rand() << 15 | rand()) % (V - 1) + 1;
            y = x + 1;
        } else if (T == 2 && op == 2) {
            x = y;
        } else {
            for (int j = 1; j <= 10; j ++) {
                if (rand() % 2) {
                    x = (rand() << 15 | rand()) % VV + 1;
                    y = (rand() << 15 | rand()) % VV + 1;
                    x = v[x], y = v[y];
                } else if (rand() % 100 == 0) {
                    x = (rand() << 15 | rand()) % VV + 1;
                    x = v[x];
                    if (op == 2) {
                        y = (rand() << 15 | rand()) % (r - l + 1) + l;
                        y = a[y];
                    }
                } else if (rand() % 100 == 0) {
                    y = (rand() << 15 | rand()) % VV + 1;
                    y = v[y];
                    if (op == 2) {
                        x = (rand() << 15 | rand()) % (r - l + 1) + l;
                        x = a[x];
                    }
                } else if (op == 2 && rand() % 20 == 0) {
                    x = (rand() << 15 | rand()) % (r - l + 1) + l;
                    y = x = a[x];
                }
                int t = 0;
                for (int k = l; k <= r && t < 3; k ++) {
                    t |= (a[k] == x) | (a[k] == y) << 1;
                }
                if (t == 3) break;
            }
        }
        if (T == 8) {
            x = (rand() << 15 | rand()) % V + 1;
            y = (rand() << 15 | rand()) % V + 1;
        }
        assert(1 <= op && op <= 2);
        assert(1 <= l && l <= r && r <= N);
        assert(1 <= x && x <= V);
        assert(1 <= y && y <= V);
        printf("%d %d %d %d %d\n", op, l, r, x, y);

        if (op == 1) {
            for (register int j = l; j <= r; j ++) {
                if (a[j] == x) a[j] = y;
            }
        }
    }
    return 0;
}