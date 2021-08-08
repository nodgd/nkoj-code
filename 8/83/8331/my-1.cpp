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

const int MAX_N = 200000 + 5;

struct Point {
    int x, y, i;
    Point() : x(0), y(0), i(0) {}
    Point(int x_, int y_) : x(x_), y(y_), i(0) {}
    bool operator < (const Point &b) const {
        return x < b.x || x == b.x && y < b.y;
    }
};

int N;
Point p[MAX_N];
int fath[MAX_N], plr[MAX_N];
set<Point> q;

int get_one(int x, int y) {
    int i = lower_bound(p, p + N, Point(x, y)) - p;
    return i < N && p[i].x == x && p[i].y == y ? i : -1;
}
bool check_bfs() {
    static int q[MAX_N], vis[MAX_N], head, tail;
    const int dx[] = {-2, 2, 0, 0}, dy[] = {0, 0, -2, 2};
    q[0] = 0, vis[0] = 1, head = 0, tail = 1;
    while (head != tail) {
        int i = q[head ++];
        for (int d = 0; d < 4; d ++) {
            int j = get_one(p[i].x + dx[d], p[i].y + dy[d]);
            if (j != -1 && !vis[j]) vis[j] = 1, q[tail ++] = j;
        }
    }
    return head == N;
}
int get_fath(int i) {
    return fath[i] == i ? i : fath[i] = get_fath(fath[i]);
}
void connect(int j, int i, int d) {
    Point t;
    if (p[j].x == p[i].x) {
        t = Point(p[j].x + d, p[j].y + 1);
        if (q.find(t) != q.end()) t.x = p[j].x - d;
        // if (q.find(t) != q.end()) return;
    } else {
        t = Point(p[j].x + 1, p[j].y + d);
        if (q.find(t) != q.end()) t.y = p[j].y - d;
        // if (q.find(t) != q.end()) return;
    }
    printf("%d %d %d %d\n", p[j].i, p[i].i, t.x, t.y);
    q.insert(t), fath[get_fath(j)] = get_fath(i);
}
void solve() {
    for (int i = 0; i < N; i ++) fath[i] = i;
    printf("%d\n", N - 1);
    for (int l = 0, r; l < N; l = r + 1) {
        for (r = l; p[r + 1].x == p[r].x && p[r + 1].y == p[r].y + 2; r ++);
        plr[l] = plr[r] = 1;
        // printf("l=%d, r=%d\n", l, r);
        for (int i = l + 1; i <= r; i ++) fath[i] = l;
        for (int i = l; i <= r; i ++) {
            int j = get_one(p[i].x - 2, p[i].y);
            // printf("    i=%d, j=%d\n", i, j);
            if (j != -1 && get_fath(j) != get_fath(i) && plr[j]) {
                connect(j, i, i < r ? -1 : 1);
            }
        }
        for (int i = l; i <= r; i ++) {
            int j = get_one(p[i].x - 2, p[i].y);
            // printf("    i=%d, j=%d\n", i, j);
            if (j != -1 && get_fath(j) != get_fath(i)) {
                connect(j, i, i < r ? -1 : 1);
            }
        }
        for (int i = l; i < r; i ++) connect(i, i + 1, -1);
    }
}

int main() {
    scanf("%s");
    N = read_int();
    for (int i = 0; i < N; i ++) {
        p[i].x = read_int();
        p[i].y = read_int();
        p[i].i = i;
    }
    sort(p, p + N);
    if (!check_bfs()) return printf("0\n"), 0;
    solve();
    return 0;
}