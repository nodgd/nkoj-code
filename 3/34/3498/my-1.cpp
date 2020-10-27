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

int N, ai[MAX_N], aj[MAX_N], ak[MAX_N], ac[MAX_N];
struct Node {
    int a, b, c, d, f;
} a[MAX_N];

inline bool cmp_by_a(int i, int j) {
    return a[i].a < a[j].a;
}

inline void bit__add(int x, int v) {
    for (register int j = x; j <= N; j += j & -j) {
        ac[j] += v;
    }
}
inline void bit__query(int x, int &v) {
    for (register int j = x; j >= 1; j -= j & -j){
        v += ac[j];
    }
}
void solve_2(int l, int r, int Mid) {
    if (l == r) {
        return;
    }
    int mid = l + r >> 1;
    solve_2(l, mid, Mid);
    solve_2(mid + 1, r, Mid);
    for (int i = l, j = mid + 1, k = l; k <= r; ) {
        if (i <= mid && (j > r || a[aj[i]].c < a[aj[j]].c)) {
            int ii = ak[k ++] = aj[i ++];
            if (a[ii].a <= Mid) {
                bit__add(a[ii].d, 1);
            }
        } else {
            int jj = ak[k ++] = aj[j ++];
            if (a[jj].a > Mid) {
                bit__query(a[jj].d, a[jj].f);
            }
        }
    }
    for (int i = l; i <= mid; i ++) {
        int ii = aj[i];
        if (a[ii].a <= Mid) {
            bit__add(a[ii].d, -1);
        }
    }
    for (int i = l; i <= r; i ++) {
        aj[i] = ak[i];
    }
}
void solve_1(int L, int R) {
    if (L == R) {
        return;
    }
    int Mid = L + R >> 1;
    solve_1(L, Mid);
    solve_1(Mid + 1, R);
    for (int i = L, j = Mid + 1, k = L; k <= R; ) {
        if (i <= Mid && (j > R || a[ai[i]].b < a[ai[j]].b)) {
            aj[k ++] = ai[i ++];
        } else {
            aj[k ++] = ai[j ++];
        }
    }
    for (int i = L; i <= R; i ++) {
        ai[i] = aj[i];
    }
    solve_2(L, R, Mid);
}

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i].a = read_int();
        a[i].b = read_int();
        a[i].c = read_int();
        a[i].d = read_int();
        ai[i] = i;
    }
    sort(ai + 1, ai + 1 + N, cmp_by_a);
    solve_1(1, N);
    for (int i = 1; i <= N; i ++) {
        printf("%d\n", a[i].f);
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}