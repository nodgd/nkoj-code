#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000 * 1000 + 5;
const int dx[4] = {-1, 1, 0, 0}, dy[4] = {0, 0, -1, 1};

int N, M;
char a[MAX_N];
int dis[MAX_N];
queue<int> q;

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 0; i < N; i ++) {
        scanf("%s", a + i * M);
        for (int j = 0; j < M; j ++) {
            if (a[i * M + j] == '1') {
                dis[i * M + j] = 1;
                q.push(i * M + j);
            }
        }
    }
    while (!q.empty()) {
        int xy = q.front(), x = xy / M, y = xy % M;
        q.pop();
        for (int i = 0; i < 4; i ++) {
            int nx = x + dx[i], ny = y + dy[i];
            if (0 <= nx && nx < N && 0 <= ny && ny < M && !dis[nx * M + ny]) {
                dis[nx * M + ny] = dis[xy] + 1;
                q.push(nx * M + ny);
            }
        }
    }
    for (int i = 0; i < N; i ++) {
        for (int j = 0; j < M; j ++) {
            printf("%d%c", dis[i * M + j] - 1, j + 1 < M ? ' ' : '\n');
        }
    }
    return 0;
}