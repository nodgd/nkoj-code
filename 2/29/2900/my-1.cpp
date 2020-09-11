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
inline int read_dir() {
    char ch = read_char();
    for (; ch < 'A'; ch = read_char());
    return ch == 'R' ? 0 : ch == 'U' ? 1 : ch == 'L' ? 2 : 3;
}

const int MAX_N = 100000 + 5;
const int MAX_NODE = 400000 + 5;

int R, C, N, M, ans;
int a[MAX_N][4], rm[MAX_N];
struct Node {
    int x, y, c;
    inline bool operator < (const Node &b) const {
        return y < b.y;
    }
};
set<Node> sx[MAX_N], sy[MAX_N];

inline void insert_node(int x, int y, int c) {
    sx[x].insert((Node) {x, y, c});
    sy[y].insert((Node) {y, x, c});
}
inline void remove_node(int x, int y) {
    sx[x].erase((Node) {x, y, 0});
    sy[y].erase((Node) {y, x, 0});
}
inline bool check_empty(int x, int y) {
    auto it = sx[x].lower_bound((Node) {x, y, 0});
    return it == sx[x].end() || it->y != y;
}
inline Node get_node(int x, int y, int d) {
    if (d == 0 || d == 2) {
        auto it = sx[x].lower_bound((Node) {x, y, 0});
        if (d == 0) {
            return it == sx[x].end() ? (Node) {x, C + 1, 0} : *it;
        } else {
            return it == sx[x].begin() ? (Node) {x, 0, 0} : *-- it;
        }
    } else {
        auto it = sy[y].lower_bound((Node) {y, x, 0});
        if (d == 3) {
            return it == sy[y].end() ? (Node) {R + 1, y, 0} : (Node) {it->y, it->x, it->c};
        } else {
            return it == sy[y].begin() ? (Node) {0, y, 0} : (it --, (Node) {it->y, it->x, it->c});
        }
    }
}
bool check_remove(int x, int y, int a, int b) {
    if (check_empty(x, y)) {
        Node c = get_node(x, y, a);
        Node d = get_node(x, y, b);
        if (c.c && c.c == d.c) {
            ans ++;
            rm[c.c] = 1;
            remove_node(c.x, c.y);
            remove_node(d.x, d.y);
            return true;
        }
    }
    return false;
}

int main() {
    R = read_int();
    C = read_int();
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i][0] = read_int();
        a[i][1] = read_int();
        a[i][2] = read_int();
        a[i][3] = read_int();
        insert_node(a[i][0], a[i][1], i);
        insert_node(a[i][2], a[i][3], i);
    }
    M = read_int();
    for (int i = 1; i <= M; i ++) {
        int x = read_int();
        int y = read_int();
        int a = read_dir();
        int b = read_dir();
        check_remove(x, y, a, b);
    }
    printf("%d\n", ans);
    queue<int> q;
    for (int i = 1; i <= N; i ++) {
        q.push(i);
    }
    while (!q.empty()) {
        int i = q.front();
        q.pop();
        if (i && !rm[i]) {
            int x0 = a[i][0], y0 = a[i][1];
            int x1 = a[i][2], y1 = a[i][3];
            if (x0 > x1 || x0 == x1 && y0 > y1) {
                swap(x0, x1), swap(y0, y1);
            }
            if (x0 == x1) {
                check_remove(x0, y0 + 1, 0, 2);
            } else if (y0 == y1) {
                check_remove(x0 + 1, y0, 1, 3);
            } else {
                check_remove(x0, y1, y0 < y1 ? 2 : 0, 3) || 
                check_remove(x1, y0, 1, y0 < y1 ? 0 : 2);
            }
            if (rm[i]) {
                for (int d = 0; d < 4; d ++) {
                    q.push(get_node(x0, y0, d).c);
                    q.push(get_node(x1, y1, d).c);
                }
            }
        }
    }
    for (int i = 1; i <= N; i ++) {
        q.push(i);
    }
    while (!q.empty()) {
        int i = q.front();
        q.pop();
        if (i && !rm[i]) {
            int x0 = a[i][0], y0 = a[i][1];
            int x1 = a[i][2], y1 = a[i][3];
            if (x0 > x1 || x0 == x1 && y0 > y1) {
                swap(x0, x1), swap(y0, y1);
            }
            if (x0 == x1) {
                check_remove(x0, y0 + 1, 0, 2);
            } else if (y0 == y1) {
                check_remove(x0 + 1, y0, 1, 3);
            } else {
                check_remove(x0, y1, y0 < y1 ? 2 : 0, 3) || 
                check_remove(x1, y0, 1, y0 < y1 ? 0 : 2);
            }
            if (rm[i]) {
                for (int d = 0; d < 4; d ++) {
                    q.push(get_node(x0, y0, d).c);
                    q.push(get_node(x1, y1, d).c);
                }
            }
        }
    }
    printf("%d\n", ans);
    return 0;
}