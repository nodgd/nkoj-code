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
inline void write_int(int x) {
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

int N, M, Q;
struct Swap {
    int x, y;
    bool operator < (const Swap &t) const {
        return y < t.y;
    }
} a[MAX_N], b[MAX_N];

vector<int> vy[MAX_N];
int vh[MAX_N], vh_;
int get_id(int y, int x) {
    int i = lower_bound(vy[x].begin(), vy[x].end(), y) - vy[x].begin();
    return vh[x] + i;
}

struct SplayNode {
    int fath, son[2];
} node[MAX_N * 5];
int which_son(int i) {
    return i == node[node[i].fath].son[1];
}
void rotate(int i) {
    int j = node[i].fath, k = node[j].fath, c = which_son(i);
    if (k) node[k].son[which_son(j)] = i;
    node[i].fath = k, node[j].fath = i;
    node[node[i].son[c ^ 1]].fath = j;
    node[j].son[c] = node[i].son[c ^ 1];
    node[i].son[c ^ 1] = j;
}
void splay(int i) {
    for (int j; (j = node[i].fath) != 0; rotate(i)) {
        if (node[j].fath) {
            rotate(which_son(i) == which_son(j) ? j : i);
        }
    }
}
void splay_modify(int u, int v) {
    splay(u), splay(v);
    swap(node[u].son[0], node[v].son[0]);
    node[node[u].son[0]].fath = u;
    node[node[v].son[0]].fath = v;
}
int splay_query(int u) {
    for (splay(u); node[u].son[0]; u = node[u].son[0]);
    return splay(u), lower_bound(vh + 1, vh + 1 + N, u) - vh;
}
void splay_init() {
    sort(a + 1, a + 1 + M);
    for (int i = 1; i <= M; i ++) {
        vy[a[i].x].push_back(a[i].y);
        vy[a[i].x + 1].push_back(a[i].y);
    }
    for (int i = 1; i <= Q; i ++) {
        vy[b[i].x].push_back(b[i].y);
        vy[b[i].x + 1].push_back(b[i].y);
    }
    for (int i = 1; i <= N; i ++) {
        vy[i].push_back(0);
        sort(vy[i].begin(), vy[i].end());
        int n = unique(vy[i].begin(), vy[i].end()) - vy[i].begin();
        vy[i].resize(n);
        vh[i] = vh_ + 1, vh_ += n;
        for (int j = 1; j < n; j ++) {
            int u = vh[i] + j;
            node[u].fath = u - 1;
            node[u - 1].son[1] = u;
        }
    }
}

int arr[MAX_N], pos[MAX_N];
struct Event {
    int p, x, t, f;
    void set(int p_, int x_, int t_) {
        p = p_, x = x_, t = t_;
    }
} e[MAX_N * 5];
int E, ei[MAX_N  * 5], ei_[MAX_N * 5], c[MAX_N];
i64 ans;

void simulate() {
    for (int i = 1; i <= N; i ++) arr[i] = i;
    for (int i = 1; i <= M; i ++) {
        int u = get_id(a[i].y, a[i].x);
        int v = get_id(a[i].y, a[i].x + 1);
        swap(arr[a[i].x], arr[a[i].x + 1]);
        splay_modify(u, v);
    }
    for (int i = 1; i <= N; i ++) {
        pos[arr[i]] = i;
        e[++ E].set(i, arr[i], 1);
        for (int j = arr[i]; j <= N; j += j & -j) ans += c[j];
        for (int j = arr[i]; j >= 1; j -= j & -j) c[j] ++;
    }
    for (int i = 1; i <= N; i ++) c[i] = 0;
    for (int i = 1; i <= Q; i ++) {
        int u = get_id(b[i].y, b[i].x);
        int v = get_id(b[i].y, b[i].x + 1);
        splay_modify(u, v);
        int x = splay_query(u);
        int y = splay_query(v);
        int px = pos[x], py = pos[y];
        if (px > py) swap(x, y), swap(px, py);
        e[++ E].set(px, x, -1);
        e[++ E].set(py, y, -1);
        e[++ E].set(px, y, 1);
        e[++ E].set(py, x, 1);
        swap(arr[px], arr[py]);
        swap(pos[x], pos[y]);
    }
}

void cdq_add(Event &t) {
    for (int j = t.x; j >= 1; j -= j & -j) c[j] += t.t;
}
void cdq_qry(Event &t) {
    for (int j = t.x + 1; j <= N; j += j & -j) t.f += c[j];
}
void cdq_clr(Event &t) {
    for (int j = t.x; j >= 1; j -= j & -j) c[j] = 0;
}
void cdq_solve(int l, int r) {
    if (l == r || r <= N) return;
    int mid = l + r >> 1;
    if (l == 1 && r == E) mid = N;
    cdq_solve(l, mid);
    cdq_solve(mid + 1, r);
    for (int i = l, j = mid + 1, k = l; i <= mid || j <= r; ) {
        if (i <= mid && (j > r || e[ei[i]].p < e[ei[j]].p)) {
            cdq_add(e[ei[i]]), ei_[k ++] = ei[i ++];
        } else {
            cdq_qry(e[ei[j]]), ei_[k ++] = ei[j ++];
        }
    }
    for (int i = l; i <= mid; i ++) cdq_clr(e[ei[i]]);
    for (int i = l; i <= r; i ++) ei[i] = ei_[i];
}

int main() {
    N = read_int(), M = read_int(), Q = read_int();
    for (int i = 1; i <= M; i ++) {
        a[i].y = read_int(), a[i].x = read_int();
    }
    for (int i = 1, o; i <= Q; i ++) {
        b[i].y = read_int(), b[i].x = read_int();
    }

    splay_init();
    simulate();
    for (int i = 1; i <= E; i ++) ei[i] = i;
    cdq_solve(1, E);
    for (int i = 1, j = N + 1; i <= Q; i ++) {
        for (; j <= N + i * 4; j ++) {
            ans += e[j].f * 2 * e[j].t;
        }
        write_int(-- ans), write_char('\n');
    }
    write_flush();
    
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}