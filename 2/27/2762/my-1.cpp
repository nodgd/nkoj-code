#include <stdio.h>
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
const int MAX_SEG = 1 << 18 | 5;

int N, K, ans;
int Y, y[MAX_N];

struct Grass {
    int x, y, g;  //旋转后的x,y
    inline bool operator < (const Grass &g) const {
        return x < g.x;
    }
} a[MAX_N];

struct SegmentNode {
    int max, lazy;
} node[MAX_SEG];

void segment_add(int i, int l, int r, int yl, int yr, int av) {
    if (yl <= y[l] && y[r] <= yr) {
        node[i].max += av;
        node[i].lazy += av;
        return;
    }
    int mid = l + r >> 1;
    if (yl <= y[mid]) {
        segment_add(i << 1, l, mid, yl, yr, av);
    }
    if (y[mid + 1] <= yr) {
        segment_add(i << 1 | 1, mid + 1, r, yl, yr, av);
    }
    node[i].max = max(node[i << 1].max, node[i << 1 | 1].max) + node[i].lazy;
}

int main() {
    N = read_int();
    K = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i].g = read_int();
        int x = read_int();
        int y = read_int();
        a[i].x = y - x;
        a[i].y = y + x;
    }
    sort(a + 1, a + 1 + N);
    for (int i = 1; i <= N; i ++) {
        y[i] = a[i].y;
    }
    sort(y + 1, y + 1 + N);
    Y = unique(y + 1, y + 1 + N) - y - 1;
    K <<= 1;
    for (int i = 1, j = 1; i <= N; i ++) {
        segment_add(1, 1, Y, a[i].y, a[i].y + K, a[i].g);
        for (; j < i && a[j].x + K < a[i].x; j ++) {
            segment_add(1, 1, Y, a[j].y, a[j].y + K, -a[j].g);
        }
        ans = max(ans, node[1].max);
    }
    printf("%d\n", ans);
    return 0;
}