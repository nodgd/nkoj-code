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

int N, a[MAX_N], al[MAX_N], L, g[MAX_N], fk[MAX_N], gk[MAX_N];
deque<int> gi[MAX_N];

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
    }
    for (int i = 1; i <= N; i ++) {
        int j = upper_bound(g, g + L + 1, a[i]) - g;
        if (j == 1) {
            g[j] = a[i];
            gi[1].push_back(i);
        } else {
            if ()
            deque<int> &q0 = gi[j - 1], &q1 = gi[j];
            for (; q0.size() && a[q0.front()] >= a[i]; q0.pop_front());
            al[i] = q0.front();
            fk[i] = fk[al[i]];
            q0.pop_front();
            if (q1.size() && fk[q1.back()] == fk[i]) q1.pop_back();
            gi[j].push(i)
        }
        gi[j].push(i);
        g[j] = a[i], gi[j].push_back(i), L = max(L, j);
    }
    for (int k = 2; k <= L; k ++) {
        vector<int> &g0 = gi[k - 1], &g1 = gi[k], g2;
        for (int i = 0, j = 0; i < (int)g1.size(); i ++) {
            for (; j < (int)g0.size() && g0[j] >; j ++)
        }
    }
    printf("%d %d\n", gi[L].size(), L);
    for (int i = 0; i < (int)gi[L].size(); i ++) {

    }
    return 0;
}