#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;
const int MAX_SEG = 20000000 + 5;

int N, Q, Ty, ans;
char str[MAX_N];

namespace SEG {
    int n, total_node, root[MAX_N];
    struct Node {
        int ls, rs, max[2];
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
    void segment_insert(int &i, int l, int r, int pos, int val[]) {
        node[++ total_node] = node[i], i = total_node;
        node[i].max[0] = max(node[i].max[0], val[0]);
        node[i].max[1] = max(node[i].max[1], val[1]);
        if (l == r) return;
        pos <= l + r >> 1 ? 
        segment_insert(node[i].ls, l, l + r >> 1, pos, val) :
        segment_insert(node[i].rs, l + r + 2 >> 1, r, pos, val);
    }
    int segment_query(int i, int l, int r, int ql, int qr, int ty) {
        if (!i || ql <= l && r <= qr) return node[i].max[ty];
        int mid = l + r >> 1, res = 0;
        if (ql <= mid) res = max(res, segment_query(node[i].ls, l, mid, ql, qr, ty));
        if (mid + 1 <= qr) res = max(res, segment_query(node[i].rs, mid + 1, r, ql, qr, ty));
        return res;
    }
    void insert(int x, int y, int len) {
        if (!root[y]) root[y] = root[y - 1];
        if (!len) return;
        int val[2] = {len, x};
        segment_insert(root[y], 1, n, x - len + 1, val);
    }
    int query(int l, int r) {
        int x = segment_query(root[r], 1, n, l, n, 0);
        int y = segment_query(root[r], 1, n, 1, l, 1);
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
}

int main() {
    scanf("%s%d%d", str + 1, &Q, &Ty);
    SEG::n = Q + (N = strlen(str + 1));
    SAM::init();
    for (int i = 1, op, l, r; i <= Q; i ++) {
        scanf("%d", &op);
        if (op == 1) {
            scanf("%s", str + ++ N);
            str[N] = (str[N] - 'a' + ans * Ty) % 26 + 'a';
            SAM::extend(str[N] - 'a');
        } else {
            scanf("%d%d", &l, &r);
            l = (l - 1 + ans * Ty) % N + 1;
            r = (r - 1 + ans * Ty) % N + 1;
            printf("%d\n", ans = SEG::query(l, r));
        }
    }
    return 0;
}