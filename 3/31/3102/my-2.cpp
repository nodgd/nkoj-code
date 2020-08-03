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
struct Heap {
    int h[MAX_N], pos[MAX_N], n;
    void shift_up(int i) {
        int t = h[i], j = i >> 1;
        while (j >= 1) {
            if (a[t] > a[h[j]]) {
                pos[h[i] = h[j]] = i;
                i = j, j = i >> 1;
            } else {
                break;
            }
        }
        pos[h[i] = t] = i;
    }
    void shift_down(int i) {
        int t = h[i], j = i << 1;
        while (j <= n) {
            if (j < n && a[h[j]] < a[h[j + 1]]) {
                j ++;
            }
            if (a[t] < a[h[j]]) {
                pos[h[i] = h[j]] = i;
                i = j, j = i << 1;
            } else {
                break;
            }
        }
        pos[h[i] = t] = i;
    }
    void init() {
        n = N;
        for (int i = 1; i <= N; i ++) {
            pos[i] = h[i] = i;
        }
        for (int i = N >> 1; i >= 1; i --) {
            shift_down(i);
        }
    }
    void erase(int t) {
        int i = pos[t];
        h[i] = h[n --];
        if (i <= n) {
            shift_up(i);
            shift_down(i);
        }
    }
} pq;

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
    }
    pq.init();
    while (M --) {
        int i = pq.h[1];
        ans += a[i];
        a[i] = a[al[i]] + a[ar[i]] - a[i];
        pq.shift_down(1);
        pq.erase(al[i]);
        pq.erase(ar[i]);
        ar[al[i] = al[al[i]]] = i;
        al[ar[i] = ar[ar[i]]] = i;
    }
    printf("%d\n", ans);
    return 0;
}