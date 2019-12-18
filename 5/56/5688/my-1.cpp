#include <stdio.h>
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

const int MAX_N = 300000 + 5;


int main() {
    int T, n = 300000, ans;
    static vector<int> divisor[MAX_N];
    for (int i = n; i >= 1; i --) {
        for (int j = i; j <= n; j += i) {
            divisor[j].push_back(i);
        }
    }
    scanf("%d", &T);
    while (T --) {
        scanf("%d", &n);
        ans = 0;
        static int vis[MAX_N];
        for (int i = 1; i <= n; i ++) {
            vis[i] = 0;
        }
        for (int a = 1; a <= n; a ++) {
            for (int ax = a; ax <= n; ax += a) {
                int by = n - ax;
                vector<int> &d = divisor[by];
                for (int i = 0, sz = d.size(); i < sz; i ++) {
                    if (d[i] > a) {
                        ans += vis[d[i]] != a;
                        vis[d[i]] = a;
                    } else {
                        break;
                    }
                }
            }
        }
        printf("%d\n", ans);
    }
    return 0;
}