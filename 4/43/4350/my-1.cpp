#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

int N;
int s[MAX_N], sa[MAX_N], rk[MAX_N], hei[MAX_N];
long long ans[MAX_N];

void calcul_sa() {
    static int wc[MAX_N], wp[MAX_N], rk_[MAX_N];
    int i, j, k, m, *rkn = rk_, *rko = rk;
    for (i = 1; i <= N; i ++) sa[i] = i;
    sort(sa + 1, sa + 1 + N, [&] (int i, int j) { return s[i] < s[j]; });
    for (i = 1, k = 0; i <= N; i ++) rk[sa[i]] = k += s[sa[i]] != s[sa[i - 1]];
    for (m = 1; m < N && k < N; m <<= 1) {
        for (j = 1; j <= m; j ++) wp[j] = N - m + j;
        for (i = 1; i <= N; i ++) if (sa[i] > m) wp[j ++] = sa[i] - m;
        for (i = 1; i <= N; i ++) wc[rko[i]] ++;
        for (i = 1; i <= k; i ++) wc[i] += wc[i - 1];
        for (i = N; i >= 1; i --) sa[wc[rko[wp[i]]] --] = wp[i];
        for (i = 0; i <= k; i ++) wc[i] = 0;
        for (i = 1, k = 0; i <= N; i ++) rkn[sa[i]] = k += rko[sa[i]] != rko[sa[i - 1]] || rko[sa[i] + m] != rko[sa[i - 1] + m];
        swap(rko, rkn);
    }
    if (rko != rk) for (i = 1; i <= N; i ++) rk[i] = rk_[i];
}
void calcul_hei() {
    for (int i = 1, k = 0; i <= N; i ++) {
        int j = sa[rk[i] - 1];
        for (k -= k > 0; s[i + k] == s[j + k]; k ++);
        hei[rk[i]] = k;
    }
}
void calcul_ans() {
    static int l[MAX_N], r[MAX_N], h[MAX_N];
    priority_queue<pair<int,int>> pq;
    for (int i = 1; i <= N; i ++) l[i] = i - 1, r[i] = i + 1, h[i] = hei[i];
    for (int i = 1; i <= N; i ++) {
        printf("push(%d,%d)\n", i + hei[rk[i]], rk[i]);
        pq.push(make_pair(i + hei[rk[i]], rk[i]));
    }
    for (int i = 1; i <= N; i ++) ans[N] += N - i + 1 - hei[rk[i]];
    for (int i = N, c = N; i > 1; i --) {
        printf("i=%d, c=%d\n", i, c);
        ans[i - 1] = ans[i] - c;
        for (; !pq.empty() && pq.top().first == i; pq.pop()) {
            int j = pq.top().second;
            if (pq.top().first == sa[j] + h[j]) {
                printf("    j=%d, \n", j, sa);
                c --, r[l[j]] = r[j], l[r[j]] = l[j];
                if (h[r[j]] > h[j]) {
                    h[r[j]] = h[j];
                    pq.push(make_pair(r[j] + h[r[j]], rk[r[j]]));
                }
            }
        }
    }
}

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) scanf("%d", &s[i]);
    calcul_sa();
    calcul_hei();
    
    printf("sa =");
    for (int i = 1; i <= N; i ++) printf("%d%c", sa[i], i < N ? ' ' : '\n');
    printf("rk =");
    for (int i = 1; i <= N; i ++) printf("%d%c", rk[i], i < N ? ' ' : '\n');
    printf("hei=");
    for (int i = 1; i <= N; i ++) printf("%d%c", hei[i], i < N ? ' ' : '\n');

    calcul_ans();
    for (int i = 1; i <= N; i ++) printf("%lld\n", ans[i]);
    return 0;
}