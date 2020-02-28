#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int BIG_LEN = 12;
const int BIG_BIT = 60;
const i64 BIG_MOD = (1ll << BIG_BIT) - 1;

struct BigInt {
    i64 v[BIG_LEN];
    BigInt(i64 b = 0) {
        *this = b;
    }
    inline void operator = (i64 b) {
        if (b < 0) {
            for (int i = 0; i < BIG_LEN; i ++) {
                v[i] = BIG_MOD;
            }
        } else {
            for (int i = 0; i < BIG_LEN; i ++) {
                v[i] = 0;
            }
            v[0] = b;
        }
    }
    inline void operator = (const BigInt &b) {
        for (int i = 0; i < BIG_LEN; i ++) {
            v[i] = b.v[i];
        }
    }
    inline bool operator == (const BigInt &b) const {
        for (int i = 0; i < BIG_LEN; i ++) {
            if (v[i] != b.v[i]) {
                return false;
            }
        }
        return true;
    }
    inline bool operator < (const BigInt &b) const {
        for (int i = BIG_LEN - 1; i >= 0; i --) {
            if (v[i] != b.v[i]) {
                return v[i] < b.v[i];
            }
        }
        return false;
    }
    inline bool greater_than(i64 b) const {
        for (int i = 1; i < BIG_LEN; i ++) {
            if (v[i]) {
                return true;
            }
        }
        return v[0] > b;
    }
    inline void operator += (const BigInt &b) {
        i64 ov = 0;
        for (int i = 0; i < BIG_LEN; i ++) {
            v[i] += b.v[i] + ov;
            ov = v[i] >> BIG_BIT;
            v[i] &= BIG_MOD;
        }
    }
    inline void operator -= (const BigInt &b) {
        i64 ov = 0;
        for (int i = 0; i < BIG_LEN; i ++) {
            v[i] -= b.v[i] + ov;
            ov = v[i] < 0;
            v[i] &= BIG_MOD;
        }
    }
    inline i64 get_bit(int b) const {
        int b0 = b / BIG_BIT;
        int b1 = b % BIG_BIT;
        return v[b0] >> b1 & 1;
    }
    friend inline const BigInt & min(const BigInt &a, const BigInt &b) {
        return a < b ? a : b;
    }
    friend inline BigInt operator - (const BigInt &a, const BigInt &b) {
        BigInt c = a;
        c -= b;
        return c;
    }
    friend inline i64 operator >> (const BigInt &a, int b) {
        int b0 = b / BIG_BIT;
        int b1 = b % BIG_BIT;
        i64 c = a.v[b0] >> b1;
        if (b0 + 1 < BIG_LEN) {
            c |= a.v[b0 + 1] << BIG_BIT - b1;
        }
        return c;
    }
    static inline BigInt shl(i64 a, int b) {
        BigInt c(0);
        int b0 = b / BIG_BIT;
        int b1 = b % BIG_BIT;
        c.v[b0] = a << b1 & BIG_MOD;
        if (b0 + 1 < BIG_LEN) {
            c.v[b0 + 1] = a >> BIG_BIT - b1;
        }
        return c;
    }
};

const int MAX_N = 700 + 5;
const int MAX_V = 1400 + 15;
const int MAX_E = 300000 + 5;

int N, LIS;
int a[MAX_N], b[MAX_N], c[MAX_N];
int fl[MAX_N], fr[MAX_N];

int S, T, E;
int elast[MAX_V], ecur[MAX_V], dis[MAX_V], gap[MAX_V];
struct Edge {
    int y, next;
    BigInt c;
} e[MAX_E];

void dp() {
    LIS = 0;
    for (int i = 1; i <= N; i ++) {
        fl[i] = 1;
        for (int j = i - 1; j >= 1; j --) {
            if (a[j] < a[i] && fl[i] <= fl[j]) {
                fl[i] = fl[j] + 1;
            }
        }
        LIS = max(LIS, fl[i]);
    }
    for (int i = N; i >= 1; i --) {
        fr[i] = 1;
        for (int j = i + 1; j <= N; j ++) {
            if (a[i] < a[j] && fr[i] <= fr[j]) {
                fr[i] = fr[j] + 1;
            }
        }
    }
}

