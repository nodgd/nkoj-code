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

const int MAX_N = 100000 + 5;
const int MAX_T = 3000000 + 5;

int N, A, a[MAX_N];
int total_node, son[MAX_T][2];
long long ans;

int solve(int l, int r, int L, int R, int K) {
    if (l > r) {
        return 0;
    } else if (L + 1 == R) {
        return ++ total_node;
    }
    int Mid = L + R >> 1, mid = l;
    for (; mid <= r && a[mid] < Mid; mid ++);
    int ls = solve(l, mid - 1, L, Mid, K - 1);
    int rs = solve(mid, r, Mid, R, K - 1);
    if (ls && rs) {
        int res = INT_MAX, rt, il, ir;
        if (mid - l < r - mid + 1) {
            rt = rs, il = l, ir = mid - 1;
        } else {
            rt = ls, il = mid, ir = r;
        }
        for (int i = l; i < mid; i ++) {
            int tmp = 1 << K;
            for (int j = rs, k = K - 1; k >= 0; k --) {
                int c = a[i] >> k & 1;
                if (son[j][c]) {
                    j = son[j][c];
                } else {
                    j = son[j][c ^ 1];
                    tmp ^= 1 << k;
                }
            }
            res = min(res, tmp);
        }
        ans += res;
    }
    int i = ++ total_node;
    son[i][0] = ls;
    son[i][1] = rs;
    return i;
}

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
    }
    sort(a + 1, a + 1 + N);
    solve(1, N, 0, 1 << 30, 29);
    printf("%lld\n", ans);
    return 0;
}