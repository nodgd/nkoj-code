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

typedef long long i64;

const int MAX_N = 100000 + 5;

int T, N, Q;
int trs[MAX_N], trb[MAX_N];
vector<pair<int,int> > va[MAX_N];
vector<int> vq[MAX_N];
int A, ar[MAX_N << 1];
int qx[MAX_N];
i64 qans[MAX_N], vans[MAX_N];

const int Bs = 337;
const int MAX_BN = MAX_N / Bs + 5;

int bid[MAX_BN], Btot;
struct Block {
    int L, R, prev;
    multiset<int> lazy;
    int v[Bs + 5], p[Bs + 5];
    i64 s[Bs + 5];
    void quick_sort(int l, int r) {
        int i = l, j = r;
        int mv = v[l + r >> 1], mp = p[l + r >> 1];
        while (i <= j) {
            for (; v[i] < mv || v[i] == mv && p[i] < mp; i ++);
            for (; mv < v[j] || mv == v[j] && mp < p[j]; j --);
            if (i <= j) {
                swap(v[i], v[j]), swap(p[i], p[j]);
                i ++, j --;
            }
        }
        if (l < j) quick_sort(l, j);
        if (i < r) quick_sort(i, r);
    }
} b[MAX_N + MAX_BN];

// void blocks_print() {
//     printf("blocks_print:\n");
//     for (int i = 0; i * Bs <= Q; i ++) {
//         int k = bid[i];
//         int n = b[k].R - b[k].L;
//         printf("    bid[%d]=%d\n", i, k);
//         printf("        L=%d,R=%d,prev=%d\n", b[k].L, b[k].R, b[k].prev);
//         printf("        lazy=");
//         for (int x: b[k].lazy) {
//             printf("%d,", x);
//         }
//         printf("\n");
//         printf("        (v,p,s)=");
//         for (int j = 0; j <= n; j ++) {
//             printf("(%d,%d,%d)", b[k].v[j], b[k].p[j], b[k].s[j]);
//         }
//         printf("\n");
//     }
//     printf("\n");
//     fflush(stdout);
// }

int block_copy(int k) {
    int kk = ++ Btot;
    b[kk].L = b[k].L;
    b[kk].R = b[k].R;
    b[kk].prev = k;
    b[kk].lazy.clear();
    int n = b[k].R - b[k].L;
    if (1) {
        int *v0 = b[k].v, *v1 = b[kk].v;
        int *p0 = b[k].p, *p1 = b[kk].p;
        for (int j = 0; j <= n; j ++) {
            v1[j] = v0[j], p1[j] = p0[j];
        }
    }
    if (!b[k].lazy.empty()) {
        int lz = *-- b[k].lazy.end();
        int *v = b[kk].v;
        for (int j = 0; j <= n; j ++) {
            v[j] = max(v[j], lz);
        }
    }
    return kk;
}
void block_modify(int k, int ml, int mr, int mv) {
    int n = b[k].R - b[k].L;
    int *p = b[k].p, *v = b[k].v;
    for (int j = 0; j <= n; j ++) {
        if (ml <= p[j] && p[j] <= mr) {
            v[j] = max(v[j], mv);
        }
    }
}
void block_initsum(int k) {
    int n = b[k].R - b[k].L;
    b[k].quick_sort(0, n);
    int *v = b[k].v;
    i64 *s = b[k].s;
    s[n + 1] = 0;
    for (int j = n; j >= 0; j --) {
        s[j] = s[j + 1] + ar[v[j]];
    }
}


// int _tm = 0, _tb = 0, _tq = 0;
void blocks_modify(vector<pair<int,int> > &ua, int Btot_) {
    // _tm -= clock();

    int nua = ua.size();
    // printf("blocks_modify:\n");
    // printf("    ");
    // for (int j = 0; j < nua; j ++) {
    //     int ur = j + 1 < nua ? ua[j + 1].first - 1 : Q;
    //     printf("(%d-%d,%d)", ua[j].first, ur, ua[j].second);
    // }
    // printf("\n");

    int k = -1, ok = 1;
    for (int i = 0, j = 0; i * Bs <= Q && j < nua; ) {
        if (bid[i] != k) {
            if (!ok) block_initsum(k);
            k = bid[i], ok = 1;
        }
        int ul = ua[j].first;
        int ur = j + 1 < nua ? ua[j + 1].first - 1 : Q;
        if (b[k].R < ul) {
            i ++;
        } else if (ur < b[k].L) {
            j ++;
        } else if (ul <= b[k].L && b[k].R <= ur) {
            b[k].lazy.insert(ua[j].second);
            i ++;
        } else {
            if (k <= Btot_) {
                bid[i] = k = block_copy(k);
                ok = 0;
            }
            block_modify(k, ul, ur, ua[j].second);
            ok = 0;
            b[k].R < ur ? i ++ : j ++;
        }
    }
    if (k != -1 && !ok) block_initsum(k);

    // _tm += clock();
}
void blocks_backup(vector<pair<int,int> > &ua, int Btot_) {
    // _tb -= clock();
    int nua = ua.size();
    for (int i = 0, j = 0; i * Bs <= Q && j < nua; ) {
        int k = bid[i];
        for (; j < nua && (j + 1 < nua ? ua[j + 1].first - 1 : Q) < b[k].L; j ++);
        int ul = ua[j].first;
        int ur = j + 1 < nua ? ua[j + 1].first - 1 : Q;
        if (k > Btot_) {
            bid[i] = k = b[k].prev;
            i ++;
        } else {
            b[k].lazy.erase(b[k].lazy.find(ua[j].second));
            i ++;
        }
    }
    // _tb += clock();
}
i64 blocks_query(int qt) {
    // _tq -= clock();
    i64 res = 0;
    for (int i = 0; i * Bs <= qt; i ++) {
        int k = bid[i];
        int n = b[k].R - b[k].L, lz = 0;
        if (b[k].lazy.size()) {
            lz = *-- b[k].lazy.end();
        }
        if (b[k].R <= qt) {
            int j = lower_bound(b[k].v, b[k].v + n + 1, lz) - b[k].v;
            res += 1ll * j * ar[lz] + b[k].s[j];
        } else {
            for (int j = 0; j <= n; j ++) {
                if (b[k].p[j] <= qt) {
                    res += ar[max(b[k].v[j], lz)];
                }
            }
        }
    }
    // _tq += clock();
    return res;
}