inline void add_edge(int a, int b, const BigInt &c) {
    e[E].y = b;
    e[E].c = c;
    e[E].next = elast[a];
    elast[a] = E ++;
    e[E].y = a;
    e[E].c = 0;
    e[E].next = elast[b];
    elast[b] = E ++;
}

void bfs() {
    for (int i = 1; i <= T; i ++) {
        dis[i] = T;
        gap[i] = 0;
        ecur[i] = elast[i];
    }
    gap[0] = 0;
    dis[T] = 0;
    queue<int> q;
    q.push(T);
    while (q.size()) {
        int u = q.front();
        q.pop();
        for (int j = elast[u]; j; j = e[j].next) {
            int v = e[j].y;
            if (dis[v] > dis[u] + 1) {
                dis[v] = dis[u] + 1;
                q.push(v);
            }
        }
    }
    for (int i = 1; i <= T; i ++) {
        gap[dis[i]] ++;
    }
}

BigInt isap(int u, const BigInt &flow) {
    if (u == T) {
        return flow;
    }
    BigInt flow_now = 0;
    for (int &j = ecur[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (e[j].c.greater_than(0) && dis[u] == dis[v] + 1) {
            const BigInt &f = isap(v, min(flow - flow_now, e[j].c));
            flow_now += f;
            e[j].c -= f;
            e[j ^ 1].c += f;
            if (dis[S] == T || flow == flow_now) {
                return flow_now;
            }
        }
    }
    if (!-- gap[dis[u]]) {
        dis[S] = T;
    }
    ++ gap[++ dis[u]];
    ecur[u] = elast[u];
    return flow_now;
}

int main() {
    int Tt;
    scanf("%d", &Tt);
    while (Tt --) {
        scanf("%d", &N);
        for (int i = 1; i <= N; i ++) {
            scanf("%d", &a[i]);
        }
        for (int i = 1; i <= N; i ++) {
            scanf("%d", &b[i]);
        }
        for (int i = 1; i <= N; i ++) {
            scanf("%d", &c[i]);
        }
        dp();
        S = 1;
        T = N * 2 + 2;
        E = 2;
        BigInt INF = BigInt::shl(1 << 16, N);
        for (int i = 1; i <= N; i ++) {
            if (fl[i] + fr[i] == LIS + 1){
                add_edge(i << 1, i << 1 | 1, BigInt::shl(b[i], N) - BigInt::shl(1, N - c[i]));
                if (fl[i] == 1) {
                    add_edge(S, i << 1, INF);
                }
                if (fr[i] == 1) {
                    add_edge(i << 1 | 1, T, INF);
                }
            }
        }
        for (int i = 1; i <= N; i ++) {
            for (int j = i + 1; j <= N; j ++) {
                if (a[i] < a[j] && fl[i] + fr[j] == LIS) {
                    add_edge(i << 1 | 1, j << 1, INF);
                }
            }
        }
        BigInt flow = 0;
        for (bfs(); dis[S] < T; flow += isap(S, INF));
        i64 ans_cost = (flow >> N) + 1;
        flow = BigInt::shl(ans_cost, N) - flow;
        vector<int> ans;
        for (int i = 1; i <= N; i ++) {
            if (flow.get_bit(N - c[i])) {
                ans.push_back(i);
            }
        }
        sort(ans.begin(), ans.end());
        printf("%lld %d\n", ans_cost, ans.size());
        for (int i = 0, sz = ans.size(); i < sz; i ++) {
            printf("%d%c", ans[i], i + 1 < sz ? ' ' : '\n');
        }
        for (int i = 1; i <= T; i ++) {
            elast[i] = 0;
        }
    }
    return 0;
}