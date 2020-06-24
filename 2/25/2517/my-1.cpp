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

const int MAX_N = 400000 + 5;

int N, a[MAX_N], ar[MAX_N];

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i << 1] = read_int();
    }
    a[0] = -1;
    a[N + 1 << 1] = -2;
    int anso = 1;
    for (int i = 2, o = 2; i <= N << 1; i ++) {
        int r = max(0, min(ar[o + o - i], o + ar[o] - i));
        for (; a[i + r] == a[i - r]; r ++);
        ar[i] = r - 1;
        o = o + ar[o] < i + ar[i] ? i : o;
        anso = ar[anso] < ar[i] ? i : anso;
    }
    printf("%d\n", ar[anso]);
    for (int i = anso - ar[anso] + 1; i <= anso + ar[anso] - 1; i += 2) {
        printf("%d\n", a[i]);
    }
    return 0;
}