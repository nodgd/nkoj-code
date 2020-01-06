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

const int MAX_N = 1000000 + 5;
const int MAX_SEG = 30000000 + 5;

int N, M, NA, A, B, C, last_ans;
int a[MAX_N], aa[MAX_N], root[MAX_N], total_node;

struct SegmentNode {
    int cnt, son[2];
};
SegmentNode node[MAX_SEG];

void segment_add(int &i, int l, int r, int x) {
    node[++ total_node] = node[i];
    node[i = total_node].cnt ++;
    if (l == r) {
        return;
    }
    int mid = l + r >> 1;
    if (x <= mid) {
        segment_add(node[i].son[0], l, mid, x);
    } else {
        segment_add(node[i].son[1], mid + 1, r, x);
    }
}

int segment_query_rank(int L, int R, int x) {
    int iL = root[L - 1];
    int iR = root[R];
    int l = 1, r = NA, k = 0;
    while (l < r) {
        int mid = l + r >> 1;
        if (x < aa[mid + 1]) {
            iL = node[iL].son[0];
            iR = node[iR].son[0];
            r = mid;
        } else {
            k += node[node[iR].son[0]].cnt -
                 node[node[iL].son[0]].cnt;
            iL = node[iL].son[1];
            iR = node[iR].son[1];
            l = mid + 1;
        }
    }
    if (x >= aa[l]) {
        k += node[iR].cnt - node[iL].cnt;
    }
    return k;
}

int query_rank(int k, int l, int r, int x) {
    int ans = 0;
    if (r <= k) {
        ans = segment_query_rank(1, k, x);
        ans = max(min(ans - l + 1, r - l + 1), 0);
    } else if (l <= k) {
        ans = segment_query_rank(1, k, x);
        ans = max(ans - l + 1, 0);
        ans += segment_query_rank(k + 1, r, x);
    } else {
        ans = segment_query_rank(l, r, x);
    }
    return ans;
}

int main() {
    N = read_int();
    M = read_int();
    A = read_int();
    B = read_int();
    C = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
        aa[i] = a[i];
    }
    sort(aa + 1, aa + 1 + N);
    NA = unique(aa + 1, aa + 1 + N) - aa - 1;
    for (int i = 1; i <= N; i ++) {
        a[i] = lower_bound(aa + 1, aa + 1 + NA, a[i]) - aa;
    }
    for (int i = 1; i <= N; i ++) {
        root[i] = root[i - 1];
        segment_add(root[i], 1, NA, a[i]);
    }
    for (int i = 1; i <= M; i ++) {
        int k = read_int();
        int l = read_int();
        int r = read_int();
        int x = read_int();
        k = (k + last_ans) % N + 1;
        l = (l + last_ans) % N + 1;
        r = (r + last_ans) % N + 1;
        x = (x + 1ll * A * last_ans + B) % C;
        if (l > r) {
            swap(l, r);
        }
        last_ans = query_rank(k, l, r, x);
        write_int(last_ans);
        write_char('\n');
    }
    write_flush();
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}