void dfs(int u) {
    int Btot_ = Btot;
    // printf("dfs: u=%d  Btot_=%d\n", u, Btot_);
    blocks_modify(va[u], Btot_);

    // assert((int) va[u].size() > Btot - Btot_);
    // printf("u=%d, va.size=%d, Btot+=%d, bid[0]=%d\n", u, (int)va[u].size(), Btot - Btot_, bid[0]);
    // printf("dfs: u=%d after modify\n", u);
    // blocks_print();

    for (int t: vq[u]) {
        qans[t + 1] = blocks_query(t);
    }
    vans[u] = blocks_query(Q);
    for (int v = trs[u]; v; v = trb[v]) {
        dfs(v);
    }
    blocks_backup(va[u], Btot_);
}
int main() {
    T = read_int();
    for (; T --; ) {
        N = read_int(), Q = read_int();
        for (int i = 2; i <= N; i ++) {
            int fa = read_int();
            trb[i] = trs[fa], trs[fa] = i;
        }
        for (int i = 1; i <= N; i ++) {
            int y = read_int();
            va[i].push_back(make_pair(1, y));
            ar[++ A] = y;
        }
        for (int i = 1; i <= Q; i ++) {
            int op = read_int();
            if (op == 1) {
                int x = read_int(), y = read_int();
                if (i == 1) va[x].pop_back();
                va[x].push_back(make_pair(i, y));
                ar[++ A] = y;
            } else {
                qx[i] = read_int();
                vq[qx[i]].push_back(i - 1);
            }
        }
        sort(ar + 1, ar + 1 + A);
        A = unique(ar + 1, ar + 1 + A) - ar - 1;
        for (int i = 1; i <= N; i ++) {
            for (auto &p: va[i]) {
                p.second = lower_bound(ar + 1, ar + 1 + A, p.second) - ar;
            }
        }
        
        // printf("va:\n");
        // for (int i = 1; i <= N; i ++) {
        //     printf("i=%d: ", i);
        //     int n = va[i].size();
        //     for (int j = 0; j < n; j ++) {
        //         printf("(%d-%d,%d)", va[i][j].first, j + 1 < n ? va[i][j + 1].first - 1 : Q, va[i][j].second);
        //     }
        //     printf("\n");
        // }
        // printf("vq:\n");
        // for (int i = 1; i <= N; i ++) {
        //     printf("i=%d: ", i);
        //     for (int t: vq[i]) {
        //         printf("%d,", t);
        //     }
        //     printf("\n");
        // }
        // fflush(stdout);

        for (int i = 0; i * Bs <= Q; i ++) {
            Btot = bid[i] = i;
            b[i].L = max(1, i * Bs);
            b[i].R = min(Q, (i + 1) * Bs - 1);
            b[i].prev = -1;
            b[i].lazy.clear();
            int n = b[i].R - b[i].L;
            for (int j = 0; j <= n; j ++) {
                b[i].v[j] = 0;
                b[i].p[j] = b[i].L + j;
                b[i].s[j] = 0;
            }
        }

        // blocks_print();
        dfs(1);
        for (int i = 1; i <= Q; i ++) {
            if (qx[i]) {
                printf("%lld\n", qans[i]);
            }
        }
        for (int i = 1; i <= N; i ++) {
            printf("%lld\n", vans[i]);
        }
        A = 0;
        for (int i = 1; i <= N; i ++) {
            trs[i] = trb[i] = 0;
            va[i].clear(), vq[i].clear();
        }
        for (int i = 1; i <= Q; i ++) {
            qx[i] = 0, qans[i] = 0;
        }
    }
    fprintf(stderr, "clock=%d\n", clock());
    // fprintf(stderr, "_tm=%d, _tb=%d, _tq=%d\n", _tm, _tb, _tq);
    return 0;
}