#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;
int f[MAX_N], m[MAX_N], v[MAX_N], q[MAX_N], vis[MAX_N];

const int N_[] = { 876,
    100, 1000, 5000, 100000, 100000, 
    100000, 30000, 50000, 100000, 100000,
};
const int Q_[] = { 543,
    100, 1000, 5000, 50000, 50000,
    50000, 30000, 50000, 50000, 50000
};
int main(int argc, char* argv[]) {

    assert(argc == 2);
    int T = atoi(argv[1]);
    int N = N_[T];
    int Q = Q_[T];
    int V = 1e6;

    srand(T);
    for (int i = 1; i <= 1e9; i += rand());
    if (T == 6) for (int i = 1; i <= 1e9; i += rand());
    if (T == 6) for (int i = 1; i <= 1e9; i += rand());
    static char fn[100];
    sprintf(fn, "data/%d.in", T);
    freopen(fn, "wb", stdout);

    // gen_fath
    if (T == 5) {
        for (int i = 1; i < N; i ++) f[i] = 0;
    } else if (T == 6) {
        for (int i = 1; i < N; i ++) f[i] = i - 1;
    } else {
        int n1 = N * 0.3, n2 = N * 0.6;
        for (int i = 1; i < N; i ++) {
            if (i <= n1) f[i] = i - 1;
            else if (i <= n2) f[i] = n1 - rand() % 3;
            else f[i] = i - 1 - rand() % 10;
            f[i] = max(0, min(f[i], i - 1));
        }
    }

    // gen_mass
    if (T == 4) {
        for (int i = 0; i < N; i ++) {
            m[i] = i + 1;
            v[i] = (rand() << 15 | rand()) % V + 1;
        }
    } else {
        for (int i = 0; i < N; i ++) {
            m[i] = (rand() << 15 | rand()) % V + 1;
            v[i] = (rand() << 15 | rand()) % V + 1;
        }
        if (T == 10) {
            for (int k = 0; k < 1000; k ++) {
                int x, y;
                do {
                    x = N - (rand() << 15 | rand()) % (N / 10);
                    y = f[x];
                } while (vis[x] || vis[y]);
                vis[x] = vis[y] = 1;
                int t = V - (rand() << 15 | rand()) % (V / 1000);
                if (rand() % 2) swap(x, y);
                m[x] = t + 1, v[x] = t;
                m[y] = t, v[y] = t - 1;
                if (rand() % 2) swap(m[x], v[x]), swap(m[y], v[y]);
            }
        }
    }

    //gen_query
    if (1) {
        for (int i = 0; i < N; i ++) q[i] = i;
        int n = N * 0.3;
        for (int i = 0; i < 10; i ++) {
            random_shuffle(q + n, q + N);
        }
        for (int i = 0; i < 10; i ++) {
            random_shuffle(q, q + Q);
        }
    }
    
    // print
    printf("%d %d\n", N, Q);
    printf("%d %d\n", m[0], v[0]);
    for (int i = 1; i < N; i ++) {
        printf("%d %d %d\n", f[i], m[i], v[i]);
    }
    for (int i = 0; i < Q; i ++) {
        printf("%d\n", q[i]);
    }
    return 0;
}