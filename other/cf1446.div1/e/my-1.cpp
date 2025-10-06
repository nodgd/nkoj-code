#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 500 + 5;

int N, X, Y;
char a[MAX_N][MAX_N][2];
int ans;
queue<int> q;

int get(int x, int y) {
    if (x < 0 || x > X) return 0;
    if (y < 0 || y > Y) return 0;
    return a[x >> 1][y][x & 1];
}
void check_add(int x, int y) {
    if (x < 0 || x > X) return;
    if (y < 0 || y > Y) return;
    if (a[x >> 1][y][x & 1]) return;
    int t = 0;
    t += get(x + 1, y);
    t += get(x - 1, y);
    t += x & 1 ? get(x - 1, y + 1) : get(x + 1, y - 1);
    if (t < 2) return;
    ans ++;
    a[x >> 1][y][x & 1] = 1;
    q.push(x << 10 | y);
}
void check_remove(int x, int y) {
    if (x < 0 || x > X) return;
    if (y < 0 || y > Y) return;
    if (!a[x >> 1][y][x & 1]) return;
    int t = 0;
    t += get(x + 1, y);
    t += get(x - 1, y);
    t += x & 1 ? get(x - 1, y + 1) : get(x + 1, y - 1);
    if (t > 1) return;
    ans ++;
    a[x >> 1][y][x & 1] = 0;
    q.push(x << 10 | y);
}

int main() {
    scanf("%d", &N);
    for (int i = 1, x, y; i <= N; i ++) {
        scanf("%d%d", &x, &y);
        a[x >> 1][y][x & 1] = 1;
        X = max(X, x | 1);
        Y = max(Y, y);
        q.push(x << 10 | y);
    }
    while (!q.empty()) {
        int x = q.front() >> 10;
        int y = q.front() & 1023;
        q.pop();
        check_add(x + 1, y);
        check_add(x - 1, y);
        x & 1 ? 
        check_add(x - 1, y + 1) : 
        check_add(x + 1, y - 1);
    }
    for (int x = 0; x <= X; x ++) {
        for (int y = 0; y <= Y; y ++) {
            if (!a[x >> 1][y][x & 1]) {
                q.push(x << 10 | y);
            }
        }
    }
    while (!q.empty()) {
        int x = q.front() >> 10;
        int y = q.front() & 1023;
        q.pop();
        check_remove(x + 1, y);
        check_remove(x - 1, y);
        x & 1 ? 
        check_remove(x - 1, y + 1) : 
        check_remove(x + 1, y - 1);
    }
    int c = 0;
    for (int x = 0; x <= X; x ++) {
        for (int y = 0; y <= Y; y ++) {
            c += a[x >> 1][y][x & 1];
        }
    }
    if (c) {
        printf("SICK\n");
    } else {
        printf("RECOVERED\n%d\n", ans);
    }
    return 0;
}