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
const int MAX_SEG = 2000000 + 5;

int N, M, A;
int a[MAX_N], aa[MAX_N];
int root[MAX_N], total_node;

struct SegmentNode{
    int cnt, son[2];
};
SegmentNode node[MAX_SEG];

void segment_modify(int &i, int l, int r, int x) {
    node[++ total_node] = node[i];
    i = total_node;
    node[i].cnt ++;
    if (l == r) {
        return;
    }
    int mid = l + r >> 1;
    if (x <= mid) segment_modify(node[i].son[0], l, mid, x);
    else segment_modify(node[i].son[1], mid + 1, r, x);
}

int query_kth(int L, int R, int k) {
    int iL = root[L - 1];
    int iR = root[R];
    int l = 1, r = A;
    while (l < r) {
        int mid = l + r >> 1;
        int l_cnt = node[node[iR].son[0]].cnt - 
                    node[node[iL].son[0]].cnt;
        if (k <= l_cnt) {
            iL = node[iL].son[0];
            iR = node[iR].son[0];
            r = mid;
        } else {
            iL = node[iL].son[1];
            iR = node[iR].son[1];
            k -= l_cnt;
            l = mid + 1;
        }
    }
    return l;
}

int main() {
    N = read_int();
    M = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
        aa[i] = a[i];
    }
    sort(aa + 1, aa + 1 + N);
    A = unique(aa + 1, aa + 1 + N) - aa - 1;
    for (int i = 1; i <= N; i ++) {
        a[i] = lower_bound(aa + 1, aa + 1 + A, a[i]) - aa;
        root[i] = root[i - 1];
        segment_modify(root[i], 1, A, a[i]);
    }
    for (int i = 1; i <= M; i ++) {
        int l = read_int();
        int r = read_int();
        int k = read_int();
        int res = query_kth(l, r, k);
        printf("%d\n", aa[res]);
    }
    return 0;
}