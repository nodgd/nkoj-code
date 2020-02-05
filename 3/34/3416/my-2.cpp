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

struct SetNode {
    int l, r, c;
    SetNode(int l_ = 0, int r_ = 0, int c_ = 0)
        : l(l_), r(r_), c(c_) {
    }
    inline bool operator < (const SetNode &b) const {
        return l < b.l;
    }
};

int N, Q;
set<SetNode> s;

int main() {
    N = read_int();
    Q = read_int();
    for (int i = 1, c; i <= N; i ++) {
        do {
            c = read_char();
        } while (c < 'a');
        s.insert(SetNode(i, i, c));
    }
    s.insert(SetNode(N + 1, N + 1, '\n'));
    while (Q --) {
        int l = read_int();
        int r = read_int();
        int k = read_int();
        static int cnt[26];
        SetNode a = *-- s.upper_bound(SetNode(l, 0, 0));
        if (a.l != l) {
            s.erase(a);
            s.insert(SetNode(a.l, l - 1, a.c));
            s.insert(SetNode(l, a.r, a.c));
        }
        a = *-- s.upper_bound(SetNode(r, 0, 0));
        if (a.r != r) {
            s.erase(a);
            s.insert(SetNode(a.l, r, a.c));
            s.insert(SetNode(r + 1, a.r, a.c));
        }
        while (s.size()) {
            a = *s.lower_bound(SetNode(l, 0, 0));
            if (a.r > r) {
                break;
            }
            s.erase(a);
            cnt[a.c - 'a'] += a.r - a.l + 1;
        }
        for (int c = k ? 0 : 25, p = l; c < 26 && c >= 0; c += k ? 1 : -1) {
            if (cnt[c]) {
                s.insert(SetNode(p, p + cnt[c] - 1, c + 'a'));
                p += cnt[c];
                cnt[c] = 0;
            }
        }
    }
    while (s.size()) {
        SetNode a = *s.begin();
        s.erase(a);
        for (; a.l <= a.r; a.l ++) {
            printf("%c", a.c);
        }
    }
    return 0;
}