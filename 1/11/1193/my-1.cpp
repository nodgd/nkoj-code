#include <stdio.h>
#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 200 + 15;
const int INF32 = 999999999;

int N, M, ans;
int dis[MAX_N][MAX_N];
char m[MAX_N][MAX_N];

void bfs() {
    typedef pair<int, int> p32;
    queue<p32> q;
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            dis[i][j] = INF32;
        }
    }
    for (int i = 1; i <= N; i ++) {
        if (m[i * 2 - 1][0] == ' ') {
            dis[i][1] = 1;
            q.push(make_pair(i, 1));
        }
        if (m[i * 2 - 1][M + M] == ' ') {
            dis[i][M] = 1;
            q.push(make_pair(i, M));
        }
    }
    for (int j = 1; j <= M; j ++) {
        if (m[0][j * 2 - 1] == ' ') {
            dis[1][j] = 1;
            q.push(make_pair(1, j));
        }
        if (m[N + N][j * 2 - 1] == ' ') {
            dis[N][j] = 1;
            q.push(make_pair(N, j));
        }
    }
    static int dx[4] = {-1, 1, 0, 0};
    static int dy[4] = {0, 0, -1, 1};
    while (q.size()) {
        auto u = q.front();
        q.pop();
        int disu = dis[u.first][u.second];
        ans = max(ans, disu);
        for (int k = 0; k < 4; k ++) {
            auto v = make_pair(u.first + dx[k], u.second + dy[k]);
            if (m[u.first * 2 - 1 + dx[k]][u.second * 2 - 1 + dy[k]] == ' ' && 
                dis[v.first][v.second] > disu + 1) {
                dis[v.first][v.second] = disu + 1;
                q.push(v);
            }
        }
    }
}

int main() {
    scanf("%d%d\n", &M, &N);
    for (int i = 0; i <= N + N; i ++) {
        gets(m[i]);
    }
    bfs();
    printf("%d\n", ans);
    return 0;
}