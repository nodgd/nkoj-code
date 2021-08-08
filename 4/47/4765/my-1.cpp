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

const int MAX_N = 300000 + 5;

int N, E, ans[MAX_N];
struct Circle {
    int x, y, r, id, fa;
} a[MAX_N];
bool operator < (const Circle &a, const Circle &b) {
    return a.r > b.r || a.r == b.r && a.id < b.id;
}
struct Event {
    int i, v;
} e[MAX_N << 1];
bool operator < (const Event &a, const Event &b) {
    return a.v < b.v || a.v == b.v && a.i < b.i;
}

void update(int j, int i) {
    if (a[j].fa && a[j].fa < i) return;
    int x = a[i].x - a[j].x, y = a[i].y - a[j].y, r = a[i].r + a[j].r;
    if (1ll * x * x + 1ll * y * y - 1ll * r * r <= 0) a[j].fa = i;
}
void solve_one_axis(int L, int Mid, int R) {
    printf("solve_one_axis L=%d, Mid=%d, R=%d\n", L, Mid, R);
    E = 0;
    for (int i = L; i <= Mid; i ++) {
        if (a[i].fa != i) continue;
        e[++ E] = (Event) {i - N, a[i].x - a[i].r};
        e[++ E] = (Event) {i + N, a[i].x + a[i].r};
    }
    if (!E) return;
    for (int i = Mid + 1; i <= R; i ++) {
        e[++ E] = (Event) {i, a[i].x - a[i].r};
        e[++ E] = (Event) {i, a[i].x + a[i].r};
    }
    sort(e + 1, e + 1 + E);
    set<Event> s;
    set<Event>::iterator it;
    for (int i = 1, j; i <= E; i ++) {
        if ((j = e[i].i) < 0) {
            j += N;
            s.insert((Event) {j, a[j].y});
        } else if (j > N) {
            j -= N;
            s.erase((Event) {j, a[j].y});
        } else {
            for (auto t: s) printf("(%d,%d)", t.i, t.v);
            printf("\n");
            it = s.lower_bound((Event) {0, a[j].y});
            if (it != s.end()) update(j, it->i);
            if (it != s.begin()) it --, update(j, it->i);
        }
    }
}
void solve(int L, int R) {
    if (L == R) return;
    int Mid = L + R >> 1;
    solve(L, Mid);
    solve_one_axis(L, Mid, R);
    for (int i = L; i <= R; i ++) swap(a[i].x, a[i].y);
    solve_one_axis(L, Mid, R);
    for (int i = L; i <= R; i ++) swap(a[i].x, a[i].y);
    solve(Mid + 1, R);
}

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i].x = read_int();
        a[i].y = read_int();
        a[i].r = read_int();
        a[i].id = i;
    }
    sort(a + 1, a + N + 1);
    for (int i = 1; i <= N; i ++) a[i].fa = i;
    solve(1, N);
    for (int i = 1; i <= N; i ++) {
        ans[a[i].id] = a[a[i].fa].id;
    }
    for (int i = 1; i <= N; i ++) {
        printf("%d%c", ans[i], i < N ? ' ' : '\n');
    }
    return 0;
}