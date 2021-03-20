// SAM + LCT + 可持久化线段树
#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;
const int MAX_SEG = 20000000 + 5;

int T, N, Q, Ty, ans;
char str[MAX_N];

namespace SEG {
    int n, total_node, rt0[MAX_N], rt1[MAX_N];
    struct Node {
        int ls, rs, max;
    } node[MAX_SEG];
}
namespace LCT {
    struct Node {
        int son[2], fath, end;
    } node[MAX_N << 1];
}
namespace SAM {
    int root, total_node, last_node;
    struct Node {
        int len, fail, go[26];
    } node[MAX_N << 1];
}

namespace SEG {
    void segment_insert(int &i, int l, int r, int pos, int val) {
        node[++ total_node] = node[i];
        node[i = total_node].max = max(node[i].max, val);
        if (l == r) return;
        pos <= l + r >> 1 ? 
        segment_insert(node[i].ls, l, l + r >> 1, pos, val) :
        segment_insert(node[i].rs, l + r + 2 >> 1, r, pos, val);
    }
    int segment_query(int i, int l, int r, int ql, int qr) {
        if (!i || ql <= l && r <= qr) return node[i].max;
        int mid = l + r >> 1, res = 0;
        if (ql <= mid) res = max(res, segment_query(node[i].ls, l, mid, ql, qr));
        if (mid + 1 <= qr) res = max(res, segment_query(node[i].rs, mid + 1, r, ql, qr));
        return res;
    }
    void insert(int x, int y, int len) {
        if (!rt0[y]) rt0[y] = rt0[y - 1], rt1[y] = rt1[y - 1];
        if (!len) return;
        segment_insert(rt0[y], 1, n, x - len + 1, len);
        segment_insert(rt1[y], 1, n, x - len + 1, x);
    }
    int query(int l, int r) {
        int x = segment_query(rt0[r], 1, n, l, n);
        int y = segment_query(rt1[r], 1, n, 1, l);
        return max(x, y + 1 - l);
    }
}
namespace LCT {
    inline bool not_root(int i) {
        int j = node[i].fath;
        return j && (i == node[j].son[0] || i == node[j].son[1]);
    }
    inline int which_son(int i) {
        return i == node[node[i].fath].son[1];
    }
    void rotate(int i) {
        int j = node[i].fath, k = node[j].fath, d = which_son(i);
        if (not_root(j)) node[k].son[which_son(j)] = i;
        node[node[j].fath = i].fath = k;
        node[node[i].son[d ^ 1]].fath = j;
        node[j].son[d] = node[i].son[d ^ 1];
        node[i].son[d ^ 1] = j;
        node[i].end = node[j].end;
    }
    void splay(int i) {
        for (int j; not_root(i); rotate(i)) {
            if (not_root(j = node[i].fath)) {
                rotate(which_son(i) == which_son(j) ? j : i);
            }
        }
    }
    void access(int i, int end) {
        int j = 0, tmp = 0;
        for (; i; node[i].son[1] = j, j = i, i = node[i].fath) {
            splay(i), node[node[i].son[1]].end = node[i].end;
            if (node[i].end != tmp) {
                SEG::insert(tmp = node[i].end, end, SAM::node[i].len);
            }
        }
        if (j && end) node[j].end = end;
    }
    void new_fath(int u, int fa) {
        splay(u);
        node[node[fa].son[0] = node[u].son[0]].fath = fa;
        node[node[u].son[0] = fa].fath = u;
    }
    void add_leaf(int u, int fa) {
        node[u].fath = fa;
        access(u, SAM::node[u].len);
    }
}
namespace SAM {
    void extend(int ch) {
        int p = last_node, q = 0, u = ++ total_node, v = 0;
        node[last_node = u].len = node[p].len + 1;
        for (; p && !node[p].go[ch]; node[p].go[ch] = u, p = node[p].fail);
        if (!p) return LCT::add_leaf(u, node[u].fail = root);
        if (node[p].len + 1 == node[q = node[p].go[ch]].len) return LCT::add_leaf(u, node[u].fail = q);
        node[v = ++ total_node] = node[q], node[v].len = node[p].len + 1;
        node[u].fail = node[q].fail = v;
        LCT::new_fath(q, v), LCT::add_leaf(u, v);
        for (; p && node[p].go[ch] == q; node[p].go[ch] = v, p = node[p].fail);
    }
    void init() {
        root = total_node = last_node = 1;
        for (int i = 1; i <= N; i ++) extend(str[i] - 'a');
    }
    vector<int> tson[MAX_N << 1];
    int D, CZ, dep[MAX_N << 1];
    void dfs(int u) {
        for (int v: tson[u]) D = max(D, dep[v] = dep[u] + 1), dfs(v);
    }
    void verify() {
        for (int i = 1; i <= total_node; i ++) tson[i].clear();
        for (int i = 2; i <= total_node; i ++) tson[node[i].fail].push_back(i);
        for (int i = !(CZ = 0); i <= N; i ++) CZ += str[i] > 'b';
        dfs(1), printf("SAM::total_node=%d,D=%d,CZ=%d  SEG::total_node=%d\n", total_node, D, CZ, SEG::total_node);
    }
}

