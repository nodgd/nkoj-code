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
inline void write_string(const char* s) {
    for (; *s; write_char(*s ++));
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

int R, C, M;

namespace Task1 {
    typedef unsigned short u16;

    const int MAX_R = 200 + 5;
    const int MAX_A = 1000 + 5;

    int A, a[MAX_R][MAX_R];
    u16 cnt[MAX_R][MAX_R][MAX_A];

    void main() {
        for (int i = 1; i <= R; i ++) {
            for (int j = 1; j <= C; j ++) {
                a[i][j] = read_int();
                A = A < a[i][j] ? a[i][j] : A;
            }
        }
        for (int i = 1; i <= R; i ++) {
            auto ci = cnt[i];
            auto ci1 = cnt[i - 1];
            for (int j = 1; j <= C; j ++) {
                register int aij = a[i][j];
                register auto cij = ci[j];
                register auto cij1 = ci[j - 1];
                register auto ci1j = ci1[j];
                register auto ci1j1 = ci1[j - 1];
                for (register int k = 1; k <= A; k ++) {
                    cij[k] = cij1[k] + ci1j[k] - ci1j1[k] + (aij == k);
                }
                a[i][j] += a[i][j - 1] + a[i - 1][j] - a[i - 1][j - 1];
            }
        }
        for (int i = 1; i <= M; i ++) {
            int x1 = read_int() - 1;
            int y1 = read_int() - 1;
            int x2 = read_int();
            int y2 = read_int();
            int h = read_int();
            if (h > a[x2][y2] - a[x2][y1] - a[x1][y2] + a[x1][y1]) {
                write_string("Poor QLW\n");
            } else {
                register auto c22 = cnt[x2][y2];
                register auto c21 = cnt[x2][y1];
                register auto c12 = cnt[x1][y2];
                register auto c11 = cnt[x1][y1];
                register int res = 0;
                for (register int k = A; k >= 1 && h > 0; k --) {
                    register int c = c22[k] - c21[k] - c12[k] + c11[k];
                    res += h <= c * k ? (h - 1 + k) / k : c;
                    h -= c * k;
                }
                write_int(res);
                write_char('\n');
            }
        }
    }
}

namespace Task2 {
    const int MAX_C = 500000 + 5;
    const int MAX_SEG = 6000000 + 5;

    int A, a[MAX_C];
    int root[MAX_C], total_node;

    struct SegmentNode {
        int cnt, sum, son[2];
    };
    SegmentNode node[MAX_SEG];

    void segment_add(int *i, int a) {
        register int l = 1, r = A;
        while (1) {
            register int j = ++ total_node;
            node[j] = node[*i];
            node[j].cnt ++;
            node[j].sum += a;
            *i = j;
            if (l == r) {
                break;
            }
            register int mid = l + r >> 1;
            i = &node[j].son[a > mid];
            l = a <= mid ? l : mid + 1;
            r = a <= mid ? mid : r;
        }
    }

    int segment_query(int L, int R, int h) {
        int iL = root[L - 1], iR = root[R];
        int l = 1, r = A, res = 0;
        while (l < r) {
            int r_sum = node[node[iR].son[1]].sum -
                        node[node[iL].son[1]].sum;
            if (h <= r_sum) {
                iL = node[iL].son[1];
                iR = node[iR].son[1];
                l = l + r + 2 >> 1;
            } else {
                res += node[node[iR].son[1]].cnt
                     - node[node[iL].son[1]].cnt;
                h -= r_sum;
                iL = node[iL].son[0];
                iR = node[iR].son[0];
                r = l + r >> 1;
            }
        }
        res += (h - 1) / l + 1;
        return res;
    }

    void main() {
        for (int i = 1; i <= C; i ++) {
            a[i] = read_int();
            A = A < a[i] ? a[i] : A;
        }
        for (int i = 1; i <= C; i ++) {
            root[i] = root[i - 1];
            segment_add(&root[i], a[i]);
            a[i] += a[i - 1];
        }
        for (int i = 1; i <= M; i ++) {
            int x1 = read_int();
            int y1 = read_int();
            int x2 = read_int();
            int y2 = read_int();
            int h = read_int();
            if (a[y2] - a[y1 - 1] < h) {
                write_string("Poor QLW\n");
            } else {
                int res = segment_query(y1, y2, h);
                write_int(res);
                write_char('\n');
            }
        }
    }
}

int main() {
    R = read_int();
    C = read_int();
    M = read_int();
    if (R > 1) {
        Task1::main();
    } else {
        Task2::main();
    }
    write_flush();
    return 0;
}