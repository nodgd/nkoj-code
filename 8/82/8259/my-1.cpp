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
const int MAX_SEG = 1 << 19 | 5;

int N, A, ans;
int a[MAX_N], ar[MAX_N], anext[MAX_N], alast[MAX_N];
struct Node {
    int max, lazy;
} node[MAX_SEG];

void segment_modify(int i, int l, int r, int ml, int mr, int mv) {
    if (ml <= l && r <= mr) { node[i].max += mv, node[i].lazy += mv; return; }
    int mid = l + r >> 1;
    if (ml <= mid) segment_modify(i << 1, l, mid, ml, mr, mv);
    if (mid + 1 <= mr) segment_modify(i << 1 | 1, mid + 1, r, ml, mr, mv);
    node[i].max = max(node[i << 1].max, node[i << 1 | 1].max) + node[i].lazy;
}

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        ar[i] = a[i] = read_int();
    }
    sort(ar + 1, ar + 1 + N);
    A = unique(ar + 1, ar + 1 + N) - ar - 1;
    for (int i = 1; i <= N; i ++) {
        a[i] = lower_bound(ar + 1, ar + 1 + A, a[i]) - ar;
        anext[i] = alast[a[i]], alast[a[i]] = i;
        int j = anext[i], k = anext[j], l = anext[k];
        if (j) segment_modify(1, 1, N, k + 1, j, 1);
        if (k) segment_modify(1, 1, N, l + 1, k, -1);
        ans = max(ans, node[1].max);
    }
    printf("%d\n", ans);
    return 0;
}