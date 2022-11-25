#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

int N, M;
struct Require {
    int op, l, r, x;
    bool operator < (const Require &t) const {
        return r - l < t.r - t.l;
    }
} b[MAX_N];
int ans[MAX_N];
int a[MAX_N], c[2][MAX_N], al[MAX_N], ar[MAX_N];

int get_al(int i) {
    return i == al[i] ? i : al[i] = get_al(al[i]);
}
int get_ar(int i) {
    return i == ar[i] ? i : ar[i] = get_ar(ar[i]);
}
void modify(int i, int x) {
    printf("modify: i=%d,x=%d\n", i, x);
    fflush(stdout);
    a[i] = x, al[i] = i - 1, ar[i] = i + 1;
    for (int *cx = c[x]; i >= 1; i -= i & -i) cx[i] ++;
}
int query(int cx[], int l, int r) {
    int res = 0;
    for (int j = r; j >= 1; j -= j & -j) res += cx[j];
    for (int j = l; j >= 1; j -= j & -j) res -= cx[j];
    return res;
}

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= M; i ++) {
        scanf("%d%d%d%d", &b[i].op, &b[i].l, &b[i].r, &b[i].x);
        b[i].op &= 1, b[i].l --;
    }
    al[0] = 0, ar[N + 1] = N + 1;
    for (int k = 0; k < 20; k ++) {
        printf("[k=%d]\n", k);
        fflush(stdout);
        for (int i = 1; i <= N; i ++) {
            al[i] = ar[i] = i;
        }
        for (int i = 1; i <= M; i ++) {
            int x = b[i].x >> k & 1;
            printf("    i=%d\n", i);
            fflush(stdout);
            if (b[i].op == x) continue;
            printf("    i=%d, b[i].l=%d, b[i].r=%d\n", i, b[i].l, b[i].r);
            fflush(stdout);
            for (int j = b[i].r; (j = get_al(j)) > b[i].l; modify(j, x));
        }
        printf("    k=%d\n", k);
        fflush(stdout);
        vector<Require> bb, bb_;
        bb.clear();
        for (int i = 1; i <= M; i ++) {
            int x = b[i].x >> k & 1;
            if (b[i].op != x) continue;
            int l = get_ar(b[i].l), r = get_al(b[i].l);
            bb.push_back((Require){b[i].op, l, r, x});
        }
        for (int ff = 1; ff && bb.size();) {
            sort(bb.begin(), bb.end());
            bb_.clear();
            for (auto &q: bb) {
                int l = get_ar(q.l), r = get_al(q.l);
                if (query(c[q.x], q.l, q.r)) continue;
                if (l == r) modify(l, q.x);
                else bb_.push_back((Require){q.op, l, r, q.x});
            }
            ff = 0;
            for (auto &q: bb_) {
                q.l = get_ar(q.l), q.r = get_al(q.r);
                ff |= q.l == q.r;
            }
            bb.swap(bb_);
        }
        printf("a=");
        for (int i = 1, t = 0; i <= N; i ++) {
            if (ar[i] == i) a[i] = t, t ^= 1;
            printf("%d,", a[i]);
            ans[i] |= a[i] << k;
        }
        printf("\n");
        fflush(stdout);
    }
    for (int i = 1; i <= N; i ++) {
        printf("%d%c", ans[i], i < N ? ' ' : '\n');
    }
    return 0;
}