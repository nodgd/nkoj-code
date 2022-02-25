#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 300000 + 5;
const int MAX_SEG = 1 << 20 | 5;

int T, N, M;
int a[MAX_N];
struct Point {
    int v, c;
} p[MAX_N];
vector<int> bad[MAX_N];
vector<int> co[MAX_SEG];
long long ans;

long long cross(int i, int j, int k) {
    return 
    1ll * (p[j].v - p[i].v) * (p[k].c - p[i].c) - 
    1ll * (p[k].v - p[i].v) * (p[j].c - p[i].c);
}
void convex_query(const vector<int> &c, int k) {
    int l = 0, r = c.size() - 1;
    Point q = p[k];
    swap(q.v, q.c);
    while (l < r) {
        int mid = l + r >> 1;
        int i = c[mid], j = c[mid + 1];
        long long tmp = 1ll * q.v * (p[i].v - p[j].v) + 1ll * q.c * (p[i].c - p[j].c);
        if (tmp >= 0) {
            r = mid;
        } else {
            l = mid + 1;
        }
    }
    int i = c[l];
    long long tmp = 1ll * (p[i].v + p[k].v) * (p[i].c + p[k].c);
    // printf("    k=%d, i=%d, tmp=%lld\n", k, i, tmp);
    ans = max(ans, tmp);
}
void segment_build(int i, int l, int r) {
    int n = 0;
    vector<int> &c = co[i];
    for (int j = l; j <= r; j ++) {
        while (n >= 2 && cross(c[n - 2], c[n - 1], j) >= 0) {
            c.pop_back(), n --;
        }
        c.push_back(j), n ++;
    }
    if (l < r) {
        int mid = l + r >> 1;
        segment_build(i << 1, l, mid);
        segment_build(i << 1 | 1, mid + 1, r);
    }
}
void segment_query(int i, int l, int r, int ql, int qr, int k) {
    if (ql <= l && r <= qr) {
        convex_query(co[i], k);
        return;
    }
    int mid = l + r >> 1;
    if (ql <= mid) {
        segment_query(i << 1, l, mid, ql, qr, k);
    }
    if (mid + 1 <= qr) {
        segment_query(i << 1 | 1, mid + 1, r, ql, qr, k);
    }
}
void segment_clear(int i, int l, int r) {
    vector<int>().swap(co[i]);
    if (l < r) {
        int mid = l + r >> 1;
        segment_clear(i << 1, l, mid);
        segment_clear(i << 1 | 1, mid + 1, r);
    }
}

int main() {
    for (scanf("%d", &T); T --; ) {
        scanf("%d%d", &N, &M);
        for (int i = 1; i <= N; i ++) {
            scanf("%d", &a[i]);
        }
        sort(a + 1, a + 1 + N);
        int n = 0;
        for (int i = 1; i <= N; i ++) {
            if (!n || a[i] != p[n].v) {
                p[++ n].v = a[i];
                p[n].c = 0;
            }
            p[n].c ++;
        }
        N = n;
        for (int i = 1; i <= N; i ++) {
            a[i] = p[i].v;
            // printf("(%d,%d)", p[i].v, p[i].c);
        }
        // printf("\n");

        segment_build(1, 1, N);
        for (int i = 1; i <= M; i ++) {
            int x, y;
            scanf("%d%d", &x, &y);
            if (x > y) swap(x, y);
            x = lower_bound(a + 1, a + 1 + N, x) - a;
            y = lower_bound(a + 1, a + 1 + N, y) - a;
            bad[y].push_back(x);
        }
        ans = 0;
        for (int i = 1; i <= N; i ++) {
            sort(bad[i].begin(), bad[i].end());
            bad[i].push_back(i);
            int l = 1;
            for (int x: bad[i]) {
                if (l <= x - 1) {
                    // printf("i=%d, q=[%d,%d]\n", i, l, x - 1);
                    segment_query(1, 1, N, l, x - 1, i);
                }
                l = x + 1;
            }
        }
        printf("%lld\n", ans);

        segment_clear(1, 1, N);
        for (int i = 1; i <= N; i ++) {
            bad[i].clear();
        }
    }
    return 0;
}