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
inline void write_int(i64 x) {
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
const int Bs = 337;
const int MAX_B = MAX_N / Bs + 5;

int T, N, M, Q;
int son[MAX_N], bro[MAX_N];
vector<pair<int,int>> val[MAX_N];
vector<pair<int,int>> qry[MAX_N];
i64 qans[MAX_N << 1];

struct Block {
    Block* prev;
    int l, r, k;
    i64 sum;
    pair<int,int> val[Bs + 5];
    stack<int> lazy;
    
    Block() {
        prev = NULL;
        l = r = k = 0;
        sum = 0;
    }
};
int Bn;
Block *b[MAX_B];

void modify(int l, int r, int v) {
    for (int i = (l - 1) / Bs; i * Bs + 1 <= r; i ++) {
        Block &bi = *b[i];
        if (v < bi.lazy.top()) continue;
        if (l <= bi.l && bi.r <= r) {
            bi.lazy.push(v);
            for (; bi.k >= 0 && bi.val[bi.k].first <= v; bi.k --) {
                bi.sum -= bi.val[bi.k].first;
            }
        } else {
            Block *b_ = new Block(), &bj = *b_;
            bj.prev = b[i], b[i] = b_;
            bj.l = bi.l, bj.r = bi.r;
            static pair<int,int> v1[Bs + 5], v2[Bs + 5];
            int n1 = 0, n2 = 0, lz = bi.lazy.top();
            for (int i = 0; i <= bi.r - bi.l; i ++) {
                if (l <= bi.val[i].second && bi.val[i].second <= r) {
                    v1[n1 ++] = bi.val[i];
                } else {
                    v2[n2 ++] = bi.val[i];
                }
            }
            for (int i = 0; i < n1; i ++) {
                v1[i].first = max(v1[i].first, v);
                
            }
            for (int j = 0; j < n2; j ++) {
                v2[j].first = max(v2[j].first, lz);
            }
            bj.k = bj.r - bj.l;
            bj.sum = 0;
            for (int i = 0, j = 0, k = 0; i < n1 || j < n2; k ++) {
                if (i < n1 && (j >= n2 || v1[i] >= v2[j])) {
                    bj.val[k] = v1[i ++];
                } else {
                    bj.val[k] = v2[j ++];
                }
                bj.sum += bj.val[k].first;
            }
            bj.lazy.push(lz);
            for (; bj.k >= 0 && bj.val[bj.k].first <= lz; bj.k --) {
                bj.sum -= bj.val[bj.k].first;
            }
        }
    }
}
void backup(int l, int r, int v) {
    for (int i = (l - 1) / Bs; i * Bs + 1 <= r; i ++) {
        Block &bi = *b[i], *bi_ = b[i];
        if (bi.lazy.top() > v) continue;
        if (l <= bi.l && bi.r <= r) {
            bi.lazy.pop();
            int lz = bi.lazy.top();
            for (; bi.k < bi.r - bi.l && bi.val[bi.k + 1].first > lz; bi.k ++) {
                bi.sum += bi.val[bi.k + 1].first;
            }
        } else {
            b[i] = bi.prev;
            delete bi_;
        }
    }
}
i64 query(int r) {
    i64 res = 0;
    for (int i = 0; i * Bs + 1 <= r; i ++) {
        Block &bi = *b[i];
        int lz = bi.lazy.top();
        if (bi.r <= r) {
            res += bi.sum + 1ll * lz * (bi.r - bi.l - bi.k);
        } else {
            for (int j = 0; j <= bi.r - bi.l; j ++) {
                if (bi.val[j].second <= r) {
                    res += max(bi.val[j].first, lz);
                }
            }
        }
    }
    return res;
}

void dfs_solve(int u) {
    for (int i = 0; i < (int)val[u].size(); i ++) {
        int t = i + 1 < (int)val[u].size() ? val[u][i + 1].first - 1 : M;
        modify(val[u][i].first, t, val[u][i].second);
    }
    for (int i = qry[u].size() - 1; i >= 0; i --) {
        qans[qry[u][i].second] = query(qry[u][i].first);
    }
    for (int v = son[u]; v; v = bro[v]) {
        dfs_solve(v);
    }
    for (int i = val[u].size() - 1; i >= 0; i --) {
        int t = i + 1 < (int)val[u].size() ? val[u][i + 1].first - 1 : M;
        backup(val[u][i].first, t, val[u][i].second);
    }
}
int main() {
    M = 100000;
    Bn = (M - 1) / Bs + 1;
    for (int i = 0; i < Bn; i ++) {
        b[i] = new Block();
        Block &bi = *b[i];
        bi.l = i * Bs + 1;
        bi.r = (i + 1) * Bs;
        for (int j = 0; j <= bi.r - bi.l; j ++) {
            bi.val[j] = make_pair(0, j + bi.l);
        }
        bi.lazy.push(0);
        bi.k = -1, bi.sum = 0;
    }
    for (T = read_int(); T --; ) {
        N = read_int(), M = read_int();
        for (int i = 2; i <= N; i ++) {
            int fa = read_int();
            bro[i] = son[fa], son[fa] = i;
        }
        for (int i = 1; i <= N; i ++) {
            int v = read_int();
            val[i].push_back(make_pair(1, v));
        }
        for (int i = 1; i <= M; i ++) {
            int op = read_int(), u = read_int();
            if (op == 1) {
                int v = read_int();
                if (val[u].back().first == i) val[u].pop_back();
                val[u].push_back(make_pair(i, v));
            } else {
                qry[u].push_back(make_pair(i - 1, ++ Q));
            }
        }
        for (int i = 1; i <= N; i ++) {
            qry[i].push_back(make_pair(M, ++ Q));
        }
        dfs_solve(1);
        for (int i = 1; i <= Q; i ++) {
            write_int(qans[i]), write_char('\n');
        }
        for (int i = 1; i <= N; i ++) {
            val[i].clear();
            qry[i].clear();
            son[i] = bro[i] = 0;
        }
        Q = 0;
    }
    write_flush();
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}