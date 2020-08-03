#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int MAX_N = 200000 + 5;

int N, M;
i64 K;
char s[MAX_N];
int sa[MAX_N], rk[MAX_N], hei[MAX_N];
int hl[MAX_N], hr[MAX_N];

void calcul_sa() {
    static int cnt[MAX_N], sb[MAX_N], rk_[MAX_N];
    int i, j, k = 26, m, *rko = rk, *rkn = rk_;
    for (i = 1; i <= N; i ++) cnt[s[i] - 'A' + 1] ++;
    for (i = 1; i <= k; i ++) cnt[i] += cnt[i - 1];
    for (i = N; i >= 1; i --) sa[cnt[s[i] - 'A' + 1] --] = i;
    for (i = 1; i <= k; i ++) cnt[i] = 0;
    for (i = 1, k = 0; i <= N; i ++) rk[sa[i]] = k += s[sa[i]] != s[sa[i - 1]];
    for (m = 1; m < N && k < N; m <<= 1) {
        for (j = 1; j <= m; j ++) sb[j] = N - m + j;
        for (i = 1; i <= N; i ++) if (sa[i] > m) sb[j ++] = sa[i] - m;
        for (i = 1; i <= N; i ++) cnt[rko[i]] ++;
        for (i = 1; i <= k; i ++) cnt[i] += cnt[i - 1];
        for (i = N; i >= 1; i --) sa[cnt[rko[sb[i]]] --] = sb[i];
        for (i = 1; i <= k; i ++) cnt[i] = 0;
        for (i = 1, k = 0; i <= N; i ++) rkn[sa[i]] = k +=
            rko[sa[i]] != rko[sa[i - 1]] || rko[sa[i] + m] != rko[sa[i - 1] + m];
        swap(rko, rkn);
    }
    if (rko != rk) for (i = 1; i <= N; i ++) rk[i] = rko[i];
}
void calcul_hei() {
    for (int i = 1, k = 0; i <= N; i ++) {
        int j = sa[rk[i] - 1];
        for (k -= k > 0; s[i + k] == s[j + k]; k ++);
        hei[rk[i]] = k;
    }
    stack<int> st;
    for (int i = 1; i <= N; i ++) {
        for (; st.size() && hei[st.top()] > hei[i]; st.pop()) {
            hr[st.top()] = i;
        }
        hl[i] = st.size() ? st.top() : 0;
        st.push(i);
    }
    for (; st.size(); st.pop()) {
        hr[st.top()] = N + 1;
    }
    // printf("sa = ");
    // for (int i = 1; i <= N; i ++) printf("%d%c", sa[i], i < N ? ' ' : '\n');
    // printf("hei= ");
    // for (int i = 1; i <= N; i ++) printf("%d%c", hei[i], i < N ? ' ' : '\n');
    // printf("hl = ");
    // for (int i = 1; i <= N; i ++) printf("%d%c", hl[i], i < N ? ' ' : '\n');
    // printf("hr = ");
    // for (int i = 1; i <= N; i ++) printf("%d%c", hr[i], i < N ? ' ' : '\n');
    // printf("\n\n");
    // for (int i = 1; i <= N; i ++) {
    //     printf("sa=%2d  hei=%2d  %s\n", sa[i], hei[i], s + sa[i]);
    // }
    // printf("\n\n");
}

struct HeapNode {
    int len, min_len, cnt;
    bool operator < (const HeapNode &p) const {
        return 1ll * len * cnt < 1ll * p.len * p.cnt;
    }
};
void task_1() {
    priority_queue<HeapNode> pq;
    for (int i = 1; i <= N; i ++) {
        int min_hei = max(hei[i], hei[i + 1]) + 1;
        if (N - sa[i] + 1 >= min_hei) {
            pq.push((HeapNode) {N - sa[i] + 1, min_hei, 1});
        }
        min_hei = max(hei[hl[i]], hei[hr[i]]) + 1;
        if (hei[i] >= min_hei) {
            pq.push((HeapNode) {hei[i], min_hei, hr[i] - hl[i]});
        }
    }
    while (M --) {
        HeapNode t = pq.top();
        pq.pop();
        printf("%lld%c", 1ll * t.len * t.cnt, M ? ' ' : '\n');
        if (-- t.len >= t.min_len) {
            pq.push(t);
        }
    }
}

int counting_substring(i64 val, int max_len, int min_len, int cnt) {
    if (cnt == 0) {
        return 0;
    }
    max_len = min(val / cnt, (i64) max_len);
    // printf(":::: min_len=%d, max_len=%d cnt=%d\n", min_len, max_len, cnt);
    return max_len >= min_len ? max_len - min_len + 1 : 0;
}
i64 counting_substring(i64 val) {
    i64 res = 0;
    for (int i = 1; i <= N; i ++) {
        res += counting_substring(val, N - sa[i] + 1, max(hei[i], hei[i + 1]) + 1, 1);
        // printf("val=%lld i=%d,sa=%d res=%lld\n", val, i, sa[i], res);
        res += counting_substring(val, hei[i], max(hei[hl[i]], hei[hr[i]]) + 1, hr[i] - hl[i]);
        // printf("                                val=%lld i=%d, res=%lld\n", val, i, res);
    }
    return res;
}
void task_2() {
    i64 l = 1, r = 1ll * N * N;
    while (l < r) {
        i64 mid = l + r >> 1;
        i64 cnt = counting_substring(mid);
        // printf("mid=%lld, cnt=%lld\n\n\n", mid, cnt);
        if (cnt < K) {
            l = mid + 1;
        } else {
            r = mid;
        }
    }
    // printf("l=%lld\n", l);
    K -= counting_substring(l - 1);
    // printf("K=%lld\n", K);
    static pair<int,int> res[MAX_N << 1];
    int n = 0;
    for (int i = 1; i <= N; i ++) {
        int min_len = max(hei[i], hei[i + 1]) + 1, max_len = N - sa[i] + 1, cnt = 1;
        if (min_len <= l && l <= max_len) {
            res[++ n] = make_pair(i, (int)l);
        }
        max_len = hei[i], min_len = max(hei[hl[i]], hei[hr[i]]) + 1, cnt = hr[i] - hl[i];
        if (l % cnt == 0 && min_len <= l / cnt && l / cnt <= max_len) {
            res[++ n] = make_pair(hl[i] + 1, (int) (l / cnt));
        }
    }
    sort(res + 1, res + 1 + n);
    int i = sa[res[K].first];
    int len = res[K].second;
    s[i + len] = 0;
    printf("%lld %s\n", l, s + i);
}

int main() {
    scanf("%s%d%lld", s + 1, &M, &K);
    N = strlen(s + 1);
    calcul_sa();
    calcul_hei();
    task_1();
    task_2();
    return 0;
}