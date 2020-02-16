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

const int MAX_N = 5000 + 5;

int A, B, C;
char s0[MAX_N];
int s[MAX_N], S;
int lin[MAX_N], vis[MAX_N], vis_;

int hungary(int x) {
    for (int y = 0; y < B; y ++) {
        if ((s[x * B + y] & ~S) && vis[y] != vis_) {
            vis[y] = vis_;
            if (lin[y] == -1 || hungary(lin[y])) {
                lin[y] = x;
                return 1;
            }
        }
    }
    return 0;
}

int main() {
    int T = read_int();
    while (T --) {
        A = read_int();
        B = read_int();
        C = read_int();
        for (int x = 0; x < A; x ++) {
            for (int y = 0; y < B; y ++) {
                for (int z = 0; z < C; z ++) {
                    s0[(x * B + y) * C + z] = read_int();
                }
            }
        }
        if (A < C && A <= B) {
            for (int x = 0; x < A; x ++) {
                for (int y = 0; y < B; y ++) {
                    for (int z = 0; z < C; z ++) {
                        s[z * B + y] |= s0[(x * B + y) * C + z] << x;
                    }
                }
            }
            swap(A, C);
        } else if (B < C && B <= A) {
            for (int x = 0; x < A; x ++) {
                for (int y = 0; y < B; y ++) {
                    for (int z = 0; z < C; z ++) {
                        s[x * C + z] |= s0[(x * B + y) * C + z] << y;
                    }
                }
            }
            swap(B, C);
        } else {
            for (int x = 0; x < A; x ++) {
                for (int y = 0; y < B; y ++) {
                    for (int z = 0; z < C; z ++) {
                        s[x * B + y] |= s0[(x * B + y) * C + z] << z;
                    }
                }
            }
        }
        int ans = C;
        for (S = 0; S < 1 << C; S ++) {
            int res = __builtin_popcount(S);
            for (int y = 0; y < B; y ++) {
                lin[y] = -1;
            }
            for (int x = 0; x < A && res < ans; x ++) {
                vis_ ++;
                res += hungary(x);
            }
            ans = ans > res ? res : ans;
        }
        printf("%d\n", ans);
        for (int i = 0; i < A * B; i ++) {
            s[i] = 0;
        }
    }
    return 0;
}