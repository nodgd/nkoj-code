#include <bits/stdc++.h>

using namespace std;

const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, stdin), rp = rb, *rp ++) : *rp ++;
}
inline int read_int() {
    int x = 0;
    char ch = read_char(), flag = 0;
    while (ch != '-' && (ch < '0' || ch > '9')) {
        ch = read_char();
    }
    if (ch == '-') {
        flag = 1;
        ch = read_char();
    }
    for (x = 0; ch >= '0' && ch <= '9'; ch = read_char()) {
        x = x * 10 + (ch - '0');
    }
    return flag ? -x : x;
}

typedef long long i64;

const int MAX_N = 250000 + 5;

int N, K, ans;
int s[MAX_N], sa[MAX_N], rk[MAX_N], hei[MAX_N];

void calcul_sa() {
    static int cnt[MAX_N], sb[MAX_N], rk_[MAX_N];
    int i, j, k, m, *rko = rk, *rkn = rk_;
    for (i = 1; i <= N; i ++) sa[i] = i;
    sort(sa + 1, sa + 1 + N, [&] (int i, int j) { return s[i] < s[j]; });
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
}

int main() {
    scanf("%d%d", &N, &K);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &s[i]);
    }
    calcul_sa();
    calcul_hei();
    deque<int> q;
    for (int i = 1; i <= N; i ++) {
        // printf("hei[%d]=%d\n", i, hei[i]);
        for (; q.size() && hei[q.back()] >= hei[i]; q.pop_back());
        q.push_back(i);
        if (q.front() <= i - K + 1) {
            q.pop_front();
        }
        if (i >= K) {
            ans = max(ans, hei[q.front()]);
        }
    }
    printf("%d\n", ans);
    return 0;
}