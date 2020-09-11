#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, stdin), rp = rb, *rp ++) : *rp ++;
}
inline i64 read_i64() {
    i64 x = 0;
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

const int MAX_N = 300000 + 5;

int N, D, ans;
i64 P, s[MAX_N];
deque<int> q;

int main() {
    N = read_i64();
    P = read_i64();
    D = read_i64();
    for (int i = 1; i <= N; i ++) {
        s[i] = s[i - 1] + read_i64();
    }
    for (int l = 0, r = D; r <= N; r ++) {
        for (; q.size() && s[q.back()] - s[q.back() - D] < s[r] - s[r - D]; q.pop_back());
        q.push_back(r);
        for (; l + D < r && s[r] - s[l] - s[q.front()] + s[q.front() - D] > P; l ++) {
            if (q.front() == l + D) {
                q.pop_front();
            }
        }
        ans = max(ans, r - l);
    }
    printf("%d\n", ans);
    return 0;
}