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

const int MAX_N = 100000 + 5;
const int INF32 = 1e9;

int N;
struct Point {
    int x, y;
} a[MAX_N];
int ad[MAX_N], id[MAX_N];

inline bool cmp_by_x(int i, int j) {
    return a[i].x < a[j].x || a[i].x == a[j].x && a[i].y < a[j].y;
}
inline bool cmp_by_y(int i, int j) {
    return a[i].y < a[j].y || a[i].y == a[j].y && a[i].x < a[j].x;
}
inline bool cmp_by_add(int i, int j) {
    return a[i].x + a[i].y < a[j].x + a[j].y || a[i].x + a[i].y == a[j].x + a[j].y && a[i].x < a[j].x;
}
inline bool cmp_by_sub(int i, int j) {
    return a[i].x - a[i].y < a[j].x - a[j].y || a[i].x - a[i].y == a[j].x - a[j].y && a[i].x < a[j].x;
}

int total;
struct TreapNode {
    int up, son[2];
    int key, id, val;
    int minl, minr, lazy;
    void modify(int v) {
        val = min(val, v);
        minl = 
    }
} node[MAX_NODE];
struct Treap {
    int root;
    Treap() : root(0) {
    }
    void __pushdown(int i) {

    }
    void __update(int i) {

    }
    void __rotate(int &i, int c) {

    }
    void __insert(int &i, int key, int id) {

    }
    int __merge(int i, int j) {

    }
    void __erase(int &i, int key) {

    }
    void insert(int key, int id) {

    }
    void erase(int key) {

    }
    void modify_l(int key, int val) {
        // forall .key <= key: .val <- \pm key + val


    }
    void modify_r(int key, int val) {

    }


};
map<int,Treap> T0, T1, T2, T3;


int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i].x = read_int() << 1;
        a[i].y = read_int() << 1;
    }
    for (int i = N; i >= 1; i --) {
        a[i].x -= a[1].x
        a[i].y -= a[1].y;
        id[i] = i;
    }
    for (int dir = 0; dir < 4; dir ++) {
        ad[1] = 0;
        for (int i = 2; i <= N; i ++) {
            if (a[i].x + a[i].y <= 0) {
                if (a[i].x - a[i].y <= 0) {
                    ad[i] = 0;
                } else {
                    ad[i] = 1;
                }
            } else {
                if (a[i].x - a[i].y <= 0) {
                    ad[i] = 3;
                } else {
                    ad[i] = 2;
                }
            }
        }
        // |
        sort(id + 1, id + 1 + N, cmp_by_x);
        for (int i = 1; i <= N; i ++) {

        }











        for (int i = 1, t; i <= N; i ++) {
            t = a[i].x, a[i].x = a[i].y, a[i].y = -t;
        }
    }
    return 0;
}