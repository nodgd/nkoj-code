#include <bits/stdc++.h>

using namespace std;

int a[1005][1005], x[1005], y[1005];
const int dx[9] = {-1, -1, -1, 0, 0, 0, 1, 1, 1};
const int dy[9] = {-1, 0, 1, -1, 0, 1, -1, 0, 1};

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());

    int N = 50;
    int M = 50;
    int K = 0;
    for (int i = 1; i <= N; i ++) {
        x[i] = y[i] = i;
    }
    random_shuffle(x + 1, x + 1 + N);
    random_shuffle(y + 1, y + 1 + N);
    set<pair<int,int>> s;
    for (int i = 1; i <= N; i ++) {
        int ok = 1;
        for (int j = 0; j < 9; j ++) {
            if (s.count(make_pair(x[i] + dx[j], y[i] + dy[j]))) {
                ok = false;
                break;
            }
        }
        if (ok) {
            K ++;
            s.insert(make_pair(x[i], y[i]));
        } else {
            x[i] = y[i] = 0;
        }
    }

    freopen("datax.in", "w", stdout);
    printf("%d %d %d\n", N, M, K);
    for (int i = 1; i <= N; i ++) {
        if (!x[i]) continue;
        printf("%d %d\n", x[i], y[i]);
    }
    // for (auto t: s) {
    //     printf("%d %d\n", t.first, t.second);
    // }
    return 0;
}