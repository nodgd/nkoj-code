#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11333);
int pid;
char fn[1000];

const int MAX_N = 200000 + 5;
const int MAX_SEG = 1 << 19 | 5;
const int INF32 = 1e9;

pair<int,int> e[MAX_N];
int fath[MAX_N];
void dsu_init(int n) {
    for (int i = 1; i <= n; i ++) fath[i] = i;
}
int get_fath(int i) {
    return fath[i] == i ? i : fath[i] = get_fath(fath[i]);
}

int mx[MAX_SEG], mn[MAX_SEG];
#define mid (l + r >> 1)
void seg_update(int i) {
    mx[i] = max(mx[i << 1], mx[i << 1 | 1]);
    mn[i] = min(mn[i << 1], mn[i << 1 | 1]);
}
void seg_build(int i, int l, int r) {
    mx[i] = -INF32, mn[i] = INF32;
    if (l == r) return;
    seg_build(i << 1, l, mid);
    seg_build(i << 1 | 1, mid + 1, r);
    seg_update(i);
}
void seg_mx_insert(int i, int l, int r, int pos, int val) {
    if (l == r) return mx[i] = max(mx[i], val), (void)0;
    pos <= mid ? 
    seg_mx_insert(i << 1, l, mid, pos, val) :
    seg_mx_insert(i << 1 | 1, mid + 1, r, pos, val);
    seg_update(i);
}
void seg_mn_insert(int i, int l, int r, int pos, int val) {
    if (l == r) return mn[i] = min(mn[i], val), (void)0;
    pos <= mid ? 
    seg_mn_insert(i << 1, l, mid, pos, val) :
    seg_mn_insert(i << 1 | 1, mid + 1, r, pos, val);
    seg_update(i);
}
int seg_mx_query(int i, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) return mx[i];
    int res = -INF32;
    if (ql <= mid) res = max(res, seg_mx_query(i << 1, l, mid, ql, qr));
    if (qr > mid) res = max(res, seg_mx_query(i << 1 | 1, mid + 1, r, ql, qr));
    return res;
}
int seg_mn_query(int i, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) return mn[i];
    int res = INF32;
    if (ql <= mid) res = min(res, seg_mn_query(i << 1, l, mid, ql, qr));
    if (qr > mid) res = min(res, seg_mn_query(i << 1 | 1, mid + 1, r, ql, qr));
    return res;
}
#undef mid

void gen_one(int N, int M, string Ty = "") {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    dsu_init(N);
    seg_build(1, 1, N);
    set<pair<int,int>> es;
    int k = 0, clk = clock(), M0 = 0;
    for (int i = 1; i <= M; i ++) {
        int l, r, rd = 0;
        while (++ rd <= 1e6) {
            l = Rand() % N + 1;
            r = Rand() % N + 1;
            if (l > r) swap(l, r);
            if (l == r) continue;
            if (es.count(make_pair(l, r))) continue;
            if (k + M - i < N - 1 && get_fath(l) == get_fath(r)) continue;
            if (l + 1 < r) {
                int a = seg_mn_query(1, 1, N, l + 1, r - 1);
                if (a < l) continue;
                int b = seg_mx_query(1, 1, N, l + 1, r - 1);
                if (b > r) continue;
            }
            break;
        }
        if (rd > 1e6) {
            if (k != N - 1) {
                fprintf(stderr, "error: N=%d, M=%d, i=%d, k=%d, rd=%d\n", N, M, i, k, rd);
                exit(0);
            }
            M = i - 1;
            break;
        }
        e[i] = make_pair(l, r);
        es.insert(e[i]);
        k += get_fath(l) != get_fath(r);
        fath[get_fath(l)] = get_fath(r);
        seg_mn_insert(1, 1, N, r, l);
        seg_mx_insert(1, 1, N, l, r);
        M0 = i;
        if (clock() - clk > 120 * 1000) {
            break;
        }
    }

    if (k < N - 1) {
        vector<int> ver;
        for (int i = 1; i <= N; i ++) {
            if (get_fath(i) == i) {
                ver.push_back(i);
            }
        }
        int n = ver.size();
        fprintf(stderr, "  n=%d\n", n);
        assert(n > 2);
        shuffle(ver.begin(), ver.end(), Rand);
        function<void(int,int)> solve = [&] (int l, int r) {
            if (M0 == M || l == r) return;
            e[++ M0] = make_pair(ver[l], ver[r]);
            if (r - l <= 1) return;
            int m = l + 1 + Rand() % (r - l - 1);
            assert(l < m && m < r);
            solve(l, m);
            solve(m, r);
        };
        solve(0, n - 1);
    }
    fprintf(stderr, "M0=%d, M=%d\n", M0, M);
    if (M > M0) M = M0;

    static int p[MAX_N];
    for (int i = 1; i <= N; i ++) p[i] = i;
    if (Ty != "good") shuffle(p + 1, p + 1 + N, Rand);
    shuffle(e + 1, e + 1 + M, Rand);

    fprintf(f, "%d %d\n", N, M);
    for (int i = 1; i <= M; i ++) {
        int x = p[e[i].first];
        int y = p[e[i].second];
        if (Rand() & 1) swap(x, y);
        fprintf(f, "%d %d\n", x, y);
    }
    fclose(f);

    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

void gen_rnd(int N, int M) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    
    set<pair<int,int>> es;
    for (int i = 1; i <= M; i ++) {
        int x, y;
        if (i < N) {
            x = i + 1; 
            y = x >> 1;
            if (x > N * 0.25) y = x - 1;
            if (x > N * 0.50) y = x - 1 - Rand() % 20;
            if (x > N * 0.75) y = Rand() % (x - 1) + 1;
        } else {
            do {
                x = Rand() % N + 1;
                y = Rand() % N + 1;
                if (x > y) swap(x, y);
            } while (x == y || es.count(make_pair(x, y)));
        }
        e[i] = make_pair(x, y);
        es.insert(e[i]);
    }
    
    static int p[MAX_N];
    for (int i = 1; i <= N; i ++) p[i] = i;
    shuffle(p + 1, p + 1 + N, Rand);
    shuffle(e + 1, e + 1 + M, Rand);
    fprintf(f, "%d %d\n", N, M);
    for (int i = 1; i <= M; i ++) {
        int x = p[e[i].first];
        int y = p[e[i].second];
        if (Rand() & 1) swap(x, y);
        fprintf(f, "%d %d\n", x, y);
    }
    fclose(f);

    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(10, 15);
    gen_rnd(200000, 199999);
    gen_rnd(200000, 200000);
    gen_one(300, 500, "good");
    gen_rnd(300, 1000);
    gen_one(300, 597);
    gen_one(300, 400);
    gen_one(66666, 77777);
    return 0;
}