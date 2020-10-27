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

const int MAX_N = 300 + 5;
const int INF32 = 1e9;

int N;
long long ans;
int d[10][MAX_N][MAX_N];

void solve_floyd(int i, int l, int r) {
    auto di = d[i], dj = d[i + 1];
    for (int x = 1; x <= N; x ++) {
        register int* dix = di[x] + N;
        register int* djx = dj[x] + N;
        for (; djx != dj[x]; -- djx, -- dix) {
            *djx = *dix;
        }
    }
    for (int z = l; z <= r; z ++) {
        for (int x = 1; x <= N; x ++) {
            register int* dx = dj[x] + N;
            register int* dz = dj[z] + N;
            register int dxz = dj[x][z];
            for (; dx != dj[x]; -- dx, -- dz) {
                *dx = min(*dx, dxz + *dz);
            }
        }
    }
}
void solve(int i, int l, int r) {
    if (l == r) {
        auto di = d[i];
        for (int x = 1; x <= N; x ++) {
            for (int y = 1; y <= N; y ++) {
                if (x != l && y != l) {
                    ans += di[x][y] == INF32 ? -1 : di[x][y];
                }
            }
        }
    } else {
        int mid = l + r >> 1;
        solve_floyd(i, mid + 1, r);
        solve(i + 1, l, mid);
        solve_floyd(i, l, mid);
        solve(i + 1, mid + 1, r);
    }
}

int main() {
    N = read_int();
    auto d0 = d[0];
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            d0[i][j] = read_int();
            d0[i][j] = ~d0[i][j] ? d0[i][j] : INF32;
        }
    }
    solve(0, 1, N);
    printf("%lld\n", ans);
    return 0;
}