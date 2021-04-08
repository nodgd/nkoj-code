#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 200000 + 5;

int N;
char sa[MAX_N], sb[MAX_N];
int a[MAX_N], b[MAX_N], c[4];
int K, ans[MAX_N];

namespace SplayTree {
    struct Node {
        int val, hav, rev;
        int siz, son[2], fath;
        void do_reverse() {
            rev ^= 1;
            if (val == 1 || val == 2) val ^= 3;
            hav = hav & 9 | (hav & 2) << 1 | (hav & 4) >> 1;
            swap(son[0], son[1]);
        }
    } node[MAX_N];
    int n, root;

    inline int which_son(int i) {
        return node[i].fath && i == node[node[i].fath].son[1];
    }
    inline void update(int i) {
        Node &p = node[i];
        p.siz = node[p.son[0]].siz + node[p.son[1]].siz + 1;
        p.hav = node[p.son[0]].hav | node[p.son[1]].hav | 1 << p.val;
    }
    inline void pushdown(int i) {
        if (!i) return;
        Node &p = node[i];
        if (!p.rev) return;
        p.rev = 0;
        if (p.son[0]) {
            node[p.son[0]].do_reverse();
        }
        if (p.son[1]) {
            node[p.son[1]].do_reverse();
        }
    }
    void rotate(int i) {
        int c = which_son(i);
        int j = node[i].fath, k = node[j].fath;
        (j == root ? root : node[k].son[which_son(j)]) = i;
        node[i].fath = k;
        node[j].fath = i;
        node[node[i].son[c ^ 1]].fath = j;
        node[j].son[c] = node[i].son[c ^ 1];
        node[i].son[c ^ 1] = j;
        update(j), update(i);
    }
    void splay(int i) {
        for (int j; i != root; rotate(i)) {
            j = node[i].fath;
            pushdown(node[j].fath), pushdown(j), pushdown(i);
            if (node[j].fath) {
                rotate(which_son(i) == which_son(j) ? j : i);
            }
        }
        pushdown(i);
    }
    int find_last(int val) {
        for (int i = root; i;) {
            pushdown(i);
            if (node[node[i].son[1]].hav >> val & 1) {
                i = node[i].son[1];
            } else if (node[i].val == val) {
                return splay(i), i;
            } else {
                i = node[i].son[0];
            }
        }
        return 0;
    }
    void run() {
        N >>= 1;
        for (int i = 1; i <= N; i ++) {
            node[i].val = a[i];
            node[i].son[0] = i - 1;
            node[i].fath = i + 1;
            update(i);
        }
        node[root = N].fath = 0;
        for (int k = 1; k <= N; k ++) {
            int val = b[N - k + 1], i;
            for (i = root; i; ) {
                pushdown(i);
                if (node[node[i].son[1]].hav >> val & 1) {
                    i = node[i].son[1];
                } else if (node[i].val == val) {
                    break;
                } else {
                    i = node[i].son[0];
                }
            }
            splay(i); 
            int j = node[i].son[0];
            if (j) {
                ans[++ K] = node[j].siz << 1;
                node[j].do_reverse();
            }
            ans[++ K] = node[j].siz + 1 << 1;
            if (node[i].son[1]) {
                for (j = node[i].son[1]; pushdown(j), node[j].son[0]; j = node[j].son[0]);
                splay(j);
            }
            node[i].do_reverse();
        }
    }
}

int main() {
    scanf("%s%s", sa + 1, sb + 1);
    N = strlen(sa + 1);
    for (int i = 2; i <= N; i += 2) {
        a[i >> 1] = sa[i - 1] - '0' << 1 | sa[i] - '0'; 
        b[i >> 1] = sb[i - 1] - '0' | sb[i] - '0' << 1;
        c[a[i >> 1]] ++, c[b[i >> 1]] --;
    }
    if (c[0] || c[3]) {
        printf("-1\n");
        return 0;
    }
    int ok = c[1] == 0, c1 = c[1], rev_at_last = 0;
    if (!ok) {
        c[1] = c[2] = 0;
        for (int i = 2; i <= N; i += 2) {
            c[a[i >> 1]] ++;
            if (c1 - c[1] + c[2] == 0) {
                ans[++ K] = i;
                reverse(sa + 1, sa + i + 1);
                ok = 1;
                break;
            }
        }
    }
    if (!ok) {
        c[1] = c[2] = 0;
        for (int i = 2; i <= N; i += 2) {
            c[b[i >> 1]] ++;
            if (c1 + c[1] - c[2] == 0) {
                rev_at_last = i;
                reverse(sb + 1, sb + i + 1);
                ok = 1;
                break;
            }
        }
    }
    for (int i = 2; i <= N; i += 2) {
        a[i >> 1] = sa[i - 1] - '0' << 1 | sa[i] - '0'; 
        b[i >> 1] = sb[i - 1] - '0' | sb[i] - '0' << 1;
    }
    SplayTree::run();
    if (rev_at_last) {
        ans[++ K] = rev_at_last;
    }
    printf("%d\n", K);
    for (int i = 1; i <= K; i ++) {
        printf("%d%c", ans[i], i < K ? ' ' : '\n');
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}