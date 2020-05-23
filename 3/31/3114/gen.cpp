#include <bits/stdc++.h>

using namespace std;

int a[1000005], b[1000005];
vector<pair<int,int>> c;

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    freopen("data/data10.in", "w", stdout);
    int N = 100000;
    int T = 1000000000;
    int V = 1000000000;
    int K = 100;
    int v0 = (rand() << 15 | rand()) % V + 1;
    for (int i = 1; i <= K; i ++) {
        a[i] = (rand() << 15 | rand()) % V + 1;
        b[i] = (rand() << 15 | rand()) % T + 1;
    }
    printf("%d\n", N);
    for (int i = 1; i <= N; i ++) {
        int op = rand() % 3 + 1, t, v;
        // if (i <= N * 0.67) op = rand() % 2 + 1;
        // else op = 3;
        op -= op == 2 && c.size() < N / 10;
        if (op == 1) {
            t = b[rand() % K + 1];
            v = a[rand() % K + 1];
            if (rand() % 10 == 0) {
                t = (rand() << 15 | rand()) % T + 1;
            }
            if (rand() % 10 == 0) {
                v = (rand() << 15 | rand()) % V + 1;
            }
            // v = v0;
            printf("%d %d %d\n", 1, t, v);
            c.push_back(make_pair(t, v));
        } else if (op == 2) {
            int j = (rand() << 15 | rand()) % c.size() + 1;
            t = c[j].first, v = c[j].second;
            t = (rand() << 15 | rand()) % (T - t + 1) + t;
            printf("%d %d %d\n", 2, t, v);
            c[j] = c.back();
            c.pop_back();
        } else {
            t = b[rand() % K + 1];
            v = a[rand() % K + 1];
            if (rand() % 10 == 0) {
                t = (rand() << 15 | rand()) % T + 1;
            }
            if (rand() % 10 == 0) {
                v = (rand() << 15 | rand()) % V + 1;
            }
            // v = v0;
            printf("%d %d %d\n", 3, t, v);
        }
    }
    return 0;
}