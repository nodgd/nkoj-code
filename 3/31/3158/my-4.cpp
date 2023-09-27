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

const int MAX_N = 200000 + 5;
const int MAX_TR = 20000000;
mt19937 Rand(12345);

int N, Q, ans;
int A, a[MAX_N];
set<int> ap[MAX_N];
int cl[MAX_N], cr[MAX_N];

int total;
struct TreapNode {
    int son[2];
    long long key : 24, siz: 24, up: 16;
} node[MAX_TR];
struct Treap {
    int root;
    void __update(int i) {
        node[i].siz = node[node[i].son[0]].siz + node[node[i].son[1]].siz + 1;
    }
    void __rotate(int &i, int c) {
        int j = node[i].son[c];
        node[i].son[c] = node[j].son[c ^ 1];
        node[j].son[c ^ 1] = i;
        node[j].siz = node[i].siz;
        __update(i);
        i = j;
    }
    void __insert(int &i, int k) {
        if (!i) return (void)(i = k);
        node[i].siz ++;
        int c = node[i].key < node[k].key;
        __insert(node[i].son[c], k);
        if (node[node[i].son[c]].up < node[i].up) __rotate(i, c);
    }
    void insert(int key) {
        int k = ++ total;
        node[k].key = key;
        node[k].siz = 1;
        node[k].up = Rand();
        __insert(root, k);
    }
    int __merge(int i, int j) {
        if (!i || !j) return i + j;
        if (node[i].up < node[j].up) {
            node[i].siz += node[j].siz;
            node[i].son[1] = __merge(node[i].son[1], j);
            return i;
        } else {
            node[j].siz += node[i].siz;
            node[j].son[0] = __merge(i, node[j].son[0]);
            return j;
        }
    }
    void __erase(int &i, int key) {
        if (node[i].key == key) {
            i = __merge(node[i].son[0], node[i].son[1]);
            return;
        }
        node[i].siz --;
        int c = node[i].key < key;
        __erase(node[i].son[c], key);
    }
    void erase(int key) {
        __erase(root, key);
    }
    int query(int ql) {
        int i = root, res = 0;
        while (i) {
            if (ql <= node[i].key) {
                res += node[node[i].son[1]].siz + 1;
                i = node[i].son[0];
            } else {
                i = node[i].son[1];
            }
        }
        return res;
    }
} tr[MAX_N];

void modify(int u, int v, int d) {
    if (u < 1)  {
        for (int p = v; p >= 1; p -= p & -p) cl[p] += d;
    } else if (v > N) {
        for (int p = u; p <= N; p += p & -p) cr[p] += d;
    } else {
        for (int p = u; p <= N; p += p & -p) {
            d == 1 ? tr[p].insert(v) : tr[p].erase(v);
        }
    }
}
int query(int l, int r) {
    int res = 0;
    for (int p = l - 1; p >= 1; p -= p & -p) res += cr[p];
    for (int p = r + 1; p <= N; p += p & -p) res += cl[p];
    for (int p = l - 1; r < N && p >= 1; p -= p & -p) {
        res += tr[p].query(r + 1);
    }
    return res;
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
    fprintf(stderr, "clock=%d total=%d\n", clock(), total);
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
            ans = A - query(l, r);
            printf("%d\n", ans);
        }
    }
    fprintf(stderr, "clock=%d total=%d\n", clock(), total);
    return 0;
}