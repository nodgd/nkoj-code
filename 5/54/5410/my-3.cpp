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

const int MAX_N = 30000 + 5;
const int P = 1000000009;

int N;
int a[MAX_N << 1], apos[MAX_N][2];
int b[MAX_N << 1], bpos[MAX_N][2];
int ci[MAX_N << 2];
struct Node {
    int ap, bp, f, g;   //最长上升公共的长度f，方案数g
    inline void init(int ap_, int bp_) {
        ap = ap_;
        bp = bp_;
        f = g = 1;
    }
} c[MAX_N << 2];
bool cmp_by_c_ap(int i, int j) {
    return c[i].ap < c[j].ap;
}

inline void update(int &f, int &g, int ff, int gg) {
    if (f < ff) {
        f = ff;
        g = gg; 
    } else if (f == ff) {
        g += gg;
        g -= g >= P ? P : 0;
    }
}

struct BIT {
    int n, s[MAX_N << 1][2];        //s[][0]记录最大值，s[][1]记录最大值对应的方案数
    void modify(int bp, int f, int g) {
        for (int j = bp; j <= n; j += j & -j) {
            update(s[j][0], s[j][1], f, g);
        }
    }
    void query_update(int bp, int &f, int &g) {
        for (int j = bp - 1; j >= 1; j -= j & -j) {
            update(f, g, s[j][0] + 1, s[j][1]);
        }
    }
    void clear(int bp) {
        for (int j = bp; j <= n; j += j & -j) {
            s[j][0] = s[j][1] = 0;
        }
    }
} B;

void solve(int L, int R) {
    if (L == R) {
        return;
    }
    int Mid = L + R >> 1;
    solve(L, Mid);                                          //先递归[L,Mid]
    for (int j = L; j <= R; j ++) {
        ci[j] = j;
    }
    sort(ci + L, ci + Mid + 1, cmp_by_c_ap);                //将[L,Mid]按c[].ap递增排序
    sort(ci + Mid + 1, ci + R + 1, cmp_by_c_ap);            //将[Mid+1,R]按c[].ap递增排序
    for (int i = L, j = Mid + 1; i <= Mid || j <= R; ) {    //按c[].ap递增的顺序进行状态转移
        if (i <= Mid && (j > R || c[ci[i]].ap < c[ci[j]].ap)) {
            int k = ci[i ++];
            B.modify(c[k].bp, c[k].f, c[k].g);
        } else {
            int k = ci[j ++];
            B.query_update(c[k].bp, c[k].f, c[k].g);
        }
    }
    for (int i = L; i <= Mid; i ++) {
        B.clear(c[i].bp);
    }
    solve(Mid + 1, R);                                      //最后递归[Mid+1,R]
}

int main() {
    N = read_int();
    for (int i = 1; i <= N << 1; i ++) {
        a[i] = read_int();
        apos[a[i]][!!apos[a[i]][0]] = i;
    }
    for (int i = 1; i <= N << 1; i ++) {
        b[i] = read_int();
        bpos[b[i]][!!bpos[b[i]][0]] = i;
    }
    for (int i = 1, j = 1; i <= N; i ++) {
        c[j ++].init(apos[i][1], bpos[i][1]);
        c[j ++].init(apos[i][1], bpos[i][0]);
        c[j ++].init(apos[i][0], bpos[i][1]);
        c[j ++].init(apos[i][0], bpos[i][0]);
    }
    B.n = N << 1 | 1;
    int n = N << 2 | 1;
    c[n].init(B.n, B.n);
    solve(1, n);
    printf("%d\n%d\n", c[n].f - 1, c[n].g);
    return 0;
}