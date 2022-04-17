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

const int MAX_N = 1000000 + 5;
const int MAX_P = 80000 + 5;
const int MAX_Q = 200000 + 5;
const int MAX_RCY = 1 << 19 | 5;
const int MAX_SEG = 1 << 21 | 5;

int N, Q;

char is_prime[MAX_N];
int pn, prime[MAX_P], pid[MAX_N];
int mip[MAX_N], mad[MAX_N];
void init_prime() {
    for (int i = 2; i <= N; i ++) {
        is_prime[i] = 1;
    }
    for (int i = 2; i <= N; i ++) {
        if (is_prime[i]) {
            prime[++ pn] = i;
            pid[i] = pn;
            mip[i] = pn;
            mad[i] = 1;
        }
        for (int j = 1, t; j <= pn && (t = i * prime[j]) <= N; j ++) {
            is_prime[t] = 0;
            mip[t] = j;
            if (i % prime[j]) {
                mad[t] = i;
            } else {
                mad[t] = mad[i];
                break;
            }
        }
    }
}

int T, stt[MAX_N];
vector<pair<int,int>> vat[MAX_N];
int ql[MAX_Q], qr[MAX_Q], qans[MAX_N];
void offline_operation() {
    Q = read_int();
    for (int i = 1, ch; i <= Q; i ++) {
        do ch = read_char();
        while (ch <= 'A');
        if (ch == 'S') {
            int x = read_int();
            if (stt[x] && stt[x] <= T && x > 1) {
                vat[x].push_back(make_pair(stt[x], T));
            }
            stt[x] = stt[x] ? 0 : T + 1;
        } else {
            T ++, ql[T] = read_int(), qr[T] = read_int();
        }
    }
    for (int x = 2; x <= N; x ++) {
        if (stt[x] && stt[x] <= T) {
            vat[x].push_back(make_pair(stt[x], T));
        }
        stt[x] = !vat[x].empty();
    }
}

priority_queue<int> pa[MAX_N], pd[MAX_N];
int sh, sm[MAX_SEG];
void segment_build(int n) {
    for (sh = 1; sh < n + 2; sh <<= 1);
}
void segment_modify(int p, int v) {
    for (sm[p += sh] = v; p >>= 1; ) {
        sm[p] = max(sm[p << 1], sm[p << 1 | 1]);
    }
}
int segment_query(int l, int r) {
    int t = 0;
    for (l = l + sh - 1, r = r + sh + 1; l + 1 < r; l >>= 1, r >>= 1) {
        if (~l & 1) t = max(t, sm[l ^ 1]);
        if (r & 1) t = max(t, sm[r ^ 1]);
    }
    return t;
}
int segment_get(int i) {
    return sm[sh + i];
}
void insert_pair(int x, int y) {
    int a = pa[y].empty() ? 0 : pa[y].top();
    pa[y].push(x);
    int b = pa[y].top();
    if (a != b) segment_modify(y, b);
}
void erase_pair(int x, int y) {
    priority_queue<int> &ay = pa[y], &dy = pd[y];
    int a = ay.top();
    for (dy.push(x); dy.size() && ay.top() == dy.top(); ay.pop(), dy.pop());
    int b = ay.empty() ? 0 : ay.top();
    if (a != b) segment_modify(y, b);
}

vector<int> pmp[MAX_P];
vector<int> aid[MAX_N];
int li_;
struct ListNode {
    int x, l, r;
} li[MAX_Q * 7];
void prime_multiple() {
    for (int x = 2; x <= N; x ++) {
        if (vat[x].empty()) continue;
        for (int y = x; y > 1; y = mad[y]) {
            pmp[mip[y]].push_back(x);
        }
    }
    for (int i = 1; i <= pn; i ++) {
        int la = 0, lax = 0;
        for (int x: pmp[i]) {
            int k = ++ li_;
            aid[x].push_back(k);
            li[k].x = x;
            li[k].l = la;
            if (la) li[la].r = k;
            la = k;
            if (lax) pa[x].push(lax);
            lax = x;
        }
    }
    segment_build(N);
    for (int x = 2; x <= N; x ++) {
        if (pa[x].size()) {
            segment_modify(x, pa[x].top());
        }
    }
}

vector<int> rcy[MAX_SEG];
void recycle_modify(int i, int l, int r, int ml, int mr, int mv) {
    if (ml <= l && r <= mr) {
        return rcy[i].push_back(mv);
    }
    int mid = l + r >> 1;
    if (ml <= mid) {
        recycle_modify(i << 1, l, mid, ml, mr, mv);
    }
    if (mid < mr) {
        recycle_modify(i << 1 | 1, mid + 1, r, ml, mr, mv);
    }
}
void recycle_init() {
    for (int x = 2; x <= N; x ++) {
        int t = 0;
        if (vat[x].empty()) continue;
        for (pair<int,int> &s: vat[x]) {
            if (t + 1 <= s.first - 1) {
                recycle_modify(1, 1, T, t + 1, s.first - 1, x);
            }
            t = s.second;
        }
        if (t + 1 <= T) {
            recycle_modify(1, 1, T, t + 1, T, x);
        }
    }
}
void recycle_solve(int i, int l, int r) {
    for (int x: rcy[i]) {
        for (int k: aid[x]) {
            int kl = li[k].l, kr = li[k].r;
            if (kl) erase_pair(li[kl].x, x), li[kl].r = kr;
            if (kl && kr) insert_pair(li[kl].x, li[kr].x);
            if (kr) erase_pair(x, li[kr].x), li[kr].l = kl;
        }
    }
    if (l == r) {
        qans[l] = segment_query(ql[l], qr[l]);
    } else {
        int mid = l + r >> 1;
        recycle_solve(i << 1, l, mid);
        recycle_solve(i << 1 | 1, mid + 1, r);
    }
    if (r == T) return;
    reverse(rcy[i].begin(), rcy[i].end());
    for (int x: rcy[i]) {
        for (int k: aid[x]) {
            int kl = li[k].l, kr = li[k].r;
            if (kr) insert_pair(x, li[kr].x), li[kr].l = k;
            if (kl && kr) erase_pair(li[kl].x, li[kr].x);
            if (kl) insert_pair(li[kl].x, x), li[kl].r = k;
        }
    }
}

int main() {
    N = read_int();
    init_prime();
    offline_operation();
    prime_multiple();
    recycle_init();
    recycle_solve(1, 1, T);
    for (int i = 1; i <= T; i ++) {
        printf(qans[i] < ql[i] ? "NE\n" : "DA\n");
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}