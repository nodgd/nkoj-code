#include <stdio.h>
#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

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
inline void write_int64(i64 x) {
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

typedef pair<int, int> Pii;

const int MAX_N = 100000 + 5;
const int MAX_SEG = 20000000 + 5;

int M, N, P;
i64 last_ans = 1;
Pii task[MAX_N << 1];
int root[MAX_N], total_node;

struct SegmentNode {
    i64 cnt: 20;
    i64 sum: 44;
    int son[2];
};

SegmentNode node[MAX_SEG];

void segment_add(int &i, int l, int r, int p, int v) {
    node[++ total_node] = node[i];
    node[i = total_node].cnt += v;
    node[i].sum += p * v;
    if (l == r) {
        return;
    }
    int mid = l + r >> 1;
    if (p <= mid) {
        segment_add(node[i].son[0], l, mid, p, v);
    } else {
        segment_add(node[i].son[1], mid + 1, r, p, v);
    }
}

i64 segment_query(int x, int k) {
    int i = root[x];
    i64 res = 0;
    int l = 1, r = P;
    if (node[i].cnt <= k) {
        return node[i].sum;
    }
    while (l < r) {
        if (k <= node[node[i].son[0]].cnt) {
            i = node[i].son[0];
            r = l + r >> 1;
        } else {
            res += node[node[i].son[0]].sum;
            k -= node[node[i].son[0]].cnt;
            i = node[i].son[1];
            l = l + r + 2 >> 1;
        }
    }
    res += 1ll * k * l;
    return res;
}

int main() {
    M = read_int();
    N = read_int();
    for (int i = 1, j = 1; i <= M; i ++) {
        int s = read_int();
        int e = read_int();
        int p = read_int();
        P = P < p ? p : P;
        task[j ++] = make_pair(s, p);
        task[j ++] = make_pair(e + 1, -p);
    }
    M <<= 1;
    sort(task + 1, task + 1 + M);
    for (int i = 1, j = 1; i <= N; i ++) {
        root[i] = root[i - 1];
        for (; j <= M && task[j].first == i; j ++) {
            int p = task[j].second, pp = abs(p);
            segment_add(root[i], 1, P, pp, p / pp);
        }
    }
    for (int i = 1; i <= N; i ++) {
        int x = read_int();
        int a = read_int();
        int b = read_int();
        int c = read_int();
        int k = (last_ans * a + b) % c + 1;
        last_ans = segment_query(x, k);
        write_int64(last_ans);
        write_char('\n');
    }
    write_flush();
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}