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

const int MAX_N = 2000000 + 5;

struct StackNode {
    int v, d;
};

StackNode node[MAX_N];
int Q, total_node, last_ans;
int s_top[MAX_N];

int main() {
    Q = read_int();
    for (int i = 1; i <= Q; i ++) {
        int op = read_int() + last_ans & 3;
        int x = read_int();
        if (op == 1) {
            int j = ++ total_node;
            node[j].v = x ^ last_ans;
            node[j].d = s_top[i - 1];
            s_top[i] = j;
        } else if (op == 2) {
            int j = s_top[i - 1];
            if (j != 0) {
                write_int(node[j].v);
                write_char('\n');
                s_top[i] = node[j].d;
            } else {
                s_top[i] = j;
            }
        } else if (op == 3) {
            int k = (x + last_ans) % i;
            s_top[i] = s_top[k];
        } else {
            int j = s_top[i - 1];
            if (j != 0) {
                write_int(node[j].v);
                write_char('\n');
            }
            s_top[i] = j;
        }
    }
    write_flush();
    return 0;
}