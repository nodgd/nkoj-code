#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 2000 + 5;

int n, p[MAX_N];
vector<int> q[MAX_N];
vector<pair<int,int>> e;

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    freopen("10.in", "w", stdout);

    int T = 10;
    while (T --) {
        int N = 2000;
        if (T) N -= rand() % (N / 20);
        for (int i = 1; i <= n; i ++) q[i].clear();
        for (int i = 2; i <= N; i ++) p[i] = i;
        random_shuffle(p + 2, p + 1 + N);
        q[0].resize(25 + rand() % 5);
        for (int i = 2, &j = n = 1; i <= N; i ++) {
            if (q[j].size() > q[j - 1].size()) j ++;
            q[j].push_back(p[i]);
        }
        if (!T) {
            fprintf(stderr, "n=%d\n", n);
            for (int i = 1; i <= n; i ++) {
                fprintf(stderr, "%d%c", (int)q[i].size(), i < n ? ' ' : '\n');
            }
        }
        e.clear();
        for (int i = 1; i <= n; i ++) {
            int x = 1;
            for (int y: q[i]) {
                e.push_back(make_pair(x, y));
                x = y;
            }
            e.push_back(make_pair(x, 1));
        }
        random_shuffle(e.begin(), e.end());
        
        printf("%d %d\n", N, (int)e.size());
        for (auto i: e) {
            if (rand() % 2) swap(i.first, i.second);
            printf("%d %d\n", i.first, i.second);
        }
    }
    return 0;
}