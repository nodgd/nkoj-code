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

typedef double f64;

const int MAX_N = 50000 + 5;

int N;
int A, ar[MAX_N];
struct Missile {
    int h, s;
    int fl, fr;
    f64 gl, gr;
} a[MAX_N];
int bf[MAX_N];
f64 bg[MAX_N];

inline bool cmp_by_h(int i, int j) {
    return a[i].h > a[j].h;
}
inline void bit__insert(int s, int f, f64 g) {
    f ++;
    for (int j = s; j >= 1; j -= j & -j) {
        if (bf[j] < f) {
            bf[j] = f, bg[j] = g;
        } else if (bf[j] == f) {
            bg[j] += g;
        }
    }
}
inline void bit__update(int s, int &f, f64 &g) {
    for (int j = s; j <= N; j += j & -j) {
        if (f < bf[j]) {
            f = bf[j], g = bg[j];
        } else if (f == bf[j]) {
            g += bg[j];
        }
    }
}
inline void bit__clear(int s) {
    for (int j = s; j >= 1; j -= j & -j) {
        bf[j] = 0, bg[j] = 0;
    }
}

void solve_left(int L, int R) {
    if (L == R) {
        return;
    }
    int Mid = L + R >> 1;
    solve_left(L, Mid);
    for (int i = L; i <= R; i ++) {
        ar[i] = i;
    }
    sort(ar + L, ar + 1 + Mid, cmp_by_h);
    sort(ar + Mid + 1, ar + 1 + R, cmp_by_h);
    for (int i = L, j = Mid + 1; i <= Mid || j <= R;) {
        if (i <= Mid && (j > R || a[ar[i]].h >= a[ar[j]].h)) {
            int ii = ar[i ++];
            bit__insert(a[ii].s, a[ii].fl, a[ii].gl);
        } else {
            int jj = ar[j ++];
            bit__update(a[jj].s, a[jj].fl, a[jj].gl);
        }
    }
    for (int i = L; i <= Mid; i ++) {
        bit__clear(a[i].s);
    }
    solve_left(Mid + 1, R);
}
void solve_right(int L, int R) {
    if (L == R) {
        return;
    }
    int Mid = L + R >> 1;
    solve_right(Mid + 1, R);
    for (int i = L; i <= R; i ++) {
        ar[i] = i;
    }
    sort(ar + L, ar + 1 + Mid, cmp_by_h);
    sort(ar + Mid + 1, ar + 1 + R, cmp_by_h);
    for (int i = Mid, j = R; i >= L || j > Mid; ) {
        if (i >= L && (j <= Mid || a[ar[i]].h < a[ar[j]].h)) {
            int ii = ar[i --];
            bit__update(N + 1 - a[ii].s, a[ii].fr, a[ii].gr);
        } else {
            int jj = ar[j --];
            bit__insert(N + 1 - a[jj].s, a[jj].fr, a[jj].gr);
        }
    }
    for (int j = R; j > Mid; j --) {
        bit__clear(N + 1 - a[j].s);
    }
    solve_right(L, Mid);
}

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i].h = read_int();
        a[i].s = read_int();
        a[i].fl = 1;
        a[i].fr = 1;
        a[i].gl = 1;
        a[i].gr = 1;
    }
    for (int i = 1; i <= N; i ++) {
        ar[i] = a[i].h;
    }
    sort(ar + 1, ar + 1 + N);
    A = unique(ar + 1, ar + 1 + N) - ar - 1;
    for (int i = 1; i <= N; i ++) {
        a[i].h = lower_bound(ar + 1, ar + 1 + A, a[i].h) - ar;
    }
    for (int i = 1; i <= N; i ++) {
        ar[i] = a[i].s;
    }
    sort(ar + 1, ar + 1 + N);
    A = unique(ar + 1, ar + 1 + N) - ar - 1;
    for (int i = 1; i <= N; i ++) {
        a[i].s = lower_bound(ar + 1, ar + 1 + A, a[i].s) - ar;
    }
    solve_left(1, N);
    solve_right(1, N);
    int f = 2;
    for (int i = 1; i <= N; i ++) {
        f = max(f, a[i].fl + a[i].fr);
    }
    f64 g = 0;
    for (int i = 1; i <= N; i ++) {
        if (a[i].fl + 1 == f)  {
            g += a[i].gl;
        }
    }
    g = 1.0 / g;
    printf("%d\n", f - 1);
    for (int i = 1; i <= N; i ++) {
        if (a[i].fl + a[i].fr < f) {
            printf("0%c", i < N ? ' ' : '\n');
        } else {
            printf("%.5lf%c", a[i].gl * a[i].gr * g, i < N ? ' ' : '\n');
        }
    }
    return 0;
}