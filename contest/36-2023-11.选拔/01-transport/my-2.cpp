#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 60 + 5;
const int INF32 = 1e9 + 100;

int N, M, Q;
int e[MAX_N][MAX_N];
int f[MAX_N][MAX_N][MAX_N];
vector<int> go[MAX_N][2];

int main() {
    scanf("%d%d%d", &N, &M, &Q);
    for (int x = 1; x <= N; x ++) {
        for (int y = 1; y <= N; y ++) {
            e[x][y] = INF32;
        }
        e[x][x] = 0;
    }
    for (int i = 1; i <= M; i ++) {
        int x, y;
        scanf("%d%d", &x, &y);
        e[x][y] = e[y][x] = 1;
    }
    for (int k = 1; k <= N; k ++) {
        for (int x = 1; x <= N; x ++) {
            for (int y = 1; y <= N; y ++) {
                e[x][y] = min(e[x][y], e[x][k] + e[k][y]);
            }
        }
    }
    for (int x = 1; x <= N; x ++) {
        for (int y = 1; y <= N; y ++) {
            if (x == y) continue;
            if (e[x][y] == 1 + (~x & 1)) go[x][0].push_back(y);
            else if (e[x][y] <= 3) go[x][1].push_back(y);
        }
    }
    for (int x = 1; x <= N; x ++) {
        for (int k = 0; k <= N / 3; k ++) {
            for (int y = 1; y <= N; y ++) {
                f[x][y][k] = INF32;
            }
        }
        f[x][x][0] = 0;
        priority_queue<pair<pair<int,int>,int>> pq;
        pq.push(make_pair(make_pair(0, 0), x));
        while (pq.size()) {
            auto tmp = pq.top();
            pq.pop();
            int k = -tmp.first.first;
            int d = -tmp.first.second;
            int u = tmp.second;
            if (f[x][u][k] != d) continue;
            if (f[x][u][k + 1] > d) {
                f[x][u][k + 1] = d;
                pq.push(make_pair(make_pair(-k - 1, -d), u));
            }
            for (int i = 0; i < 2; i ++) {
                for (int v: go[u][i]) {
                    if (f[x][v][k + i] > d + 1) {
                        f[x][v][k + i] = d + 1;
                        pq.push(make_pair(make_pair(-k - i, -d - 1), v));
                    }
                }
            }
        }
    }
    for (int i = 1; i <= Q; i ++) {
        int s, t, k, j;
        scanf("%d%d%d", &s, &t, &k);
        for (j = 0; j <= N / 3 && f[s][t][j] > k; j ++);
        printf("%d\n", j <= N / 3 ? j : -1);
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}