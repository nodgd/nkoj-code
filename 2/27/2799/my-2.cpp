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

typedef long long i64;

const int MAX_N = 500 + 5;

int N, Q;
struct River {
    int l, h, a;
    int n, son[MAX_N];
} r[MAX_N];
int vis[MAX_N], vis_;

struct Node {
    int k, f, t;
    Node(int k_, int f_, int t_) : k(k_), f(f_), t(t_) {}
};

i64 solve(int k, int f, int t) {
    i64 ans = 0;
    queue<Node> q;
    q.push(Node(k, f, t));
    vis_ ++;
    vis[k] = vis_;
    while (q.size()) {
        k = q.front().k;
        f = q.front().f;
        t = q.front().t;
        q.pop();
        ans += min(t, r[k].l - f) * 3;
        ans += min(t, f * 3);
        // printf("k=%d, t=%d, ans=%lld\n", k, t, ans);

        int j = r[k].h;
        int jt = t - r[k].l + f;
        if (j && vis[j] != vis_ && jt > 0) {
            vis[j] = vis_;
            q.push(Node(j, r[k].a, jt));
        }
        for (int i = 1; i <= r[k].n; i ++) {
            j = r[k].son[i];
            jt = t - max((f - r[j].a) * 3, r[j].a - f);
            if (vis[j] != vis_ && jt > 0) {
                vis[j] = vis_;
                q.push(Node(j, r[j].l, jt));
            }
        }
    }
    return ans;
}

int main() {
    N = read_int();
    Q = read_int();
    for (int i = 1; i <= N; i ++) {
        r[i].l = read_int();
        int j = r[i].h = read_int();
        r[i].a = read_int();
        if (j) {
            r[j].son[++ r[j].n] = i;
        }
    }
    int K = read_int();
    for (int i = 1; i <= Q; i ++) {
        int F = read_int();
        int T = read_int();
        i64 ans = solve(K, F, T);
        printf("%lld\n", ans);
        K = ans % N + 1;
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}