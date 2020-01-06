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
const int MAX_SEG = 20000000 + 5;

int N, M, A;
int a[MAX_N], root[MAX_N], total_node;

struct SegmentNode {
    int cnt, son[2];
};
SegmentNode node[MAX_SEG];

void segment_add(int &i, int l, int r, int pos, int val) {
    i = i ? i : ++ total_node;
    node[i].cnt += val;
    if (l == r) {
        return;
    }
    int mid = l + r >> 1;
    if (pos <= mid) {
        segment_add(node[i].son[0], l, mid, pos, val);
    } else {
        segment_add(node[i].son[1], mid + 1, r, pos, val);
    }
}

int query_kth(int L, int R, int k) {
    int nR = 0, nL = 0, iR[20], iL[20];
    for (int j = R; j >= 1; j -= j & -j) {
        iR[++ nR] = root[j];
    }
    for (int j = L - 1; j >= 1; j -= j & -j) {
        iL[++ nL] = root[j];
    }
    for (; nL && nR && iR[nR] == iL[nL]; nR --, nL --);
    int l = 0, r = A;
    while (l < r) {
        int mid = l + r >> 1;
        int r_cnt = 0, c;
        for (int j = 1; j <= nR; j ++) {
            r_cnt += node[node[iR[j]].son[1]].cnt;
        }
        for (int j = 1; j <= nL; j ++) {
            r_cnt -= node[node[iL[j]].son[1]].cnt;
        }
        if (k <= r_cnt) {
            c = 1;
            l = mid + 1;
        } else {
            c = 0;
            r = mid;
            k -= r_cnt;
        }
        for (int j = 1; j <= nR; j ++) {
            iR[j] = node[iR[j]].son[c];
        }
        for (int j = 1; j <= nL; j ++) {
            iL[j] = node[iL[j]].son[c];
        }
    }
    return l;
}

int main() {
    N = read_int();
    M = read_int();
    A = N + N;
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int() + N;
        for (int j = i; j <= N; j += j & -j) {
            segment_add(root[j], 0, A, a[i], 1);
        }
    }
    for (int i = 1; i <= M; i ++) {
        int op = read_int();
        if (op == 2) {
            int k = read_int();
            int t = read_int() + N;
            for (int j = k; j <= N; j += j & -j) {
                segment_add(root[j], 0, A, a[k], -1);
                segment_add(root[j], 0, A, t, 1);
            }
            a[k] = t;
        } else {
            int l = read_int();
            int r = read_int();
            int k = read_int();
            int res = query_kth(l, r, k);
            printf("%d\n", res - N);
        }
    }
    return 0;
}