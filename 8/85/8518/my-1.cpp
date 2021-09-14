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
inline int read_string(char* s) {
    char* s0 = s;
    for (char ch = read_char(); ch > ' '; ch = read_char()) {
        *s ++ = ch;
    }
    return s - s0;
}

const int MAX_N = 200000 + 5;
const int MAX_E = 1000000 + 5;

int N, M;
int sid[MAX_N];

namespace Trie {
    int root = 1, total = 1;
    int son[MAX_N][26];
    int dfn[MAX_N][2], dfn_;
    int plast[MAX_N], pnext[MAX_N];

    void insert(char s[], int len, int id) {
        int i = root;
        for (int j = 0; j < len; j ++) {
            int c = s[j] - 'a';
            if (!son[i][c]) son[i][c] = ++ total;
            i = son[i][c];
        }
        pnext[id] = plast[i], plast[i] = id;
    }
    bool query(char s[], int len, int &l, int &r) {
        int i = root;
        for (int j = 0; j < len; j ++) {
            int c = s[j] - 'a';
            if (!son[i][c]) return false;
            i = son[i][c];
        }
        l = dfn[i][0], r = dfn[i][1];
        return true;
    }
    void dfs(int i) {
        dfn_ += plast[i] != 0;
        dfn[i][0] = dfn_ + !plast[i];
        for (int j = plast[i]; j; j = pnext[j]) {
            sid[j] = dfn_;
        }
        for (int j = 0; j < 26; j ++) {
            if (son[i][j]) dfs(son[i][j]);
        }
        dfn[i][1] = dfn_;
    }
}

int bc[MAX_N];
int E, eq[MAX_E], Eq, ans[MAX_N];
struct Event {
    int ty, x, y1, y2;
} e[MAX_E], e_[MAX_E];

inline void bit__modify(int p, register int v) {
    if (!p) return;
    for (register int j = p; j <= N; j += j & -j) {
        bc[j] += v;
    }
}
inline int bit__query(int l, int r) {
    register int res = 0;
    for (register int j = r; j >= 1; j -= j & -j) {
        res += bc[j];
    }
    for (register int j = l; j >= 1; j -= j & -j) {
        res -= bc[j];
    }
    return res;
}

void conq_solve(int L, int R) {
    if (L == R) return;
    int Mid = L + R >> 1;
    conq_solve(L, Mid);
    conq_solve(Mid + 1, R);
    if (eq[Mid] - eq[L - 1] < Mid - L + 1 && eq[R] - eq[Mid] > 0) {
        for (int i = L, j = Mid + 1; i <= Mid || j <= R; ) {
            if (i <= Mid && (j > R || e[i].x <= e[j].x)) {
                if (e[i].ty == 0) {
                    bit__modify(e[i].y1, -1);
                    bit__modify(e[i].y2, 1);
                }
                i ++;
            } else {
                if (e[j].ty > 0) {
                    int res = bit__query(e[j].y1, e[j].y2);
                    ans[e[j].ty >> 1] += res * (e[j].ty & 1 ? 1 : -1);
                }
                j ++;
            }
        }
        for (int i = L; i <= Mid; i ++) {
            if (e[i].ty == 0) {
                bit__modify(e[i].y1, 1);
                bit__modify(e[i].y2, -1);
            }
        }
    }
    for (int i = L, j = Mid + 1, k = L; k <= R; ) {
        if (i <= Mid && (j > R || e[i].x <= e[j].x)) {
            e_[k ++] = e[i ++];
        } else {
            e_[k ++] = e[j ++];
        }
    }
    for (int i = L; i <= R; i ++) {
        e[i] = e_[i];
    }
}

int main() {
    static char s[MAX_N];
    N = read_int(), M = read_int();
    for (int i = 1; i <= N; i ++) {
        int len = read_string(s);
        Trie::insert(s, len, i);
    }
    Trie::dfs(Trie::root);
    for (int i = 1; i <= N; i ++) {
        e[++ E] = (Event) {0, sid[i], 0, i};
    }
    for (int i = 1; i <= M; i ++) {
        int op = read_int();
        if (op == 2) {
            int len = read_string(s), tl = 0, tr = 0;
            int k = read_int(), l = read_int(), r = read_int();
            Eq ++;
            if (k <= len && Trie::query(s, k, tl, tr)) {
                e[++ E] = (Event) {Eq << 1, tl - 1, l - 1, r};
                e[++ E] = (Event) {Eq << 1 | 1, tr, l - 1, r};
            }
        } else {
            int p = read_int(), q = read_int();
            e[++ E] = (Event) {0, sid[p], p, q};
            e[++ E] = (Event) {0, sid[q], q, p};
            swap(sid[p], sid[q]);
        }
    }
    for (int i = 1; i <= E; i ++) {
        eq[i] = eq[i - 1] + (e[i].ty > 0);
    }
    conq_solve(1, E);
    for (int i = 1; i <= Eq; i ++) {
        printf("%d\n", ans[i]);
    }
    return 0;
}