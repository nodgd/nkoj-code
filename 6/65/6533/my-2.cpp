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

const int MAX_N = 100000 + 5;
const int Bs = 107;
const int MAX_Bn = MAX_N / Bs + 5;
const int INF32 = 999999999;

int N, M, A, Bn, Ty, lastans;
int a[MAX_N], al[MAX_N], ar[MAX_N];
int vp[MAX_N], vl[MAX_N], vr[MAX_N];
int ans_d[MAX_Bn][MAX_Bn][2], p[MAX_N][2];

bool cmp_by_a(int i, int j) {
    return a[i] < a[j] || (a[i] == a[j] && i < j);
}

inline int binary_search_left(int val, int pos) {
    int l = vl[val], r = vr[val];
    while (l < r) {
        int mid = l + r + 1 >> 1;
        if (vp[mid] <= pos) {
            l = mid;
        } else {
            r = mid - 1;
        }
    }
    return vp[l] <= pos ? vp[l] : 0;
}

inline int binary_search_right(int val, int pos) {
    int l = vl[val], r = vr[val];
    while (l < r) {
        int mid = l + r >> 1;
        if (vp[mid] >= pos) {
            r = mid;
        } else {
            l = mid + 1;
        }
    }
    return vp[l] >= pos ? vp[l] : 0;
}

int main() {
    N = read_int();
    M = read_int();
    Ty = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
        ar[i] = a[i];
    }
    sort(ar + 1, ar + 1 + N);
    A = unique(ar + 1, ar + 1 + N) - ar - 1;
    for (int i = 1; i <= N; i ++) {
        a[i] = lower_bound(ar + 1, ar + 1 + A, a[i]) - ar;
    }
    for (int i = 1; i <= N; i ++) {
        al[i] = vl[a[i]] ? vl[a[i]] : -INF32;
        vl[a[i]] = i;
    }
    for (int i = N; i >= 1; i --) {
        ar[i] = vr[a[i]] ? vr[a[i]] : INF32;
        vr[a[i]] = i;
    }
    for (int i = 1; i <= N; i ++) {
        vp[i] = i;
    }
    sort(vp + 1, vp + 1 + N, cmp_by_a);
    for (int i = 1; i <= N; i ++) {
        if (a[vp[i]] != a[vp[i - 1]]) {
            vl[a[vp[i]]] = i;
        }
        if (a[vp[i]] != a[vp[i + 1]]) {
            vr[a[vp[i]]] = i;
        }
    }
    Bn = (N - 1) / Bs + 1;
    for (int bl = 0; bl < Bn; bl ++) {
        int d[2] = {0, INF32};
        for (int br = bl; br < Bn; br ++) {
            int l = br * Bs + 1;
            int r = min((br + 1) * Bs, N);
            for (int i = l; i <= r; i ++) {
                int x = a[i];
                if (p[x][0]) {
                    d[0] = d[0] < i - p[x][0] ? i - p[x][0] : d[0];
                    d[1] = d[1] > i - p[x][1] ? i - p[x][1] : d[1];
                } else {
                    p[x][0] = i;
                }
                p[x][1] = i;
            }
            ans_d[bl][br][0] = d[0];
            ans_d[bl][br][1] = d[1];
        }
        for (int x = 1; x <= A; x ++) {
            p[x][0] = 0;
            p[x][1] = 0;
        }
    }
    for (int i = 1; i <= M; i ++) {
        int l = read_int();
        int r = read_int();
        if (Ty) {
            l = (l + lastans) % N + 1;
            r = (r + lastans) % N + 1;
        }
        int bl = (l - 2 + Bs) / Bs;
        int br = r / Bs - 1;
        int L = bl * Bs + 1;
        int R = (br + 1) * Bs;
        if (bl > br) {
            int d[2] = {0, INF32};
            for (int i = l; i <= r; i ++) {
                int x = a[i];
                if (p[x][0]) {
                    d[0] = d[0] < i - p[x][0] ? i - p[x][0] : d[0];
                    d[1] = d[1] > i - p[x][1] ? i - p[x][1] : d[1];
                } else {
                    p[x][0] = i;
                }
                p[x][1] = i;
            }
            d[1] = d[1] > N ? 0 : d[1];
            printf("%d %d\n", d[0], d[1]);
            lastans = d[0];
            for (int i = l; i <= r; i ++) {
                int x = a[i];
                p[x][0] = 0;
                p[x][1] = 0;
            }
        } else {
            int d[2] = {ans_d[bl][br][0], ans_d[bl][br][1]};
            for (int i = L - 1; i >= l; i --) {
                int x = a[i];
                if (p[x][1]) {
                    d[0] = d[0] < p[x][1] - i ? p[x][1] - i : d[0];
                    d[1] = d[1] > p[x][0] - i ? p[x][0] - i : d[1];
                } else {
                    p[x][1] = i;
                }
                p[x][0] = i;
                d[1] = ar[i] <= r && d[1] > ar[i] - i ? ar[i] - i : d[1];
                int p = binary_search_left(x, r);
                d[0] = p && d[0] < p - i ? p - i : d[0];
            }
            for (int i = R + 1; i <= r; i ++) {
                int x = a[i];
                if (p[x][0]) {
                    d[0] = d[0] < i - p[x][0] ? i - p[x][0] : d[0];
                    d[1] = d[1] > i - p[x][1] ? i - p[x][1] : d[1];
                } else {
                    p[x][0] = i;
                }
                p[x][1] = i;
                d[1] = al[i] >= l && d[1] > i - al[i] ? i - al[i] : d[1];
                int p = binary_search_right(x, l);
                d[0] = p && d[0] < i - p ? i - p : d[0];
            }
            d[1] = d[1] > N ? 0 : d[1];
            printf("%d %d\n", d[0], d[1]);
            lastans = d[0];
            for (int i = l; i < L; i ++) {
                int x = a[i];
                p[x][0] = 0;
                p[x][1] = 0;
            }
            for (int i = r; i > R; i --) {
                int x = a[i];
                p[x][0] = 0;
                p[x][1] = 0;
            }
        }
    }
    return 0;
}