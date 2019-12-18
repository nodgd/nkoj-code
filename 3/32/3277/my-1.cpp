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
const int Bs = 3000;
const int MAX_BLOCK = 35 * 18 + 1;
const int MAX_Bn = MAX_N / Bs + 5;

int N, M, A, Bn;
int a[MAX_N], ar[MAX_N];

struct Block {
    int dmax, dmin;
    int p[MAX_N][2];

    void init(int L, int R) {
        dmax = 0;
        dmin = N + 1;
        for (int i = L; i <= R; i ++) {
            int x = a[i];
            if (p[x][0] == 0) {
                p[x][0] = i;
            } else {
                dmin = dmin > i - p[x][1] ? i - p[x][1] : dmin;
                dmax = dmax < i - p[x][0] ? i - p[x][0] : dmax;
            }
            p[x][1] = i;
        }
    }
};

Block b[MAX_BLOCK];
int bid[MAX_Bn][MAX_Bn], total_block;

int main() {
    N = read_int();
    M = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
        ar[i] = a[i];
    }
    sort(ar + 1, ar + 1 + N);
    A = unique(ar + 1, ar + 1 + N) - ar - 1;
    for (int i = 1; i <= N; i ++) {
        a[i] = lower_bound(ar + 1, ar + 1 + A, a[i]) - ar;
    }
    Bn = (N - 1) / Bs + 1;
    for (int bl = 0; bl < Bn; bl ++) {
        for (int br = bl; br < Bn; br ++) {
            b[total_block].init(bl * Bs + 1, min((br + 1) * Bs, N));
            bid[bl][br] = total_block ++;
        }
    }
    for (int i = 1; i <= M; i ++) {
        int l = read_int();
        int r = read_int();
        int bl = (l - 2 + Bs) / Bs;
        int br = r / Bs - 1;
        int L = bl * Bs + 1;
        int R = (br + 1) * Bs;
        if (bl > br) {
            int dmax = 0, dmin = N + 1;
            Block &t = b[total_block];
            for (int i = l; i <= r; i ++) {
                int x = a[i];
                if (t.p[x][0] == 0) {
                    t.p[x][0] = i;
                } else {
                    dmin = dmin > i - t.p[x][1] ? i - t.p[x][1] : dmin;
                    dmax = dmax < i - t.p[x][0] ? i - t.p[x][0] : dmax;
                }
                t.p[x][1] = i;
            }
            dmin = dmin > N ? 0 : dmin;
            printf("%d %d\n", dmax, dmin);
            for (int i = l; i <= r; i ++) {
                int x = a[i];
                t.p[x][0] = 0;
                t.p[x][1] = 0;
            }
        } else {
            const Block &s = b[bid[bl][br]];
            Block &t = b[total_block];
            int dmax = s.dmax, dmin = s.dmin;
            for (int i = L - 1; i >= l; i --) {
                int x = a[i];
                if (t.p[x][1] == 0) {
                    t.p[x][1] = i;
                    if (s.p[x][0]) {
                        dmin = dmin > s.p[x][0] - i ? s.p[x][0] - i : dmin;
                        dmax = dmax < s.p[x][1] - i ? s.p[x][1] - i : dmax;
                    }
                } else {
                    dmin = dmin > t.p[x][0] - i ? t.p[x][0] - i : dmin;
                    int p = max(t.p[x][1], s.p[x][1]);
                    dmax = dmax < p - i ? p - i : dmax;
                }
                t.p[x][0] = i;
            }
            for (int i = R + 1; i <= r; i ++) {
                int x = a[i];
                if (t.p[x][0] == 0) {
                    t.p[x][0] = i;
                    if (s.p[x][0]) {
                        dmin = dmin > i - s.p[x][1] ? i - s.p[x][1] : dmin;
                        dmax = dmax < i - s.p[x][0] ? i - s.p[x][0] : dmax;
                    }
                } else {
                    if (s.p[x][0]) {
                        int p = max(t.p[x][1], s.p[x][1]);
                        dmin = dmin > i - p ? i - p : dmin;
                        p = min(t.p[x][0], s.p[x][0]);
                        dmax = dmax < i - p ? i - p : dmax;
                    } else {
                        dmin = dmin > i - t.p[x][1] ? i - t.p[x][1] : dmin;
                        dmax = dmax < i - t.p[x][0] ? i - t.p[x][0] : dmax;
                    }
                }
                t.p[x][1] = i;
            }
            dmin = dmin > N ? 0 : dmin;
            printf("%d %d\n", dmax, dmin);
            for (int i = l; i < L; i ++) {
                int x = a[i];
                t.p[x][0] = 0;
                t.p[x][1] = 0;
            }
            for (int i = r; i > R; i --) {
                int x = a[i];
                t.p[x][0] = 0;
                t.p[x][1] = 0;
            }
        }
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}