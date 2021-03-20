#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

int N, Q, Ty, ans;
char str[MAX_N];

namespace SEG {
    const int MAX_SEG = 30000000 + 5;
    int n, root[MAX_N][2], total_node;
    struct Node {
        int ls, rs, max;
    } node[MAX_SEG];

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
namespace SAM {
    int root, total_node, last_node;
    struct Node {
        int len, fail, end, go[26];
    } node[MAX_N << 1];

    void extend(char ch) {
        ch -= 'a';
        int p = last_node, u = ++ total_node;
        node[u].len = node[p].len + 1;
        last_node = u;
        for (; p && !node[p].go[ch]; p = node[p].fail) {
            node[p].go[ch] = u;
        }
        if (!p) {
            node[u].fail = root;
        } else {
            int q = node[p].go[ch];
            if (node[p].len + 1 == node[q].len) {
                node[u].fail = q;
            } else {
                int v = ++ total_node;
                node[v] = node[q];
                node[v].len = node[p].len + 1;
                node[u].fail = node[q].fail = v;
                for (; p && node[p].go[ch] == q; p = node[p].fail) {
                    node[p].go[ch] = v;
                }
            }
        }

        int x = 0, y = node[u].len;
        SEG::init(y);
        for (p = u; p != root; p = node[p].fail) {
            if (node[p].end != x) {
                // printf("p=%d{len=%d}, ", p, node[p].len);
                x = node[p].end;
                SEG::insert(x, y, node[p].len);
            }
            node[p].end = y;
        }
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
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}