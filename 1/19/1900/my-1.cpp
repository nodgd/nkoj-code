#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 50 + 5;
const int dx[] = {-1, 1, 0, 0};
const int dy[] = {0, 0, -1, 1};

int N, M;
char mp[MAX_N][MAX_N];
int dis[MAX_N][MAX_N];

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= N; i ++) {
        scanf("%s", mp[i] + 1);
        for (int j = 1; j <= M; j ++) {
            dis[i][j] = 1e9;
        }
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            if (mp[i][j] == 'X') {
                queue<int> q, qq;
                q.push(i << 8 | j);
                mp[i][j] = 'Y';
                while (!q.empty()) {
                    int x = q.front() >> 8;
                    int y = q.front() & 255;
                    dis[x][y] = 0;
                    qq.push(q.front());
                    q.pop();
                    for (int k = 0; k < 4; k ++) {
                        int xx = x + dx[k], yy = y + dy[k];
                        if (mp[xx][yy] == 'X') {
                            mp[xx][yy] = 'Y';
                            q.push(xx << 8 | yy);
                        }
                    }
                }
                while (!qq.empty()) {
                    int x = qq.front() >> 8;
                    int y = qq.front() & 255;
                    qq.pop();
                    for (int k = 0; k < 4; k ++) {
                        int xx = x + dx[k], yy = y + dy[k];
                        if (mp[xx][yy] == 'X') {
                            printf("%d\n", dis[x][y]);
                            return 0;
                        } else if (mp[xx][yy] == '.') {
                            dis[xx][yy] = dis[x][y] + 1;
                            mp[xx][yy] = '-';
                            qq.push(xx << 8 | yy);
                        }
                    }
                }
            }
        }
    }
    return 0;
}