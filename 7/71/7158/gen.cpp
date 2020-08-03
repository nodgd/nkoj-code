#include <bits/stdc++.h>

using namespace std;

int T;
int K, p[10];
int N, q[40][10];

bool is_prime(int x) {
    if (x < 2 || x > 2 && ~x & 1) {
        return false;
    }
    for (int i = 3; i * i <= x; i += 2) {
        if (x % i == 0) {
            return false;
        }
    }
    return true;
}

void gen_data() {
    for (int i = 1; i <= K; i ++) { 
        do {
            p[i] = (rand() << 15 | rand()) % 1000000;
        } while (!is_prime(p[i]));
    }
    for (int k = 1; k <= K; k ++) {
        static int a[40];
        for (int i = 1; i <= N; i ++) {
            int j = rand() % i + 1;
            a[i] = a[j];
            a[j] = i;
        }
        int tk[] = {0, 1, 3, 9, 20, 40};
        for (int i = 1; i <= N; i ++) {
            if (i > 1) {
                q[a[i]][k] = q[a[i - 1]][k];
            }
            if (i % tk[k] == 0 && rand() % 3) {
                q[a[i]][k] += rand() + 1;
            }
            q[a[i]][k] = (rand() << 15 | rand()) % 1000000 + 1;
            // if (i > N - 8) q[a[i]][k] = q[a[1]][k];
        }
    }
    int n = 0, d[40] = {};
    vector<pair<int,int>> e;
    for (int i = 1; e.size() < 10000; i ++) {
        int x, y;
        x = i + 1 >> 1;
        y = rand() % N + 1;
        n += !d[x] ++;
        n += !d[y] ++;
        e.push_back(make_pair(x, y));
        if (n == N && rand() % 1 == 0) {
            break;
        }
        // if (n >= N - 2 && T == 0) {
        //     break;
        // }
    }
    printf("%d %d\n", N, e.size());
    for (auto t: e) {
        int x = t.first, y = t.second, r = 0;
        for (int k = 1; k <= K; k ++) {
            r += q[x][k] || q[y][k];
        }
        printf("%d %d %d", x, y, r);
        for (int k = 1; k <= K; k ++) {
            int qk = max(q[x][k], q[y][k]);
            // if (T == 0 && rand() % 100 == 0) {
            //     qk += rand() + 1;
            // }
            if (qk) {
                printf(" %d %d", p[k], qk);
            }
        }
        printf("\n");
    }
    // for (int i = 1; i <= N; i ++) {
    //     fprintf(stderr, ":: ");
    //     for (int k = 1; k <= K; k ++) {
    //         fprintf(stderr, "%d_%d%c", p[k], q[i][k], k < K ? ' ' : '\n');
    //     }
    // }
}

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    freopen("data/data3-13.in", "w", stdout);
    T = 1;
    N = 38;
    K = 5;
    printf("%d\n", T);
    while (T --) {
        gen_data();
    }
    return 0;
}