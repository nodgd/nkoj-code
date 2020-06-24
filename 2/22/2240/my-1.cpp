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
inline int read_string(char* s) {
    char* s0 = s;
    for (char ch = read_char(); ch > ' '; ch = read_char()) {
        *s ++ = ch;
    }
    return s - s0;
}

const int MAX_N = 500000 + 5;

int T, n, N, ans;
int v[26], sv[MAX_N << 1];
char s[MAX_N << 2];

int main() {
    T = read_int();
    while (T --) {
        for (int i = 0; i < 26; i ++) {
            v[i] = read_int();
        }
        n = read_string(s + 1);
        N = n << 2;
        for (int i = n; i >= 1; i --) {
            s[i + n] = s[i];
        }
        for (int i = 1; i <= n << 1; i ++) {
            sv[i] = sv[i - 1] + v[s[i] - 'a'];
        }
        for (int i = n << 1; i >= 1; i --) {
            s[i << 1] = s[i];
            s[i << 1 | 1] = '_';
        }
        s[0] = '#', s[1] = '_', s[N + 2] = '$';
        for (int i = 1, o = 1; i <= N; i ++) {
            int k = max(0, min(r[o + o - i], o + r[o] - i));
            for (; s[i + k] == s[i - k]; k ++);
            r[i] = k;
            o = o + r[o] < i + r[i] ? i : o;
        }
        ans = 0;
        for (int i = 2; i <= n << 1; i ++) {
            int k = r[i];
            int sl = i - k + 2 >> 1;
            int sr = i + k - 2 >> 1;
            k = sr - sl + 1;
            int dk = k < n ? 0 : k - n + 2 & ~1;
            sl += dk >> 1;
            sr -= dk >> 1;
            k = r[i + n];
            int tl = i + n - k + 2 >> 1;
            int tr = i + n + k - 2 >> 1;
            k = tr - tl + 1;
            dk = k < n ? 0 : k - n + 2 & ~1;
            tl += dk >> 1;
            tr -= dk >> 1;
            if (sl <= sr && tl <= tr && sr - sl + 1 + tr - tl + 1 >= n) {
                ans = max(ans, sv[n]);
            }
            if (sl <= sr) {
                ans = max(ans, sv[sr] - sv[sl - 1]);
            }
        }
        printf("%d\n", ans);
    }
    return 0;
}