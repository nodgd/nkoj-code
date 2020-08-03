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

const int MAX_N = 250000 + 5;

int N;
char s[MAX_N];
int sa[MAX_N], rk[MAX_N], hei[MAX_N];
int hl[MAX_N], hr[MAX_N], f[MAX_N];

void calcul_sa() {
    static int cnt[MAX_N], sb[MAX_N], rk_[MAX_N];
    int i, j, k = 26, m, *rko = rk, *rkn = rk_;
    for (i = 1; i <= N; i ++) cnt[s[i] - 'a' + 1] ++;
    for (i = 1; i <= k; i ++) cnt[i] += cnt[i - 1];
    for (i = N; i >= 1; i --) sa[cnt[s[i] - 'a' + 1] --] = i;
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
}

int main() {
    scanf("%s", s + 1);
    N = strlen(s + 1);
    calcul_sa();
    calcul_hei();
    stack<int> st;
    for (int i = 2; i <= N; i ++) {
        for (; st.size() && hei[st.top()] >= hei[i]; st.pop());
        hl[i] = st.size() ? st.top() : 1;
        st.push(i);
    }
    for (; st.size(); st.pop());
    for (int i = N; i >= 2; i --) {
        for (; st.size() && hei[st.top()] >= hei[i]; st.pop());
        hr[i] = st.size() ? st.top() : N + 1;
        st.push(i);
    }
    for (int i = 2; i <= N; i ++) {
        int k = hr[i] - hl[i];
        f[hei[i]] = max(f[hei[i]], k);
    }
    f[N] = max(f[N], 1);
    for (int i = N - 1; i >= 1; i --) {
        f[i] = max(f[i], f[i + 1]);
    }
    for (int i = 1; i <= N; i ++) {
        printf("%d\n", f[i]);
    }
    return 0;
}