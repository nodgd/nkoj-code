#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 500 + 5;
const int dx[4] = {-1, 1, 0, 0}, dy[4] = {0, 0, -1, 1};

int N, M, A, B;
int a[MAX_N][MAX_N];
queue<int> q;

int main() {
    scanf("%d%d%d%d", &N, &M, &A, &B);
    for (int i = 1; i <= A; i ++) {
        int x, y;
        scanf("%d%d", &x, &y);
        if (x < 1 || x > N || y < 1 || y > M) {
            fprintf(stderr, "A: i=%d: x=%d,y=%d\n", i, x, y);
        }
        a[x][y] = 1;
        q.push(x << 10 | y);
    }
    while (q.size()) {
        int x = q.front() >> 10, y = q.front() & 1023;
        q.pop();
        for (int d = 0; d < 4; d ++) {
            int nx = x + dx[d], ny = y + dy[d];
            if (1 <= nx && nx <= N && 1 <= ny && ny <= M && !a[nx][ny]) {
                a[nx][ny] = a[x][y] + 1;
                q.push(nx << 10 | ny);
            }
        }
    }
    for (int i = 1; i <= B; i ++) {
        int x, y;
        scanf("%d%d", &x, &y);
        if (x < 1 || x > N || y < 1 || y > M) {
            fprintf(stderr, "B: i=%d: x=%d,y=%d\n", i, x, y);
        }
        printf("%d\n", a[x][y] - 1);
    }
    return 0;
}