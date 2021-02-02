#include <bits/stdc++.h>

using namespace std;

const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, stdin), rp = rb, *rp ++) : *rp ++;
}
inline int read_int() {
    int x = 0;
    char ch = read_char(), flag = 0;
    while (ch != '-' && (ch < '0' || ch > '9')) {
        ch = read_char();
    }
    if (ch == '-') {
        flag = 1;
        ch = read_char();
    }
    for (x = 0; ch >= '0' && ch <= '9'; ch = read_char()) {
        x = x * 10 + (ch - '0');
    }
    return flag ? -x : x;
}

const int MAX_R = 1000 + 5;
const int dx[] = {-1, -1, -1, 0, 0, 1, 1, 1};
const int dy[] = {-1, 0, 1, -1, 1, -1, 0, 1};

int R, C, ans;
int mp[MAX_R][MAX_R];

void bfs(int x, int y) {
    mp[x][y] = 0;
    queue<int> q;
    q.push(x << 10 | y);
    while (!q.empty()) {
        x = q.front() >> 10;
        y = q.front() & 1023;
        q.pop();
        for (int i = 0; i < 8; i ++) {
            int xx = x + dx[i], yy = y + dy[i];
            if (mp[xx][yy]) {
                mp[xx][yy] = 0;
                q.push(xx << 10 | yy);
            }
        }
    }
}

int main() {
    R = read_int();
    C = read_int();
    for (int i = 1; i <= R; i ++) {
        for (int j = 1; j <= C; j ++) {
            mp[i][j] = read_int();
        }
    }
    for (int i = 1; i <= R; i ++) {
        for (int j = 1; j <= C; j ++) {
            if (mp[i][j]) {
                ans ++;
                bfs(i, j);
            }
        }
    }
    printf("%d\n", ans);
    return 0;
}