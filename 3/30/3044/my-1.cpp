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
inline void write_i64(i64 x) {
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

const int MAX_N = 200000 + 5;

int A, B, K;
int a[MAX_N], ai[MAX_N], b[MAX_N], bi[MAX_N];
struct Node {
    i64 val;
    int i, j;
    Node(int i_, int j_) : i(i_), j(j_) {
        val = 1ll * a[ai[i]] * b[bi[j]];
    }
    inline bool operator < (const Node &b) const {
        if (val != b.val) {
            return val < b.val;
        } else if (i != b.i) {
            return ai[i] > ai[b.i];
        } else {
            return bi[j] > bi[b.j];
        }
    }
};
priority_queue<Node> pq;

int main() {
    A = read_int();
    B = read_int();
    for (int i = 1; i <= A; i ++) {
        a[i] = read_int();
        ai[i] = i;
    }
    sort(ai + 1, ai + 1 + A, [&] (int i, int j) {
        return a[i] > a[j] || a[i] == a[j] && i < j;
    });
    for (int i = 1; i <= B; i ++) {
        b[i] = read_int();
        bi[i] = i;
    }
    sort(bi + 1, bi + 1 + B, [&] (int i, int j) {
        return b[i] > b[j] || b[i] == b[j] && i < j;
    });
    K = read_int();
    pq.push(Node(1, 1));
    while (K --) {
        Node tmp = pq.top();
        pq.pop();
        write_i64(tmp.val), write_char(' ');
        write_i64(ai[tmp.i]), write_char(' ');
        write_i64(bi[tmp.j]), write_char('\n');
        if (tmp.j == 1 && tmp.i < A) {
            pq.push(Node(tmp.i + 1, tmp.j));
        }
        if (tmp.j < B)  {
            pq.push(Node(tmp.i, tmp.j + 1));
        }
    }
    write_flush();
    return 0;
}