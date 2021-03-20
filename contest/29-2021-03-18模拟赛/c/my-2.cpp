#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

int N, Q, Ty, ans;
char str[MAX_N];

namespace SEG {
    const int MAX_SEG = 30000000 + 5;
    int n, root[MAX_N][2], total_node, last_y;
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
    void init(int y) {
        root[y][0] = root[y - 1][0];
        root[y][1] = root[y - 1][1];
    }
    void segment_insert(int &i, int l, int r, int pos, int val) {
        node[++ total_node] = node[i];
        node[i = total_node].max = max(node[i].max, val);
        if (l == r) return;
        int mid = l + r >> 1;
        if (pos <= mid) {
            segment_insert(node[i].ls, l, mid, pos, val);
        } else {
            segment_insert(node[i].rs, mid + 1, r, pos, val);
        }
    }
    int segment_query(int i, int l, int r, int ql, int qr) {
        if (!i || ql <= l && r <= qr) {
            return node[i].max;
        }
        int mid = l + r >> 1, res = 0;
        if (ql <= mid) {
            res = max(res, segment_query(node[i].ls, l, mid, ql, qr));
        }
        if (mid + 1 <= qr) {
            res = max(res, segment_query(node[i].rs, mid + 1, r, ql, qr));
        }
        return res;
    }
    void insert(int x, int y, int len) {
        for (; last_y < y; last_y ++) {
            root[last_y + 1][0] = root[last_y][0];
            root[last_y + 1][1] = root[last_y][1];
        }
        if (len == 0) return;
        // int k = 0;
        // for (; str[x - k] == str[y - k]; k ++);
        // printf("SEG::insert  x=%d,y=%d,len=%d", x, y, len);
        // if (k != len) printf("    k=%d", k);
        // printf("\n");

        segment_insert(root[y][0], 1, n, x - len + 1, len);
        segment_insert(root[y][1], 1, n, x - len + 1, x);
    }
    int query(int l, int r) {
        int x = segment_query(root[r][0], 1, n, l, n);
        int y = segment_query(root[r][1], 1, n, 1, l);
        return max(x, y + 1 - l);
    }
}
namespace LCT {
    void print() {
        printf("                        LCT::print\n");
        for (int i = 1; i <= SAM::total_node; i ++) {
            printf("                        node[%d]={son=%d,%d, fath=%d, end=%d}\n", i,
                node[i].son[0], node[i].son[1], node[i].fath, node[i].end
            );
        }
        printf("\n");
    }
    inline bool is_root(int i) {
        int j = node[i].fath;
        return !j || i != node[j].son[0] && i != node[j].son[1];
    }
    inline int which_son(int i) {
        int j = node[i].fath;
        return i == node[j].son[1];
    }
    void rotate(int i) {
        int j = node[i].fath;
        int k = node[j].fath;
        int d = which_son(i);
        if (!is_root(j)) node[k].son[which_son(j)] = i;
        node[i].fath = k;
        node[j].fath = i;
        node[node[i].son[d ^ 1]].fath = j;
        node[j].son[d] = node[i].son[d ^ 1];
        node[i].son[d ^ 1] = j;
        swap(node[i].end, node[j].end);
    }
    void splay(int i) {
        while (!is_root(i)) {
            int j = node[i].fath;
            // printf("    splay: i=%d,j=%d\n", i, j);
            if (!is_root(j)) {
                rotate(which_son(i) == which_son(j) ? j : i);
            }
            rotate(i);
        }
    }
    void access(int i, int end) {
        int j = 0, tmp = 0;
        // printf("    access: i=%d \n", i);
        for (; i; j = i, i = node[i].fath) {
            splay(i);
            // printf("    access: i=%d(end=%d), j=%d, tmp=%d, end=%d\n", i, node[i].end, j, tmp, end);
            if (node[i].son[1]) {
                node[node[i].son[1]].end = node[i].end;
            }
            if (end && node[i].end != tmp) {
                SEG::insert(node[i].end, end, SAM::node[i].len);
                tmp = node[i].end;
            }
            node[i].son[1] = j;
        }
        if (j && end) node[j].end = end;
    }
    void new_fath(int u, int fa) {
        splay(u);
        if (node[u].son[0]) {
            int v = node[u].son[0];
            node[v].fath = fa;
            node[fa].son[0] = v;
        }
        node[u].son[0] = fa;
        node[fa].fath = u;
    }
    void add_leaf(int u, int fa) {
        node[u].fath = fa;
        access(u, SAM::node[u].len);
    }
}
namespace SAM {
    void extend(char ch) {
        ch -= 'a';
        int p = last_node, u = ++ total_node;
        node[u].len = node[p].len + 1;
        last_node = u;
        // printf("u=%d, ch=%d, len=%d\n", u, (int) ch, node[u].len);
        for (; p && !node[p].go[ch]; p = node[p].fail) {
            node[p].go[ch] = u;
        }
        if (!p) {
            // printf("    if\n");
            node[u].fail = root;
            LCT::add_leaf(u, root);
        } else {
            int q = node[p].go[ch];
            if (node[p].len + 1 == node[q].len) {
                // printf("    else if\n");
                node[u].fail = q;
                LCT::add_leaf(u, q);
            } else {
                int v = ++ total_node;
                node[v] = node[q];
                node[v].len = node[p].len + 1;
                node[u].fail = node[q].fail = v;
                int w = node[v].fail;
                // printf("    else u=%d,v=%d,q=%d,w=%d\n", u, v, q, w);
                LCT::new_fath(q, v);
                LCT::add_leaf(u, v);
                for (; p && node[p].go[ch] == q; p = node[p].fail) {
                    node[p].go[ch] = v;
                }
            }
        }
        // printf("u=%d\n", u);
        // LCT::print();
    }
    void init() {
        root = total_node = last_node = 1;
        for (int i = 1; i <= N; i ++) {
            extend(str[i]);
        }
    }
}

int main() {
    scanf("%s%d%d", str + 1, &Q, &Ty);
    // scanf("%s%d", str + 1, &Q), Ty = 1;
    N = strlen(str + 1);
    SEG::n = N + Q;
    SAM::init();
    for (int i = 1; i <= Q; i ++) {
        int op, l, r;
        char ch[5];
        scanf("%d", &op);
        if (op == 1) {
            scanf("%s", str + ++ N);
            str[N] = (str[N] - 'a' + ans * Ty) % 26 + 'a';
            SAM::extend(str[N]);
        } else {
            scanf("%d%d", &l, &r);
            l = (l - 1 + ans * Ty) % N + 1;
            r = (r - 1 + ans * Ty) % N + 1;
            ans = SEG::query(l, r);
            printf("%d\n", ans);
        }
    }
    fprintf(stderr, "clock=%d, SAM=%d, SEG=%d\n", clock(), SAM::total_node, SEG::total_node);
    return 0;
}