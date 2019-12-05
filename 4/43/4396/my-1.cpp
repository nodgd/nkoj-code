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

const int MAX_SEG = 20000000;
const int MAX_M = 100000 + 5;

int N, M;
int ans[MAX_M];
struct SegmentNode {
    int cnt, ls, rs;
};
SegmentNode node[MAX_SEG];
int Root, total_node;

int segment_modify(int &i, int l, int r, int k) {
    i = i ? i : ++ total_node;
    if (l == r) {
        node[i].cnt = 0;
        return l;
    }
    int mid = l + r >> 1;
    int cnt_ls = node[i].ls ? node[node[i].ls].cnt : mid - l + 1;
    int res = 0;
    if (k <= cnt_ls) {
        res = segment_modify(node[i].ls, l, mid, k);
    } else {
        res = segment_modify(node[i].rs, mid + 1, r, k - cnt_ls);
    }
    node[i].cnt = (node[i].ls ? node[node[i].ls].cnt : mid - l + 1)
                + (node[i].rs ? node[node[i].rs].cnt : r - mid);
    return res;
}

int main() {
    N = read_int();
    M = read_int();
    for (int i = 1; i <= M; i ++) {
        int pos = read_int();
        ans[i] = segment_modify(Root, 1, N + M, pos);
        if (ans[i] > N) {
            ans[i] = ans[ans[i] - N];
        }
        printf("%d%c", ans[i], i < M ? ' ' : '\n');
    }
    return 0;
}