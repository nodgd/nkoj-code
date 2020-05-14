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

const int MAX_N = 1000000 + 5;
const int INF32 = 999999999;

int N, M, X, Y;
int ts[MAX_N], ai[MAX_N], ai_[MAX_N];
struct Node {
    int t, x, y, ans;
    inline bool operator < (const Node &n) const {
        return x < n.x || x == n.x && y < n.y;
    }
    inline bool operator <= (const Node &n) const {
        return x < n.x || x == n.x && y <= n.y;
    }
    inline bool operator >= (const Node &n) const {
        return x > n.x || x == n.x && y >= n.y;
    }
} a[MAX_N];

#define umax(a, b) ((a) = (a) < (b) ? (b) : (a))
#define umin(a, b) ((a) = (a) > (b) ? (b) : (a))

struct BIT {
    int fd[MAX_N];  //查询左下方x+y最大值的树状数组
    int fu[MAX_N];  //查询左上方x-y最大值的树状数组
    void init() {
        for (int i = 1; i <= Y; i ++) {
            fd[i] = -INF32;
            fu[i] = -INF32;
        }
    }
    void modify(int x, int y) {
        for (int j = y; j <= Y; j += j & -j) {
            umax(fd[j], x + y);
        }
        for (int j = y; j >= 1; j -= j & -j) {
            umax(fu[j], x - y);
        }
    }
    void query_update(int x, int y, int &ans) {
        for (int j = y; j >= 1; j -= j & -j) {
            umin(ans, x + y - fd[j]);
        }
        for (int j = y; j <= Y; j += j & -j) {
            umin(ans, x - y - fu[j]);
        }
    }
    void clear(int y) {
        for (int j = y; j <= Y; j += j & -j) {
            fd[j] = -INF32;
        }
        for (int j = y; j >= 1; j -= j & -j) {
            fu[j] = -INF32;
        }
    }
} B;

void solve(int L, int R) {
    if (L == R) {
        return;
    }
    int Mid = L + R >> 1;
    solve(L, Mid);
    solve(Mid + 1, R);

    if (ts[Mid] - ts[L - 1] < Mid - L + 1 && ts[R] - ts[Mid] > 0) { //[L,Mid]有插入 且 [Mid+1,R]有查询，才执行算法
        //更新左上和左下
        for (int i = L, j = Mid + 1, k; i <= Mid || j <= R; ) {
            if (i <= Mid && (j > R || a[ai[i]] <= a[ai[j]])) {
                k = ai[i ++];
                if (a[k].t == 1) {
                    B.modify(a[k].x, a[k].y);
                }
            } else {
                k = ai[j ++];
                if (a[k].t == 2) {
                    B.query_update(a[k].x, a[k].y, a[k].ans);
                }
            }
        }
        for (int i = L; i <= Mid; i ++) {
            if (a[ai[i]].t == 1) {
                B.clear(a[ai[i]].y);
            }
        }
        //更新右上和右下
        for (int i = Mid, j = R, k; i >= L || j > Mid; ) {
            if (i >= L && (j <= Mid || a[ai[i]] >= a[ai[j]])) {
                if (a[k = ai[i --]].t == 1) {
                    B.modify(-a[k].x, a[k].y);
                }
            } else {
                if (a[k = ai[j --]].t == 2) {
                    B.query_update(-a[k].x, a[k].y, a[k].ans);
                }
            }
        }
        for (int i = L; i <= Mid; i ++) {
            if (a[ai[i]].t == 1) {
                B.clear(a[ai[i]].y);
            }
        }
    }
    for (int i = L, j = Mid + 1, k = L; k <= R; ) {
        if (i <= Mid && (j > R || a[ai[i]] <= a[ai[j]])) {
            ai_[k ++] = ai[i ++];
        } else {
            ai_[k ++] = ai[j ++];
        }
    }
    for (int i = L; i <= R; i ++) {
        ai[i] = ai_[i];
    }
}

int main() {
    N = read_int();
    M = read_int();
    for (int i = 1; i <= N + M; i ++) {
        a[i].t = i <= N ? 1 : read_int();
        a[i].x = read_int();
        a[i].y = read_int();
        a[i].ans = INF32;
        ai[i] = i;
        ts[i] = ts[i - 1] + a[i].t - 1;
        umax(X, a[i].x);
        umax(Y, a[i].y);
    }
    sort(a + 1, a + 1 + N);
    N += M;
    B.init();
    solve(1, N);    //left_down
    for (int i = N - M + 1; i <= N; i ++) {
        if (a[i].t == 2) {
            printf("%d\n", a[i].ans);
        }
    }
    return 0;
}