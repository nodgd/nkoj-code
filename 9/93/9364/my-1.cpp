#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

struct Pair {
    int x, y;
    Pair() : x(0), y(0) {}
    Pair(int x_, int y_) : x(x_), y(y_) {}
};

int N, sn;
char s0[MAX_N], s[MAX_N];
int fath[MAX_N << 1], son[MAX_N << 1][2];
int ans[MAX_N];

struct PalinNode {
    int son[2], len, fail;
    PalinNode() {
        clear();
    }
    void clear() {
        son[0] = son[1] = len = fail = 0;
    }
} node[MAX_N << 2];
int total, recyc[MAX_N << 2], rn;
int new_node () {
    if (!rn) return ++ total;
    int i = recyc[rn --];
    node[i].clear();
    return i;
}
struct Palin {
    int l, r, rt1, rt0, l_last, r_last, cnt;
    void init(int pos) {
        l = pos;
        r = pos - 1;
        cnt = 0;
        rt1 = new_node();
        node[rt1].len = -1;
        node[rt1].fail = rt1;
        rt0 = new_node();
        node[rt0].len = 0;
        node[rt0].fail = rt1;
        l_last = r_last = rt1;
        extend_right(s[pos]);
    }
    void extend_right(char c) {
        r ++;
        int p = r_last, q;
        for (; p != rt1 && (r - node[p].len - 1 < l || s[r - node[p].len - 1] != c); p = node[p].fail);
        if (node[p].son[c - '0']) {
            q = node[p].son[c - '0'];
            r_last = q;
            if (r - l + 1 == node[q].len) {
                l_last = q;
            }
        } else {
            q = new_node();
            node[p].son[c - '0'] = q;
            node[q].len = node[p].len + 2;
            cnt ++;
            r_last = q;
            if (r - l + 1 == node[q].len) {
                l_last = q;
            }
            if (p == rt1) {
                node[q].fail = rt0;
            } else {
                p = node[p].fail;
                for (; p != rt1 && (r - node[p].len - 1 < l || s[r - node[p].len - 1] != c); p = node[p].fail);
                if (r - node[p].len - 1 >= l && s[r - node[p].len - 1] == c) {
                    node[q].fail = node[p].son[c - '0'];
                } else {
                    node[q].fail = rt0;
                }
            }
        }
    }
    void extend_left(char c) {
        l --;
        int p = l_last, q;
        for (; p != rt1 && (l + node[p].len + 1 > r || s[l + node[p].len + 1] != c); p = node[p].fail);
        if (node[p].son[c - '0']) {
            q = node[p].son[c - '0'];
            l_last = q;
            if (r - l + 1 == node[q].len) {
                r_last = q;
            }
        } else {
            q = new_node();
            node[p].son[c - '0'] = q;
            node[q].len = node[p].len + 2;
            cnt ++;
            l_last = q;
            if (r - l + 1 == node[q].len) {
                r_last = q;
            }
            if (p == rt1) {
                node[q].fail = rt0;
            } else {
                p = node[p].fail;
                for (; p != rt1 && (l + node[p].len + 1 > r || s[l + node[p].len + 1] != c); p = node[p].fail);
                if (l + node[p].len + 1 <= r && s[l + node[p].len + 1] == c) {
                    node[q].fail = node[p].son[c - '0'];
                } else {
                    node[q].fail = rt0;
                }
            }
        }
    }
    void recycle() {
        queue<int> q;
        q.push(rt1), q.push(rt0);
        while (q.size()) {
            int i = q.front();
            q.pop();
            recyc[++ rn] = i;
            if (node[i].son[0]) {
                q.push(node[i].son[0]);
            }
            if (node[i].son[1]) {
                q.push(node[i].son[1]);
            }
        }

    }
} pa[MAX_N << 1];

int get_fath(int x) {
    return x == fath[x] ? x : fath[x] = get_fath(fath[x]);
}
void dfs_solve(int i) {
    if (i <= N) {
        s[++ sn] = s0[i];
        pa[i].init(sn);
    } else {
        int i0 = son[i][0], i1 = son[i][1];
        dfs_solve(i0);
        dfs_solve(i1);
        if (pa[i0].r - pa[i0].l >= pa[i1].r - pa[i1].l) {
            pa[i1].recycle();
            pa[i] = pa[i0];
            for (int j = pa[i1].l; j <= pa[i1].r; j ++) {
                pa[i].extend_right(s[j]);
            }
        } else {
            pa[i0].recycle();
            pa[i] = pa[i1];
            for (int j = pa[i0].r; j >= pa[i0].l; j --) {
                pa[i].extend_left(s[j]);
            }
        }
        ans[i - N] = pa[i].cnt;
    }
}

int main() {
    scanf("%d", &N);
    scanf("%s", s0 + 1);
    for (int i = 1; i < N << 1; i ++) {
        fath[i] = i;
    }
    for (int i = 1; i < N; i ++) {
        int x, y;
        scanf("%d%d", &x, &y);
        x = get_fath(x);
        y = get_fath(y);
        fath[x] = fath[y] = i + N;
        son[i + N][0] = x;
        son[i + N][1] = y;
    }
    dfs_solve(N * 2 - 1);
    for (int i = 1; i < N; i ++) {
        printf("%d\n", ans[i]);
    }
    return 0;
}