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
const i64 INF64 = 1e18;

int N, L;
i64 ah[MAX_N], aw[MAX_N], sw[MAX_N], f[MAX_N], fv[MAX_N];
deque<int> q;
multiset<i64> s;

int main() {
    N = read_int();
    L = read_int();
    for (int i = 1; i <= N; i ++) {
        ah[i] = read_int();
        aw[i] = read_int();
        sw[i] = sw[i - 1] + aw[i];
    }
    ah[0] = INT_MAX;
    for (int i = 1, k = 0; i <= N; i ++) {
        for (; !q.empty() && ah[q.back()] < ah[i];) {
            q.pop_back();
            if (!q.empty()) {
                s.erase(s.find(fv[q.back()]));
            }
        }
        if (!q.empty()) {
            s.insert(fv[q.back()] = f[q.back()] + ah[i]);
        }
        q.push_back(i);
        for (; sw[i] - sw[q.front()] > L;) {
            if (q.size() >= 2) {
                s.erase(s.find(fv[q.front()]));
            }
            q.pop_front();
        }
        for (; k < i && sw[i] - sw[k] > L; k ++);
        i64 f1 = s.empty() ? INF64 : *s.begin();
        i64 f2 = k < q.front() ? f[k] + ah[q.front()] : INF64;
        f[i] = f1 < f2 ? f1 : f2;
    }
    printf("%lld\n", f[N]);
    return 0;
}