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

int N, M, Q, c[MAX_N];
struct OIer {
    int r, c, s, p;
    bool operator < (const OIer &t) const { return s < t.s; }
} a[MAX_N];
struct Query {
    int x, y, t, p, k, d, s;
} b[MAX_N];

void badd(int p) {
    for (; p >= 1; p -= p & -p) c[p] ++;
}
int bsum(int p, int s = 0) {
    for (; p <= N; p += p & -p) s += c[p];
    return s;
}
void bclr(int p) {
    for (; p >= 1; p -= p & -p) c[p] = 0;
}

void solve(int l, int r, vector<int> &bi) {
    if (l == r) {
        for (int i: bi) {
            b[i].k -= b[i].x <= a[l].r && b[i].y <= a[l].c && b[i].x + b[i].y + b[i].t > a[l].r + a[l].c;
            b[i].s = b[i].k ? -1 : a[l].s;
        }
        return;
    }
    int mid = l + r >> 1;
    vector<int> ai, bl, br;
    for (int i = mid + 1; i <= r; i ++) ai.push_back(i);
    auto solve_one = [&] (int ty) -> void {
        sort(ai.begin(), ai.end(), [] (int i, int j) { return a[i].p < a[j].p; });
        sort(bi.begin(), bi.end(), [] (int i, int j) { return b[i].p < b[j].p; });
        int ii = 0, i;
        for (int j: bi) {
            for (; ii < ai.size() && a[i = ai[ii]].p < b[j].p; ii ++) badd(a[i].r);
            b[j].d += (bsum(b[j].x) - bsum(b[j].x + b[j].t)) * ty;
        }
        for (int i: ai) bclr(a[i].r);
    };

    for (int i: ai) a[i].p = a[i].r + a[i].c;
    for (int j: bi) b[j].p = b[j].x + b[j].y + b[j].t;
    solve_one(1);
    for (int i: ai) a[i].p = a[i].c;
    for (int j: bi) b[j].p = b[j].y;
    solve_one(-1);

    for (int j: bi) {
        if (b[j].k > b[j].d) {
            b[j].k -= b[j].d;
            bl.push_back(j);
        } else {
            br.push_back(j);
        }
        b[j].d = 0;
    }
    solve(l, mid, bl);
    solve(mid + 1, r, br);
}

int main() {
    N = read_int(), M = read_int();
    for (int i = 1; i <= M; i ++) {
        a[i].r = read_int(), a[i].c = read_int(), a[i].s = read_int();
    }
    Q = read_int();
    vector<int> bi;
    for (int i = 1; i <= Q; i ++) {
        b[i].x = read_int(), b[i].y = read_int();
        b[i].t = read_int(), b[i].k = read_int();
        bi.push_back(i);
    }
    sort(a + 1, a + 1 + M);
    solve(1, M, bi);
    for (int i = 1; i <= Q; i ++) {
        printf("%d\n", b[i].s);
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}