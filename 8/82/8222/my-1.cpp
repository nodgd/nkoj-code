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

const int MAX_N = 100000 + 5;
const int S = 100;
const int MAX_B = MAX_N / S + 5;

int N, K, Q;
int a[MAX_N], v[MAX_N], c[MAX_N];
int acnt[MAX_N], aval[MAX_N], ark[MAX_N];
vector<int> apos[MAX_N];
int bval[MAX_N], *bpfx[MAX_B];
i64 ans, bsum[MAX_B][MAX_B];

int main() {
    N = read_int(), K = read_int(), Q = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
        acnt[a[i]] ++;
        apos[a[i]].push_back(i);
    }
    for (int x = 1; x <= K; x ++) {
        aval[x] = v[x] = x;
    }
    sort(aval + 1, aval + 1 + K, [] (int x, int y) {
        return acnt[x] > acnt[y] || acnt[x] == acnt[y] && x < y;
    });
    for (int k = 1, x; k <= K; k ++) {
        x = aval[k], ark[x] = k;
        if (acnt[x] <= S) continue;
        bpfx[k] = new int [N + 1];
        int *px = bpfx[k];
        px[0] = 0;
        for (int i = 1; i <= N; i ++) {
            px[i] = px[i - 1] + (a[i] == x);
        }
        for (int j = 1; j < k; j ++) {
            int y = aval[j], *py = bpfx[j];
            i64 s = 0;
            for (int i: apos[x]) s += py[i];
            bsum[j][k] = s;
            bsum[k][j] = 1ll * acnt[x] * acnt[y] - s;
        }
    }
    for (int i = N; i >= 1; i --) {
        for (int j = a[i] - 1; j >= 1; j -= j & -j) ans += c[j];
        for (int j = a[i]; j <= K; j += j & -j) c[j] ++;
    }
    for (; Q --; ) {
        int vk = read_int(), x = v[vk], y = v[vk + 1];
        i64 s = 0, ss = 1ll * acnt[x] * acnt[y];
        if (acnt[x] > S && acnt[y] > S) {
            int j = ark[x], k = ark[y];
            s = bsum[j][k];
        } else if (acnt[x] <= S && acnt[y] <= S) {
            auto &xp = apos[x], &yp = apos[y];
            int xc = acnt[x], yc = acnt[y];
            for (int i = 0, j = 0; j < yc; ) {
                if (i < xc && xp[i] < yp[j]) i ++;
                else s += i, j ++;
            }
        } else if (acnt[x] <= S) {
            int *py = bpfx[ark[y]];
            auto &xp = apos[x];
            for (int i: xp) s += py[i];
            s = ss - s;
        } else {
            int *px = bpfx[ark[x]];
            auto &yp = apos[y];
            for (int i: yp) s += px[i];
        }
        ans = ans - ss + s * 2;
        write_int(ans), write_char('\n');
        swap(v[vk], v[vk + 1]);
    }
    write_flush();
    return 0;
}