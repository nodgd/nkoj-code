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
inline int read_string(char* s) {
    char* s0 = s;
    for (char ch = read_char(); ch > ' '; ch = read_char()) {
        *s ++ = ch;
    }
    return s - s0;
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
inline void write_int(i64 x) {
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

int N, M, A;
int a[MAX_N], b[MAX_N];
char bs[MAX_N];//bs=1: 喜欢大的，用小根堆 bs=-1: 喜欢小的，用大根堆
long long ans;
int n, q[MAX_N], n_, q_[MAX_N];
struct LeftNode {
    int key, ls, rs, dis;
} node[MAX_N];

// ty=1 小根堆 ty=-1 大根堆
int merge(int i, int j, int ty) {
    if (!i || !j) return i + j;
    if ((node[i].key - node[j].key) * ty > 0) {
        swap(i, j);
    }
    node[i].rs = merge(node[i].rs, j, ty);
    if (node[node[i].ls].dis < node[node[i].rs].dis) {
        swap(node[i].ls, node[i].rs);
    }
    node[i].dis = node[node[i].rs].dis + 1;
    return i;
}
void maintain() {
    auto check_swap = [] (int j, int i) {
        return (node[i].key - node[j].key) * bs[i] >= 0;
    };
    q_[n_ = 1] = q[1];
    for (int i = 2; i <= n; i ++) {
        if (bs[q_[n_]] == bs[q[i]]) {
            q_[n_] = merge(q_[n_], q[i], bs[q[i]]);
        } else if (n_ >= 2 && check_swap(q_[n_], q[i])) {
            q_[n_ - 1] = merge(q_[n_ - 1], q[i], bs[q[i]]);
        } else if (n_ >= 2 && check_swap(q_[n_ - 1], q_[n_])) {
            swap(q_[n_ - 1], q_[n_]);
            q_[n_] = merge(q_[n_], q[i], bs[q[i]]);
        } else {
            q_[++ n_] = q[i];
        }
    }
    n = n_;
    for (int i = 1; i <= n; i ++) {
        q[i] = q_[i];
    }
}
int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
    }
    M = read_int();
    for (int i = 1; i <= M; i ++) {
        b[i] =  read_int();
    }
    read_string(bs + 1);
    for (int i = 1; i <= M; i ++) {
        bs[i] = bs[i] == 'S' ? 1 : -1;
    }

    n = M;
    for (int i = 1; i <= M; i ++) {
        q[i] = i;
        node[i].key = b[i];
        node[i].dis = 1;
    }
    maintain();
    for (int k = 1; k <= N; k ++) {
        a[k] = (a[k] + ans) % (int)(1e9);
        for (int i = 1; i <= n; i ++) {
            if ((a[k] - node[q[i]].key) * bs[q[i]] > 0) {
                swap(node[q[i]].key, a[k]);
                int p = merge(node[q[i]].ls, node[q[i]].rs, bs[q[i]]);
                node[q[i]].ls = node[q[i]].rs = 0;
                q[i] = merge(q[i], p, bs[q[i]]);
            }
        }
        ans += a[k];
        write_int(ans), write_char('\n');
        maintain();
    }
    write_flush();
    return 0;
}