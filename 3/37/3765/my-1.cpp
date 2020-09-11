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

const int MAX_K = 500 + 5;

int K, a[MAX_K], b[MAX_K], c[MAX_K];

auto cmp = [&] (int I, int J) {
    return a[I >> 10] + b[I & 1023] > a[J >> 10] + b[J & 1023];
};

int main() {
    K = read_int();
    for (int i = 1; i <= K; i ++) {
        a[i] = read_int();
    }
    sort(a + 1, a + 1 + K);
    for (int k = 2; k <= K; k ++) {
        for (int i = 1; i <= K; i ++) {
            b[i] = read_int();
        }
        sort(b + 1, b + 1 + K);
        priority_queue<int, vector<int>, decltype(cmp)> pq(cmp);
        pq.push(1 << 10 | 1);
        for (int i = 1; i <= K; i ++) {
            int I = pq.top();
            pq.pop();
            c[i] = a[I >> 10] + b[I & 1023];
            if ((I >> 10) == 1) {
                pq.push(I + 1);
            }
            if ((I >> 10) < K) {
                pq.push(I + 1024);
            }
        }
        for (int i = 1; i <= K; i ++) {
            a[i] = c[i];
        }
    }
    for (int i = 1; i <= K; i ++) {
        printf("%d%c", a[i], i < K ? ' ' : '\n');
    }
    return 0;
}