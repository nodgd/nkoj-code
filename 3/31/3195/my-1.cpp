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

const int MAX_N = 70000 + 5;

int N, M, last_ans;
int a[MAX_N], b[MAX_N];

int query(int l, int r, int k) {
    for (int i = l; i <= r; i ++) {
        b[i] = a[i];
    }
    nth_element(b + l, b + l + k - 1, b + r + 1);
    return b[l + k - 1];
}
void modify(int p, int v) {
    a[p] = v;
}
void insert(int p, int v) {
    for (int i = N; i >= p; i --) {
        a[i + 1] = a[i];
    }
    a[p] = v, N ++;
}

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
    }
    M = read_int();
    for (int i = 1; i <= M; i ++) {
        char op = read_char();
        for (; op < 'A' ; op = read_char());
        if (op == 'Q') {
            int l = read_int() ^ last_ans;
            int r = read_int() ^ last_ans;
            int k = read_int() ^ last_ans;
            last_ans = query(l, r, k);
            printf("%d\n", last_ans);
            last_ans = 0;
        } else if (op == 'M') {
            int p = read_int() ^ last_ans;
            int v = read_int() ^ last_ans;
            modify(p, v);
        } else {
            int p = read_int() ^ last_ans;
            int v = read_int() ^ last_ans;
            insert(p, v);
        }
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}