void gen_str() {
    int N0 = N + Q;
    for (int i = 1; i <= N0; i += 5) {
        sprintf(str + i, "aabab");
    }
    for (int i = 1; i <= 5; i ++) {
        int k = (rand() << 15 | rand()) % N0 + 1;
        str[k] = 'z' - rand() % 10;
    }
    for (int i = 1; i <= 5; i ++) {
        int l, r, ll, rr;
        do {
            l = (rand() << 15 | rand()) % N0 + 1;
            r = (rand() << 15 | rand()) % N0 + 1;
            if (l > r) swap(l, r);
            ll = (rand() << 15 | rand()) % (N0 - (r - l + 1) + 1) + 1;
            rr = ll + r - l;
        } while (r - l + 1 < N * 0.1 || r - l + 1 > N * 0.3 || ll <= l);
        if (i < 5) {
            for (int j = l; j <= r; j ++) {
                str[j - l + ll] = str[j];
            }
        } else {
            for (int i = l; i <= r; i ++) {
                str[i] = rand() % 26 + 'a';
                if (rand() % 5) str[i] = str[i - 1];
            }
        }
    }
    if (T == 9) for (int i = 1; i <= N0; i ++) str[i] = rand() % 26 + 'a';
    if (T == 0) for (int i = 2; i <= N0; i ++) str[i] = rand() % 8 ? str[i - 1] : rand() % 26 + 'a';
}

int main() {
    T = 4;
    N = 20000;
    Q = 20000;
    Ty = 0;
    if (1 <= T && T <= 10) {
        N = T <= 2 ? 100 :
            T <= 4 ? 1000 :
            T == 5 ? 20000 :
            50000;
        Q = T <= 2 ? 200 :
            T <= 4 ? 1000 :
            T == 5 ? 20000 :
            50000;
        Ty= T == 2 || T == 4 || T == 8 ? 26 :
            T == 9 || T == 10 ? 1 : 0;
    }

    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    FILE *fin = fopen(string("data/data" + to_string(T) + ".in").c_str(), "w");
    FILE *fout = fopen(string("data/data" + to_string(T) + ".out").c_str(), "w");

    gen_str();
    for (int i = 1; i <= N; i ++) fprintf(fin, "%c", str[i]);
    fprintf(fin, " %d %d\n", Q, Ty);
    SEG::n = Q + N;
    SAM::init();
    SAM::verify();
    for (int i = 1, op, l, r; i <= Q; i ++) {
        op = rand() % 2 + 1;
        if (T == 6) op = i & 1 ? 1 : 2;
        if (op == 1) {
            int ch = ((str[++ N] - 'a' - ans * Ty) % 26 + 26) % 26 + 'a';
            assert((ch - 'a' + ans * Ty) % 26 + 'a' == str[N]);
            fprintf(fin, "1 %c\n", (char) ch);
            SAM::extend(str[N] - 'a');
        } else {
            do {
                l = (rand() << 15 | rand()) % N + 1;
                r = (rand() << 15 | rand()) % N + 1;
            } while (l >= r);
            if (T == 6) l = 1, r = N;
            int ll = ((l - 1 - ans * Ty) % N + N) % N + 1;
            int rr = ((r - 1 - ans * Ty) % N + N) % N + 1;
            assert((ll - 1 + ans * Ty) % N + 1 == l);
            assert((rr - 1 + ans * Ty) % N + 1 == r);
            fprintf(fin, "2 %d %d\n", ll, rr);
            fprintf(fout, "%d\n", ans = SEG::query(l, r));
        }
    }
    SAM::verify();
    return 0;
}