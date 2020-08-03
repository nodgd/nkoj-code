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

const int MAX_N = 50000 + 5;

int N, M, sco[MAX_N << 1];
priority_queue<pair<int,int>> pq;

int main() {
    N = read_int();
    M = read_int();
    for (int i = 1; i <= N; i ++) {
        int x = read_int();
        sco[i] = x;
        pq.push(make_pair(x, i));
    }
    for (int j = 1; j <= M; j ++) {
        if (j > 1) {
            int n = read_int() + read_int();
            while (n --) {
                int i = read_int();
                int x = read_int();
                if (sco[i] != -1) {
                    sco[i] = x;
                    pq.push(make_pair(x, i));
                }
            }
        }

        while (pq.size() && pq.top().first != sco[pq.top().second]) {
            pq.pop();
        }
        int x = pq.empty() ? -1 : pq.top().first;
        int cnt = 0;
        while (pq.size() && pq.top().first == x) {
            int i = pq.top().second;
            if (pq.top().first == sco[i]) {
                cnt ++;
                sco[i] = -1;
            }
            pq.pop();
        }
        printf("%d\n", cnt);
    }
    return 0;
}