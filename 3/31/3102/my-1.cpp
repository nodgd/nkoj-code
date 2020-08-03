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

const int MAX_N = 200000 + 5;

int N, M, ans;
int a[MAX_N], al[MAX_N], ar[MAX_N];
priority_queue<pair<int,int>> pq;

int main() {
    N = read_int();
    M = read_int();
    if (M > N >> 1) {
        printf("Error!\n");
        return 0;
    }
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
        al[i] = i > 1 ? i - 1 : N;
        ar[i] = i < N ? i + 1 : 1;
        pq.push(make_pair(a[i], i));
    }
    while (M --) {
        while (pq.size() && pq.top().first != a[pq.top().second]) {
            pq.pop();
        }
        int i = pq.top().second;
        pq.pop();
        ans += a[i];
        a[i] = a[al[i]] + a[ar[i]] - a[i];
        a[al[i]] = a[ar[i]] = -2e9;
        pq.push(make_pair(a[i], i));
        ar[al[i] = al[al[i]]] = i;
        al[ar[i] = ar[ar[i]]] = i;
    }
    printf("%d\n", ans);
    return 0;
}