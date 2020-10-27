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

const int MAX_R = 750 + 5;
const int MAX_N = 750 * 750 + 5;
const int P = 1000000007;

int Row, Col, K, N;
int a[MAX_R][MAX_R], f[MAX_R][MAX_R];
int sf[MAX_N];

void solve(int yL, int yR) {
    if (yL == yR) {
        return;
    }
    int yMid = yL + yR >> 1;
    solve(yL, yMid);
    int s = 0;
    for (int x = 1; x < Row;) {
        for (int y = yL; y <= yMid; y ++) {
            int &t = sf[a[x][y]];
            t += f[x][y];
            t -= t >= P ? P : 0;
            s += f[x][y];
            s -= s >= P ? P : 0;
        }
        x ++;
        for (int y = yMid + 1; y <= yR; y ++) {
            int &t = f[x][y];
            t += s;
            t -= t >= P ? P : 0;
            t -= sf[a[x][y]];
            t += t < 0 ? P : 0;
        }
    }
    for (int x = 1; x < Row; x ++) {
        for (int y = yL; y <= yMid; y ++) {
            sf[a[x][y]] = 0;
        }
    }
    solve(yMid + 1, yR);
}

int main() {
    Row = read_int();
    Col = read_int();
    K = read_int();
    N = Row * Col;
    for (int i = 1; i <= Row; i ++) {
        for (int j = 1; j <= Col; j ++) {
            a[i][j] = read_int();
        }
    }
    f[1][1] = 1;
    solve(1, Col);


    printf("%d\n", f[Row][Col]);
    return 0;
}