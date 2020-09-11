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

const int MAX_N = 500000 + 5;
const double K = sqrt(1.25) - 0.5;      //0.618..

int N, n, a[MAX_N], b[MAX_N], c[MAX_N];
long long ans;
int hlast[MAX_N], total_node, htmp;
struct HashNode {
    int val, cnt, next;
} h[MAX_N << 1];

int get_pair(int x) {
    int y = x * K;
    if (x == ceil(y * (1 + K)) && get_pair(y) == x) {
        return y;
    } else {
        return ceil(x * (1 + K));
    }
}

inline int& hash_count(int x) {
    int x0 = x % 499979, j;
    for (j = hlast[x0]; j; j = h[j].next) {
        if (h[j].val == x) {
            return h[j].cnt;
        }
    }
    j = ++ total_node;
    h[j].val = x;
    h[j].next = hlast[x0];
    hlast[x0] = j;
    return h[j].cnt;
}

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        int x = read_int();
        int y = get_pair(x);
        ans += i - 1 - hash_count(y);
        hash_count(x) ++;
        printf("%lld\n", ans);
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}