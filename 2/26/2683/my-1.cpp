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

const int MAX_N = 100000 + 5;

int N, K, A, ans;
int a[MAX_N], ar[MAX_N], c[MAX_N];
priority_queue<int> pqa, pqd;

int main() {
    N = read_int();
    K = read_int();
    for (int i = 1; i <= N; i ++) {
        ar[i] = a[i] = read_int();
    }
    sort(ar + 1, ar + 1 + N);
    A = unique(ar + 1, ar + 1 + N) - ar - 1;
    for (int i = 1; i <= N; i ++) {
        a[i] = lower_bound(ar + 1, ar + 1 + A, a[i]) - ar;
    }
    for (int r = 1, l = 1, k = 0; r <= N; r ++) {
        k += !c[a[r]];
        pqd.push(c[a[r]]);
        pqa.push(++ c[a[r]]);
        for (; k > K + 1; l ++) {
            pqd.push(c[a[l]]);
            pqa.push(-- c[a[l]]);
            k -= !c[a[l]];
        }
        for (; pqa.size() && pqd.size() && pqa.top() == pqd.top(); pqa.pop(), pqd.pop());
        if (pqa.size() && ans < pqa.top()) {
            ans = pqa.top();
        }
    }
    printf("%d\n", ans);
    return 0;
}