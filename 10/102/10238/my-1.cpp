#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
const int MAX_N = 100000 + 5;
const int MAX_SEG = 1 << 18 | 5;
const int P = 1000000007;

int Q, N;
i64 qd[MAX_N], vd[MAX_N];
int qb[MAX_N];

struct SegmentNode {
    i64 sum, out, ans;
} node[MAX_SEG];

i64 get_ans(i64 l, i64 r) {
    i64 a = l + r, b = r - l + 1;
    (~a & 1 ? a : b) >>= 1;
    return (a % P) * (b % P) % P;
}
void segment_query(int i, int l, int r, i64 in, i64 &out, i64 &ans) {
    if (l == r) {
        i64 val = node[i].sum;
        i64 end = min(vd[l] + in + val, vd[l + 1]);
        out = vd[l] + in + val - end;
        ans = get_ans(vd[l], end - 1);
        return;
    }
    i64 empty = vd[r + 1] - vd[l] + node[i].out - node[i].sum;
    if (in >= empty) {
        out = in - empty;
        ans = get_ans(vd[l], vd[r + 1] - 1);
        return;
    }
    int mid = l + r >> 1;
    i64 empty_ls = vd[mid + 1] - vd[l] + node[i << 1].out - node[i << 1].ans;
    if (in <= empty_ls) {
        if (in <= empty_ls) {
            segment_query(i << 1, l, mid, in, out, ans);
            out = node[i << 1 | 1].out;
            ans += node[i << 1 | 1].ans;
            node[i].ans -= node[i].ans >= P ? P : 0;
        } else {
            i64 in_rs = node[i << 1].out + (in - empty_ls);
            segment_query(i << 1 | 1, mid + 1, r, in_rs, out, ans);
            ans += node[i << 1].ans;
            node[i].ans -= node[i].ans >= P ? P : 0;
        }
    }
}
void segment_update(int i, int l, int r, i64 in) {
    if (l == r) {
        i64 val = node[i].sum;
        i64 end = min(vd[l] + in + val, vd[l + 1]);
        node[i].out = vd[l] + in + val - end;
        printf("update: [l=%d,r=%d] in=%lld, val=%lld,end=%lld,out=%lld\n", l, r, in, val, end, node[i].out);
        node[i].ans = get_ans(vd[l], end - 1);
    } else {
        int mid = l + r >> 1;
        i64 empty_ls = vd[mid + 1] - vd[l] + node[i << 1].out - node[i << 1].sum;
        printf("update: [l=%d,r=%d] empty_ls=%lld\n", l, r, empty_ls);
        if (in <= empty_ls) {
            segment_query(i << 1, l, mid, in, node[i].out, node[i].ans);
            node[i].out = node[i << 1 | 1].out;
            node[i].ans += node[i << 1 | 1].ans;
            node[i].ans -= node[i].ans >= P ? P : 0;
        } else {
            i64 in_rs = node[i << 1].out + (in - empty_ls);
            segment_query(i << 1 | 1, mid + 1, r, in_rs, node[i].out, node[i].ans);
            node[i].ans += node[i << 1].ans;
            node[i].ans -= node[i].ans >= P ? P : 0;
        }
    }
}
void segment_modify(int i, int l, int r, i64 pos, i64 val) {
    if (l == r) {
        node[i].sum = val;
        i64 in = i & 1 ? node[i - 1].out : 0;
        i64 end = min(vd[l] + in + val, vd[l + 1]);
        printf("modify: [l=%d,r=%d] in=%lld,end=%lld\n", l, r, in, end);
        node[i].out = vd[l] + in + val - end;
        node[i].ans = get_ans(vd[l], end - 1);
        return;
    }
    int mid = l + r >> 1;
    if (pos <= vd[mid]) {
        segment_modify(i << 1, l, mid, pos, val);
        segment_update(i << 1 | 1, mid + 1, r, node[i << 1].out);
    } else {
        segment_modify(i << 1 | 1, mid + 1, r, pos, val);
    }
    node[i].sum = node[i << 1].sum + node[i << 1 | 1].sum;
    segment_update(i, l, r, i & 1 ? node[i - 1].out : 0);
}

void segment_print(int i, int l, int r) {
    printf("[l=%d,r=%d] sum=%lld, out=%lld, ans=%lld\n", l, r, node[i].sum, node[i].out, node[i].ans);
    if (l == r) return;
    int mid = l + r >> 1;
    segment_print(i << 1, l, mid);
    segment_print(i << 1 | 1, mid + 1, r);
}

int main() {
    scanf("%d", &Q);
    for (int i = 1; i <= Q; i ++) {
        scanf("%d%d", &qd[i], &qb[i]);
        vd[i] = qd[i];
    }
    sort(vd + 1, vd + 1 + Q);
    N = unique(vd + 1, vd + 1 + Q) - vd - 1;
    vd[++ N] = 1e18;
    for (int i = 1; i <= Q; i ++) {
        segment_modify(1, 1, N, qd[i], qb[i]);
        segment_print(1, 1, N);
        printf("%lld\n", node[1].ans);
    }
    return 0;
}