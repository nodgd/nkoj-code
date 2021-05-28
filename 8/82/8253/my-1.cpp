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
const int MAX_M = 200000 + 5;

int T, N, M;
int fath[MAX_N];
struct Edge {
    int x, y, z;
} e[MAX_M];

int get_fath(int i) {
    return i == fath[i] ? i : fath[i] = get_fath(fath[i]);
}
int main() {
    T = read_int();
    for (; T --; ) {
        N = read_int(), M = read_int();
        for (int i = 1; i <= M; i ++) {
            e[i].x = read_int();
            e[i].y = read_int();
            e[i].z = read_int();
        }
        sort(e + 1, e + 1 + M, [] (const Edge &a, const Edge &b) {
            return a.z < b.z;
        });
        for (int i = 1; i <= N; i ++) fath[i] = i;
        int m = 0, ans = 0;
        for (int i = 1; i <= M; i ++) {
            int x = get_fath(e[i].x), y = get_fath(e[i].y);
            if (x != y) {
                fath[x] = y, m ++, ans += e[i].z;
            }
        }
        printf("%d\n", m == N - 1 ? ans : -1);
    }
    return 0;
}