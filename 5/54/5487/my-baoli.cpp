#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000000 + 5;
const int MAX_SEG = 1 << 22 | 5;;

int R, C, N;
int ar[MAX_N], ac[MAX_N];

int solve() {
    int r0 = 1e5, r1 = -1e5, c0 = 1e5, c1 = -1e5, res = 0;
    for (int i = 0; i < N; i ++) {
        r0 = min(r0, ar[i]);
        r1 = max(r1, ar[i]);
        c0 = min(c0, ac[i]);
        c1 = max(c1, ac[i]);
        res += (r1 - r0 + 1) * (c1 - c0 + 1) == i + 1;
    }
    return res;
}
void give_initial_chart(int R_, int C_, vector<int> r, vector<int> c) {
    R = R_, C = C_, N = R * C;
    for (int i = 0; i < N; i ++) {
        ar[i] = r[i], ac[i] = c[i];
    }
}
int swap_seats(int x, int y) {
    swap(ar[x], ar[y]), swap(ac[x], ac[y]);
    return solve();
}

////////////////////////////////////////////////////////////////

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

int main() {
    int H = read_int();
    int W = read_int();
    int Q = read_int();
    std::vector<int> R(H * W), C(H * W);
    for (int i = 0; i < H * W; i ++) {
        R[i] = read_int();
        C[i] = read_int();
    }
    std::vector<int> A(Q), B(Q);
    for (int j = 0; j < Q; j ++) {
        A[j] = read_int();
        B[j] = read_int();
    }

    give_initial_chart(H, W, R, C);
    for (int j = 0; j < Q; j ++) {
        int answer = swap_seats(A[j], B[j]);
        printf("%d\n", answer);
    }
    return 0;
}