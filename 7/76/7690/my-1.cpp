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

const int MAX_N = 100000 + 5;

int N, M;
vector<int> a[MAX_N];
int A, ar[MAX_N];
int c[MAX_N];
i64 s[MAX_N], ans;

int main() {
    N = read_int();
    M = read_int();
    for (int i = 1; i <= M; i ++) {
        ar[i] = read_int();
        int k = read_int();
        a[k].push_back(ar[i]);
    }
    sort(ar + 1, ar + 1 + M);
    A = unique(ar + 1, ar + 1 + M) - ar;
    priority_queue<pair<int,int>> pq;
    for (int i = 1; i <= N; i ++) {
        sort(a[i].begin(), a[i].end(), greater<int>());
        for (int &w: a[i]) {
            w = lower_bound(ar + 1, ar + 1 + A, w) - ar;
            for (int j = w; j <= A; j += j & -j) {
                c[j] ++, s[j] += ar[w];
            }
        }
        pq.push(make_pair((int)a[i].size(), i));
    }
    long long now_c = 0, now_s = 0;
    ans = 1e18;
    while (pq.size() && pq.top().first) {
        int k = pq.top().second;
        pq.pop();
        if (1) {
            long long ne = max(0ll, (i64)a[k].size() + 1 - now_c);
            long long ns = 0;
            int i = 0;
            for (int j = 1 << 16; j; j >>= 1) {
                if (i + j <= A && c[i + j] < ne) {
                    i += j, ne -= c[i], ns += s[i];
                }
            }
            ns += 1ll * ne * ar[i + 1];
            ans = min(ans, now_s + ns);
        }
        if (1) {
            int w = a[k].back();
            a[k].pop_back();
            now_c += 1;
            now_s += ar[w];
            for (int j = w; j <= A; j += j & -j) {
                c[j] --, s[j] -= ar[w];
            }
            if (a[k].size()) {
                pq.push(make_pair(a[k].size(), k));
            }
        }
    }
    printf("%lld\n", ans);
    return 0;
}