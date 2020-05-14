//二维线段树优化DP
#include <cstdio>
#include <utility>

using namespace std;

typedef pair<int,int> pii;

const int MAX_N = 30000 + 5;
const int MAX_A = 60000 + 5;
const int MAX_SO = 1 << 17 | 5;
const int MAX_SI = 35000000;
const int P = 1000000009;

int n;
int a[MAX_A];
int ap[MAX_N][2];
int b[MAX_A];
int bp[MAX_N][2];
pii f[MAX_N][2][2];
int so_ro[MAX_SO];
int si_total_node;
int si_ls[MAX_SI];
int si_rs[MAX_SI];
pii si_mf[MAX_SI];

pii segment_merge_result(pii r1, pii r2) {
    if (r1.first == r2.first) {
        r1.second += r2.second;
        r1.second -= r1.second >= P ? P : 0;
        return r1;
    } else if (r1.first > r2.first) {
        return r1;
    } else {
        return r2;
    }
}

void segment_inside_insert(int &i, int l, int r, int bpx, pii fg) {
    if (i == 0) {
        i = ++si_total_node;
    }
    si_mf[i] = segment_merge_result(si_mf[i], fg);
    if (l == r) {
        return;
    }
    int mid = l + r >> 1;
    if (bpx <= mid) {
        segment_inside_insert(si_ls[i], l, mid, bpx, fg);
    } else {
        segment_inside_insert(si_rs[i], mid + 1, r, bpx, fg);
    }
}

void segment_outside_insert(int i, int l, int r, int apx, int bpx, pii fg) {
    segment_inside_insert(so_ro[i], 1, n << 1, bpx, fg);
    if (l == r) {
        return;
    }
    int mid = l + r >> 1;
    if (apx <= mid) {
        segment_outside_insert(i << 1, l, mid, apx, bpx, fg);
    } else {
        segment_outside_insert(i << 1 | 1, mid + 1, r, apx, bpx, fg);
    }
}

pii segment_inside_query(int i, int l, int r, int bpx) {
    if (i == 0) {
        return make_pair(0, 0);
    }
    if (r <= bpx) {
        return si_mf[i];
    }
    int mid = l + r >> 1;
    pii res = segment_inside_query(si_ls[i], l, mid, bpx);
    if (mid < bpx) {
        pii tmp = segment_inside_query(si_rs[i], mid + 1, r, bpx);
        res = segment_merge_result(res, tmp);
    }
    return res;
}

pii segment_outside_query(int i, int l, int r, int apx, int bpx) {
    if (r <= apx) {
        return segment_inside_query(so_ro[i], 1, n << 1, bpx);
    }
    int mid = l + r >> 1;
    pii res = segment_outside_query(i << 1, l, mid, apx, bpx);
    if (mid < apx) {
        pii tmp = segment_outside_query(i << 1 | 1, mid + 1, r, apx, bpx);
        res = segment_merge_result(res, tmp);
    }
    return res;
}

int main() {
    scanf("%d", &n);
    for (int i = 1; i <= n << 1; i ++) {
        scanf("%d", &a[i]);
    }
    for (int i = 1; i <= n << 1; i ++) {
        scanf("%d", &b[i]);
    }
    for (int i = 1; i <= n << 1; i ++) {
        if (ap[a[i]][0] == 0) {
            ap[a[i]][0] = i;
        } else {
            ap[a[i]][1] = i;
        }
    }
    for (int i = 1; i <= n << 1; i ++) {
        if (bp[b[i]][0] == 0) {
            bp[b[i]][0] = i;
        } else {
            bp[b[i]][1] = i;
        }
    }
    pii ans = make_pair(0, 0);
    for (int x = 1; x <= n; x ++) {
        //printf("x = %d tot = %d\n", x, si_total_node);
        for (int i = 0; i <= 1; i ++) {
            for (int j = 0; j <= 1; j ++) {
                pii res = segment_outside_query(1, 1, n << 1, ap[x][i], bp[x][j]);
                res.second = res.first ++ == 0 ? 1 : res.second;
                f[x][i][j] = res;
                //printf("x=%d i=%d j=%d, f=%d\n", x, i, j, f[x][i][j]);
            }
        }
        for (int i = 0; i <= 1; i ++) {
            for (int j = 0; j <= 1; j ++) {
                segment_outside_insert(1, 1, n << 1, ap[x][i], bp[x][j], f[x][i][j]);
                ans = segment_merge_result(ans, f[x][i][j]);
            }
        }
    }
    printf("%d\n", ans.first);
    printf("%d\n", ans.second);
    return 0;
}