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

const int MAX_N = 100000 + 5;
const int MAX_Q = 1000000 + 5;
const int MAX_SEG = 10000000 + 5;

int N, Q;
int a[MAX_N], anext[MAX_N], alast[MAX_N];

struct Query {
    int l, r, vl, vr, next;
};

Query q[MAX_Q];
int qlast[MAX_N], qans[MAX_Q][3];

void solve_task_1() {
    static int c[MAX_N];
    for (int i = 1; i <= Q; i ++) {
        q[i].next = qlast[q[i].r];
        qlast[q[i].r] = i;
    }
    for (int r = 1; r <= N; r ++) {
        for (int j = a[r]; j <= N; j += j & -j) {
            c[j] ++;
        }
        for (int i = qlast[r]; i; i = q[i].next) {
            int res = 0;
            for (int j = q[i].vr; j >= 1; j -= j & -j) {
                res += c[j];
            }
            for (int j = q[i].vl - 1; j >= 1; j -= j & -j) {
                res -= c[j];
            }
            qans[i][0] = res;
        }
    }
    for (int i = 1; i <= N; i ++) {
        qlast[i] = 0;
    }
    for (int i = 1; i <= Q; i ++) {
        q[i].next = qlast[q[i].l];
        qlast[q[i].l] = i;
    }
    for (int l = N; l >= 1; l --) {
        for (int j = a[l]; j <= N; j += j & -j) {
            c[j] --;
        }
        for (int i = qlast[l]; i; i = q[i].next) {
            int res = 0;
            for (int j = q[i].vr; j >= 1; j -= j & -j) {
                res += c[j];
            }
            for (int j = q[i].vl - 1; j >= 1; j -= j & -j) {
                res -= c[j];
            }
            qans[i][1] = res;
        }
    }
}

int B, BN, b[MAX_N], bi[MAX_N], bb[MAX_N], bc[MAX_N], ba[MAX_N], bv[MAX_N];

struct SegmentNode {
    int cnt, son[2];
};

int seg_root[MAX_N], total_node;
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

int segment_query(int i, int l, int r, int vl, int vr) {
    if (!node[i].cnt || vl <= l && r <= vr) {
        return node[i].cnt;
    }
    int mid = l + r >> 1, res = 0;
    if (vl <= mid) {
        res += segment_query(node[i].son[0], l, mid, vl, vr);
    }
    if (mid + 1 <= vr) {
        res += segment_query(node[i].son[1], mid + 1, r, vl, vr);
    }
    return res;
}

void solve_task_2() {
    for (int i = 1; i <= N; i ++) {
        bc[a[i]] ++;
    }
    B = 0;
    for (int i = 1; i <= N; i ++) {
        if (bc[a[i]] >= 2) {
            bb[++ B] = a[i];
        }
    }
    sort(bb + 1, bb + 1 + B);
    B = unique(bb + 1, bb + 1 + B) - bb - 1;
    BN = 0;
    for (int i = 1; i <= N; i ++) {
        if (bc[a[i]] >= 2) {
            b[++ BN] = lower_bound(bb + 1, bb + 1 + B, a[i]) - bb;
            bi[BN] = i;
        }
    }
    for (int i = 1; i <= N; i ++) {
        ba[i] = ba[i - 1] + (bc[a[i]] >= 2);
    }
    for (int i = 1; i <= B; i ++) {
        bv[bb[i]] = i;
    }
    for (int i = 1; i <= N; i ++) {
        bv[i] = bv[i] ? bv[i] : bv[i - 1];
    }
    for (int i = 1; i <= N; i ++) {
        qlast[i] = 0;
    }
    for (int i = 1; i <= Q; i ++) {
        int l = ba[q[i].l - 1] + 1;
        q[i].next = qlast[l];
        qlast[l] = i;
    }
    for (int l = BN; l >= 1; l --) {
        if (anext[bi[l]] <= N) {
            int ne = ba[anext[bi[l]]];
            for (int j = ne; j <= BN; j += j & -j) {
                segment_add(seg_root[j], 1, B, b[l], 1);
            }
        }
        for (int i = qlast[l]; i; i = q[i].next) {
            int r = ba[q[i].r], res = 0;
            int vl = bv[q[i].vl - 1] + 1, vr = bv[q[i].vr];
            if (vl <= vr) {
                for (int j = r; j >= l; j -= j & -j) {
                    res += segment_query(seg_root[j], 1, B, vl, vr);
                }
            }
            qans[i][2] = res;
        }
    }
}

int main() {
    N = read_int();
    Q = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
        alast[i] = N + 1;
    }
    for (int i = N; i >= 1; i --) {
        anext[i] = alast[a[i]];
        alast[a[i]] = i;
    }
    for (int i = 1; i <= Q; i ++) {
        q[i].l = read_int();
        q[i].r = read_int();
        q[i].vl = read_int();
        q[i].vr = read_int();
    }
    solve_task_1();
    solve_task_2();
    for (int i = 1; i <= Q; i ++) {
        write_int(qans[i][0] - qans[i][1]);
        write_char(' ');
        write_int(qans[i][0] - qans[i][1] - qans[i][2]);
        write_char('\n');
    }
    write_flush();
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}