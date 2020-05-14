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
const int MAX_M = 200000 + 5;
const int MAX_T = 100000 + 5;
const int MAX_SEG = 1 << 18 | 5;

int N, M, T;
struct Edge {
    int x, y;
} e[MAX_M];
vector<int> seg[MAX_SEG];

struct UnionSet {
    int fath[MAX_N], dis[MAX_N], size[MAX_N], ans;
    int s[MAX_N], top;
    void init() {
        ans = 1;
        for (int i = 1; i <= N; i ++) {
            fath[i] = i;
            dis[i] = 0;
            size[i] = 1;
        }
    }
    void get_fath(int &fx, int &dx) {
        while (fx != fath[fx]) {
            dx ^= dis[fx];
            fx = fath[fx];
        }
    }
    void merge(int x, int y) {
        if (ans == 0) {
            return;
        }
        int fx = x, dx = 0, fy = y, dy = 0;
        get_fath(fx, dx);
        get_fath(fy, dy);
        if (fx != fy) {
            swap(fx, size[fx] < size[fy] ? fy : fx);
            fath[fx] = fy;
            dis[fx] = dx ^ dy ^ 1;
            size[fy] += size[fx];
            s[top ++] = fx;
        } else if (dx ^ dy ^ 1) {
            s[top ++] = -1;
            ans = 0;
        }
    }
    void back_to(int t) {
        while (top > t) {
            int x = s[-- top];
            if (x == -1) {
                ans = 1;
            } else {
                int y = fath[x];
                size[y] -= size[x];
                fath[x] = x;
                dis[x] = 0;
            }
        }
    }
} U;

void segment_insert(int i, int l, int r, int ql, int qr, int qe) {
    if (ql <= l && r <= qr) {
        seg[i].push_back(qe);
        return;
    }
    int mid = l + r >> 1;
    if (ql <= mid) {
        segment_insert(i << 1, l, mid, ql, qr, qe);
    }
    if (mid + 1 <= qr) {
        segment_insert(i << 1 | 1, mid + 1, r, ql, qr, qe);
    }
}

void segment_solve(int i, int l, int r) {
    int top = U.top;
    for (int j: seg[i]) {
        U.merge(e[j].x, e[j].y);
    }
    if (l == r) {
        printf(U.ans ? "Yes\n" : "No\n");
    } else if (!U.ans) { 
        for (int j = l; j <= r; j ++) {
           printf("No\n");
        }
    } else {
        int mid = l + r >> 1;
        segment_solve(i << 1, l, mid);
        segment_solve(i << 1 | 1, mid + 1, r);
    }
    U.back_to(top);
}

int main() {
    N = read_int();
    M = read_int();
    T = read_int();
    for (int i = 1; i <= M; i ++) {
        e[i].x = read_int();
        e[i].y = read_int();
        int l = read_int() + 1;
        int r = read_int();
        if (l <= r) {
            segment_insert(1, 1, T, l, r, i);
        }
    }
    U.init();
    segment_solve(1, 1, T);
    return 0;
}