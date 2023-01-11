#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000000 + 5;
const int S = 1000;
const int P = 999999223, B = 29, C = 206896391;

int n, F;
int p[MAX_N];
char s[MAX_N];

struct Hash {
    int l, h;
    inline void ll(char c) {
        l ++, h = (1ll * h * B + c) % P;
    }
    inline void rr(char c) {
        h = (h + 1ll * c * p[l]) % P, l ++;
    }
    inline void lr(char c) {
        h = 1ll * (h - c + P) * C % P, l --;
    }
    inline void rl(char c) {
        l --, h = (h + 1ll * c * (P - p[l])) % P;
    }
} a, b, c, d;

int main() {
    scanf("%d%s", &n, s + 1);
    for (int i = p[0] = 1; i <= n; i ++) {
        p[i] = 1ll * p[i - 1] * B % P;
    }
    for (int i = 1; i <= n >> 1; i ++) {
        c.rr(s[i]), d.ll(s[n - i + 1]);
    }
    for (int i = n >> 1; i >= 1; i --) {
        if (i + a.l < n >> 1) a.rr(s[i + a.l + 1]), b.ll(s[n - i - b.l]);
        for (; a.l && a.h != b.h; a.rl(s[i + a.l]), b.lr(s[n - i - b.l + 1]));
        F = c.h == d.h && F < i + a.l ? i + a.l : F;
        c.rl(s[i]), d.lr(s[n - i + 1]);
        a.ll(s[i]), b.rr(s[n - i + 1]);
    }
    printf("%d\n", F);
    return 0;
}