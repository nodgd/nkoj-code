#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;
const int Bs = 300;

int N, M, A, a[MAX_N];
int alast[MAX_N], axpos[Bs + 5];
vector<int> d[MAX_N];
struct Query {
    int op, l, r, x;
    int k, bl;
} q[MAX_N];
inline bool cmp_by_bl(const Query &a, const Query &b) {
    if (a.bl != b.bl) return a.bl < b.bl;
    return a.bl & 1 ? a.r > b.r : a.r < b.r;
}
inline bool cmp_by_r(const Query &a, const Query &b) {
    return a.r < b.r;
}
int ans[MAX_N];

namespace Block {
    int l = 1, r = 0, c[MAX_N];
    bitset<MAX_N> f, g;
    inline void push(int x) {
        if (c[x] ++ == 0) f.set(x), g.set(A - x);
    }
    inline void pop(int x) {
        if (-- c[x] == 0) f.reset(x), g.reset(A - x);
    }
    void move(int ql, int qr) {
        for (; r < qr; push(a[++ r]));
        for (; l > ql; push(a[-- l]));
        for (; r > qr; pop(a[r --]));
        for (; l < ql; pop(a[l ++]));
    }
    bool query_sub(int x) {
        return (f >> x & f).any();
    }
    bool query_add(int x) {
        return (g >> (A - x) & f).any();
    }
    bool query_mul(int x) {
        if (x == 0) return c[0];
        const vector<int> &dx = d[x];
        for (int i = 0, j = (int)dx.size() - 1; i <= j; i ++, j --) {
            if (c[dx[i]] && c[dx[j]]) {
                return true;
            }
        }
        return false;
    }
    bool query_div(int x) {
        if (x == 0) return c[0] && r - l + 1 > c[0];
        if (x > Bs) {
            for (int i = 1; i * x <= A; i ++) {
                if (c[i] && c[i * x]) {
                    return true;
                }
            }
        }
        return false;
    }
    bool (*const query[6])(int) = {
        NULL, query_sub, query_add, query_mul, query_div,
    };
}

int main() {
    scanf("%d%d", &N, &M);
    A = Bs;
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
        A = max(A, a[i]);
    }
    for (int i = 1; i <= M; i ++) {
        scanf("%d%d%d%d", &q[i].op, &q[i].l, &q[i].r, &q[i].x);
        A = max(A, q[i].x);
        q[i].k = i, q[i].bl = (q[i].l - 1) / Bs;
    }
    for (int i = 1; i <= A; i ++) {
        for (int j = i; j <= A; j += i) {
            d[j].push_back(i);
        }
    }
    sort(q + 1, q + 1 + M, cmp_by_bl);
    for (int i = 1; i <= M; i ++) {
        Block::move(q[i].l, q[i].r);
        ans[q[i].k] = Block::query[q[i].op](q[i].x);
    }
    sort(q + 1, q + 1 + M, cmp_by_r);
    for (int i = 1, j = 1; i <= N; i ++) {
        if (a[i])  {
            int ai = a[i];
            alast[ai] = i;
            for (int x = 1; x <= Bs && ai * x <= A; x ++) {
                axpos[x] = max(axpos[x], alast[ai * x]);
            }
            const vector<int> &da = d[ai];
            for (int i = 0, j = (int) da.size() - 1; da[i] <= Bs && j >= 0; i ++, j --) {
                axpos[da[i]] = max(axpos[da[i]], alast[da[j]]);
            }
        }
        for (; j <= M && q[j].r == i; j ++) {
            if (q[j].op == 4 && q[j].x && q[j].x <= Bs) {
                ans[q[j].k] = q[j].l <= axpos[q[j].x];
            }
        }
    }
    for (int i = 1; i <= M; i ++) {
        //printf(ans[i] ? "yuno\n" : "yumi\n");
        printf(ans[i] ? "TAK\n" : "NIE\n");
    }
    return 0;
}