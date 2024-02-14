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

char wb[BUFFER_SIZE], *wp = wb;
inline void write_flush() {
    fwrite(wb, 1, wp - wb, stdout);
    wp = wb;
}
inline void write_char(char c) {
    *wp ++ = c;
    if (wp == wb + BUFFER_SIZE) {
        write_flush();
    }
}
inline void write_int(int x) {
    if (x == 0) {
        write_char('0');
    } else if (x < 0) {
        write_char('-');
        x = -x;
    }
    static char b[32], i;
    for (i = 1; x; i ++) {
        b[i] = x % 10 + '0';
        x /= 10;
    }
    for (i --; i; i --) {
        write_char(b[i]);
    }
}

typedef long long i64;
const int MAX_N = 100000 + 5;

struct Point {
    int x, y;
    Point() : x(0), y(0) {}
    Point(int x_, int y_) : x(x_), y(y_) {}
    bool operator == (const Point &b) const { return x == b.x && y == b.y; }
    bool operator < (const Point &b) const { return x < b.x || x == b.x && y < b.y; }
    Point operator - (const Point &b) const { return Point(x - b.x, y - b.y); }
    i64 operator * (const Point &b) const { return 1ll * x * b.y - 1ll * b.x * y; }
};

int N;
Point p[MAX_N << 1];
int g[MAX_N], ev[MAX_N << 1];

struct Node {
    int id;
    Node(int id_ = 0) : id(id_) {}
    bool operator < (const Node &t) const {
        Point &a = p[id << 1], &b = p[id << 1 | 1];
        Point &c = p[t.id << 1], &d = p[t.id << 1 | 1];
        if (a.x < c.x) return (b - a) * (c - a) > 0;
        if (a.x > c.x) return (d - c) * (a - c) < 0;
        return a.y < c.y;
    }
};
set<Node> S;

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        int j = i * 2, k = i * 2 + 1;
        p[j].x = read_int(), p[j].y = read_int();
        p[k].x = read_int(), p[k].y = read_int();
        if (p[k] < p[j]) swap(p[j], p[k]);
        ev[j] = j, ev[k] = k;
    }
    p[0] = Point(-2e7, 2e7);
    p[1] = Point(2e7, 2e7);
    sort(ev + 2, ev + 2 + N * 2, [] (int i, int j) {
        return p[i] < p[j];
    });

    S.insert(Node(0));
    for (int ii = 2, i; ii <= N * 2 + 1; ii ++) {
        i = ev[ii];
        if (~i & 1) {
            auto it = S.insert(Node(i >> 1)).first;
            int j = (++ it)->id;
            if (g[j]) {
                Point &a = p[g[j]], &b = p[i];
                write_int(a.x), write_char(' ');
                write_int(a.y), write_char(' ');
                write_int(b.x), write_char(' ');
                write_int(b.y), write_char('\n');
            }
            g[i >> 1] = g[j] = i;
        } else {
            auto it = S.find(Node(i >> 1)), it_ = it;
            int j = (++ it_)->id;
            g[j] = i;
            S.erase(it);
        }
    }
    write_flush();
    return 0;
}