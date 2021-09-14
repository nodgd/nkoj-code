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

const int MAX_N = 100000 + 15;

int N;
struct Point {
    int x, y, d;
} p[MAX_N];
int nx, ny, vx[MAX_N], vy[MAX_N];
int vis[MAX_N][4];
set<pair<int,int>> px[MAX_N], py[MAX_N];
struct Segment {
    int t, l, r;
};
vector<Segment> ahor, aver, bhor, bver;
struct Event {
    int t, x, yl, yr;
} e[MAX_N << 2];
bool operator < (const Event &a, const Event &b) {
    return a.x < b.x || a.x == b.x && a.t > b.t;
}
int E, c[MAX_N];
long long ans;

void simulate(int k, int d, vector<Segment> &hor, vector<Segment> &ver) {
    auto find_next = [] (set<pair<int,int>> &s, int v) -> int {
        auto it = s.lower_bound(make_pair(v + 1, 0));
        return it == s.end() ? 0 : it->second;
    };
    auto find_prev = [] (set<pair<int,int>> &s, int v) -> int {
        auto it = s.lower_bound(make_pair(v, 0));
        return it == s.begin() ? 0 : (-- it)->second;
    };
    for (int kk; k && !vis[k][d]; d ^= p[k = kk].d) {
        if (d == 0) {
            kk = find_next(py[p[k].y], p[k].x);
            hor.push_back((Segment) {p[k].y, p[k].x + 1, kk ? p[kk].x - 1 : nx});
        } else if (d == 1) {
            kk = find_next(px[p[k].x], p[k].y);
            ver.push_back((Segment) {p[k].x, p[k].y + 1, kk ? p[kk].y - 1 : ny});
        } else if (d == 2) {
            kk = find_prev(py[p[k].y], p[k].x);
            hor.push_back((Segment) {p[k].y, kk ? p[kk].x + 1 : 1, p[k].x - 1});
        } else {
            kk = find_prev(px[p[k].x], p[k].y);
            ver.push_back((Segment) {p[k].x, kk ? p[kk].y + 1 : 1, p[k].y - 1});
        }
        vis[k][d] = vis[kk][d ^ 2] = 1;
    }
}

void solve(vector<Segment> &hor, vector<Segment> &ver) {
    if (hor.empty() || ver.empty()) return;
    E = 0;
    for (auto s: hor) e[++ E] = (Event) {1, s.l - 1, s.t, 0};
    for (auto s: hor) e[++ E] = (Event) {-1, s.r, s.t, 0};
    for (auto s: ver) e[++ E] = (Event) {0, s.t, s.l - 1, s.r};
    sort(e + 1, e + 1 + E);
    for (int i = 1; i <= E; i ++) {
        if (e[i].t) {
            for (int j = e[i].yl; j <= ny; j += j & -j) c[j] += e[i].t;
        } else {
            for (int j = e[i].yr; j >= 1; j -= j & -j) ans += c[j];
            for (int j = e[i].yl; j >= 1; j -= j & -j) ans -= c[j];
        }
    }
}

int main() {
    N = read_int();
    vx[nx = 2] = p[N + 2].x = read_int();
    vy[ny = 2] = p[N + 2].y = read_int();
    p[N + 1].d = p[N + 2].d = 2;
    for (int i = 1, d; i <= N; i ++) {
        vx[++ nx] = p[i].x = read_int();
        vy[++ ny] = p[i].y = read_int();
        do d = read_char(); while (d <= ' ');
        p[i].d = d == '\\' ? 3 : 1;

    }
    sort(vx + 1, vx + 1 + nx);
    nx = unique(vx + 1, vx + 1 + nx) - vx - 1;
    sort(vy + 1, vy + 1 + ny);
    ny = unique(vy + 1, vy + 1 + ny) - vy - 1;
    for (int i = 1; i <= N + 2; i ++) {
        p[i].x = lower_bound(vx + 1, vx + 1 + nx, p[i].x) - vx;
        p[i].y = lower_bound(vy + 1, vy + 1 + ny, p[i].y) - vy;
        px[p[i].x].insert(make_pair(p[i].y, i));
        py[p[i].y].insert(make_pair(p[i].x, i));
    }
    for (int d = 0; d < 4; d ++) {
        simulate(N + 2, d, bhor, bver);
    }
    simulate(N + 1, 1, ahor, aver);
    solve(ahor, bver);
    solve(bhor, aver);
    printf("%lld\n", ans);
    return 0;
}