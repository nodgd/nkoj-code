#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
const int MAX_N = 200000 + 5;
const int Bs = 599;
const int INF32 = 1e9;

int N;
char s[MAX_N];
int sa[MAX_N], rk[MAX_N], hei[MAX_N];

void get_sa() {
    static int wp[MAX_N], cnt[MAX_N], rk_[MAX_N];
    int i, j, k = 26, *rko = rk, *rkn = rk_;
    for (i = 1; i <= N; i ++) cnt[s[i] - 'a'] ++;
    for (i = 1; i < k; i ++) cnt[i] += cnt[i - 1];
    for (i = N; i >= 1; i --) sa[cnt[s[i] - 'a'] --] = i;
    for (i = 0; i < k; i ++) cnt[i] = 0;
    for (i = 1, k = 0; i <= N; i ++) rk[sa[i]] = k += s[sa[i]] != s[sa[i - 1]];
    for (int m = 1; m < N && k < N; m <<= 1) {
        for (j = 1; j <= m; j ++) wp[j] = N - m + j;
        for (i = 1; i <= N; i ++) if (sa[i] > m) wp[j ++] = sa[i] - m;
        for (i = 1; i <= N; i ++) cnt[rko[i]] ++;
        for (i = 1; i <= k; i ++) cnt[i] += cnt[i - 1];
        for (i = N; i >= 1; i --) sa[cnt[rko[wp[i]]] --] = wp[i];
        for (i = 0; i <= k; i ++) cnt[i] = 0;
        for (i = 1, k = 0; i <= N; i ++) rkn[sa[i]] = k += rko[sa[i]] != rko[sa[i - 1]] || rko[sa[i] + m] != rko[sa[i - 1] + m];
        swap(rko, rkn);
    }
    if (rko != rk) for (i = 1; i <= N; i ++) rk[i] = rko[i];
}
void get_hei() {
    for (int i = 1, k = 0; i <= N; i ++) {
        int j = sa[rk[i] - 1];
        for (k -= k > 0; s[i + k] == s[j + k]; k ++);
        hei[rk[i]] = k;
    }
}

int Q;
struct Query {
    int l, r, id, bl;
} q[MAX_N];
i64 qans[MAX_N];
inline bool operator < (const Query &a, const Query &b) {
    if (a.bl != b.bl) return a.bl < b.bl;
    return a.r > b.r;
}

struct Block {
    int L, R, bn, back_L;
    i64 sum, back_sum;
    int pl[MAX_N], pr[MAX_N], hl[MAX_N];
    pair<int,int> back[MAX_N];

    void init(int L_) {
        L = L_, R = N, sum = 0;
        int la = 0, hla = INF32;
        for (int i = 1; i <= N; i ++) {
            pl[i] = 0, pr[i] = 0;
            hla = min(hla, hei[i]);
            if (sa[i] >= L) {
                pl[i] = la, hl[i] = hla;
                sum += hla;
                if (la) pr[la] = i;
                la = i, hla = INF32;
            }
        }
        if (la) pr[la] = 0;
        hl[0] = 0;
    }
    void real_move(int R_) {
        for (; R > R_; R --) {
            register int i = rk[R], il = pl[i], ir = pr[i];
            sum -= max(hl[i], hl[ir]);
            if (il) pr[il] = ir;
            if (ir) pl[ir] = il, hl[ir] = min(hl[ir], hl[i]);
        }
    }
    void fake_move(int L_) {
        bn = 0, back_sum = sum, back_L = L;
        for (; L < L_; L ++) {
            register int i = rk[L], il = pl[i], ir = pr[i];
            sum -= max(hl[i], hl[ir]);
            back[++ bn] = make_pair(i, hl[ir]);
            if (il) pr[il] = ir;
            if (ir) pl[ir] = il, hl[ir] = min(hl[ir], hl[i]);
        }
    }
    void backup() {
        for (int j = bn; j >= 1; j --) {
            register int i = back[j].first;
            if (pl[i]) pr[pl[i]] = i;
            if (pr[i]) pl[pr[i]] = i, hl[pr[i]] = back[j].second;
        }
        sum = back_sum, L = back_L, bn = 0;
    }
} b;

int main() {
    scanf("%s", s + 1);
    N = strlen(s + 1);
    get_sa();
    get_hei();
    scanf("%d", &Q);
    for (int i = 1; i <= Q; i ++) {
        int l, r;
        scanf("%d%d", &l, &r);
        q[i] = (Query) {l, r, i, (l - 1) / Bs};
        qans[i] = (N - l + 1 + N - r + 1) * (r - l + 1ll) >> 1;
    }
    sort(q + 1, q + 1 + Q);
    for (int i = 1, bl = 0; bl * Bs + 1 <= N; bl ++) {
        int l = bl * Bs + 1, r = min(N, (bl + 1) * Bs);
        b.init(l);
        for (; i <= Q && q[i].bl == bl; i ++) {
            // printf("main: l=%d,r=%d\n", q[i].l, q[i].r);
            b.real_move(q[i].r);
            b.fake_move(q[i].l);
            qans[q[i].id] -= b.sum;
            // printf("    ans=%d\n", qans[q[i].id]);
            b.backup();
        }
    }
    for (int i = 1; i <= Q; i ++) {
        printf("%lld\n", qans[i]);
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}