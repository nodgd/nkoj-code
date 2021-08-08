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

const int MAX_N = 45000 + 5;
const int MAX_C = 450 + 5;

struct Array {
    int N, arr[MAX_N];
    int K, val[MAX_C], cnt[MAX_C][MAX_N];
    void read_init() {
        N = read_int();
        for (int i = 1; i <= N; i ++) val[i] = arr[i] = read_int();
        sort(val + 1, val + 1 + N);
        K = unique(val + 1, val + 1 + N) - val - 1;
        fprintf(stderr, "K=%d, val[1]=%d, val[K]=%d\n", K, val[1], val[K]);
        for (int i = 1; i <= K; i ++) {
            for (int j = 1, *c = cnt[i], v = val[i]; j <= N; j ++) {
                c[j] = c[j - 1] + (arr[j] == v);
            }
        }
    }
} A, B;
int main() {
    A.read_init(), B.read_init();
    for (int Q = read_int(); Q --;) {
        int l = read_int() - 1, r = read_int();
        int p = read_int() - 1, q = read_int();
        int u = read_int() - 1, v = read_int();
        int ans = 0, jl = B.K, jr = B.K, s = 0;
        for (int i = 1; i <= A.K; i ++) {
            for (; jl && A.val[i] * B.val[jl] > u; jl --) s += B.cnt[jl][q] - B.cnt[jl][p];
            for (; jr && A.val[i] * B.val[jr] > v; jr --) s -= B.cnt[jr][q] - B.cnt[jr][p];
            ans += (A.cnt[i][r] - A.cnt[i][l]) * s;
        }
        printf("%d\n", ans);
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}