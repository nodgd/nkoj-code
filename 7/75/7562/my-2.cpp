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
inline int read_string(char* s) {
    char* s0 = s;
    for (char ch = read_char(); ch > ' '; ch = read_char()) {
        *s ++ = ch;
    }
    return s - s0;
}

const int MAX_N = 200000 + 5;

int N, M;
int lh[MAX_N], lt[MAX_N], total_node;
struct Node {
    int n, c, l, r;
} node[MAX_N << 1];

inline void link_two(int i, int j) {
    (!node[i].l ? node[i].l : node[i].r) = j;
    (!node[j].l ? node[j].l : node[j].r) = i;
}
inline void break_two(int i, int j) {
    (node[i].l == j ? node[i].l : node[i].r) = 0;
    (node[j].l == i ? node[j].l : node[j].r) = 0;
}

int main() {
    N = read_int();
    M = read_int();
    while (M --) {
        char op[10];
        read_string(op);
        if (op[2] == 's') {
            int k = ++ total_node;
            node[k].n = read_int();
            node[k].c = read_int();
            int z = read_int();
            if (!lh[z]) {
                lh[z] = lt[z] = k;
            } else {
                link_two(k, lh[z]);
                lh[z] = k;
            }
        } else if (op[2] == 'p') {
            int x = read_int();
            int y = read_int();
            int res = -1;
            while (x) {
                int k = lh[y];
                res = node[k].c;
                if (x < node[k].n) {
                    node[k].n -= x;
                    x = 0;
                } else {
                    x -= node[k].n;
                    if (k == lt[y]) {
                        lh[y] = lt[y] = 0;
                    } else {
                        lh[y] = node[k].l + node[k].r;
                        break_two(k, lh[y]);
                    }
                }
            }
            printf("%d\n", res);
        } else {
            int x = read_int();
            int y = read_int();
            if (lh[x]) {
                if (lh[y]) {
                    link_two(lh[x], lh[y]);
                    lh[y] = lt[x];
                } else {
                    lh[y] = lt[x];
                    lt[y] = lh[x];
                }
                lt[x] = lh[x] = 0;
            }
        }
    }
    return 0;
}