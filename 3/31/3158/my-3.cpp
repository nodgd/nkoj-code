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

const int MAX_N = 200000 + 5;
const int MAX_SEG = 40000000;

int N, Q, ans;
int A, a[MAX_N];
set<int> ap[MAX_N];
int cl[MAX_N], cr[MAX_N];

int total, root[MAX_N];
struct SegmentNode {
    int ls, rs, sum;
} node[MAX_SEG];

#define mid (l + r >> 1)
void segment_add(int &i, int l, int r, int p, int d) {
    i = i ? i : ++ total, node[i].sum += d;
    assert(total < MAX_SEG);
    if (l < r) p <= mid ? 
    segment_add(node[i].ls, l, mid, p, d) :
    segment_add(node[i].rs, mid + 1, r, p, d);
}
int segment_query(int i, int l, int r, int ql) {
    int res = 0;
    while (i && l < r) {
        if (ql <= mid) {
            res += node[node[i].rs].sum;
            r = mid, i = node[i].ls;
        } else {
            l = mid + 1, i = node[i].rs;
        }
    }
    return res + node[i].sum;
}
#undef mid

void modify(int p, int v, int d) {
    if (p < 1)  {
        for (; v >= 1; v -= v & -v) cl[v] += d;
    } else if (v > N) {
        for (; p <= N; p += p & -p) cr[p] += d;
    } else {
        for (; p <= N; p += p & -p) segment_add(root[p], p, N, v, d);
    }
}
void get_neighbor(const set<int> &s, int p, int &l, int &r) {
    auto i = s.find(p), j = i;
    l = i == s.begin() ? 0 : *-- i;
    r = ++ j == s.end() ? N + 1 : *j;
}

int main() {
    N = read_int(), Q = read_int();
    for (int i = 1, j; i <= N; i ++) {
        a[i] = read_int();
        ap[a[i]].insert(i);
    }
    for (int x = 1, l; x <= N; x ++) {
        if (ap[x].empty()) continue;
        A ++, l = 0;
        for (int p: ap[x]) modify(l, p, 1), l = p;
        modify(l, N + 1, 1);
    }
    for (int i = 1; i <= Q; i ++) {
        char op = read_char();
        for (; op < 'A'; op = read_char());
        int k = read_int() ^ ans, y = read_int() ^ ans, x, l = k, r = y;
        if (op == 'C') {
            assert(1 <= k && k <= N && 1 <= y && y <= N);
            if ((x = a[k]) == y) continue;
            get_neighbor(ap[x], k, l, r);
            modify(l, k, -1);
            modify(k, r, -1);
            if (1 <= l || r <= N) modify(l, r, 1);
            ap[x].erase(k);
            A -= ap[x].empty();
            a[k] = y;
            A += ap[y].empty();
            ap[y].insert(k);
            get_neighbor(ap[y], k, l, r);
            modify(l, k, 1);
            modify(k, r, 1);
            if (1 <= l || r <= N) modify(l, r, -1);
        } else {
            assert(1 <= l && l <= r && r <= N);
            ans = A;
            for (int p = l - 1; p >= 1; p -= p & -p) ans -= cr[p];
            for (int p = l - 1; r < N && p >= 1; p -= p & -p) {
                ans -= segment_query(root[p], p, N, r + 1);
            }
            for (int p = r + 1; p <= N; p += p & -p) ans -= cl[p];
            write_int(ans), write_char('\n');
        }
    }
    write_flush();
    fprintf(stderr, "clock=%d total=%d\n", clock(), total);
    return 0;
}