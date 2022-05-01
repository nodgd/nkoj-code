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
const int MAX_SEG = 1 << 21 | 5;
const int MAX_REC = 10000000 + 5;

int N, Q;

int pn, is_prime[MAX_N];
vector<int> pid[MAX_N];

int T, stt[MAX_N];
vector<pair<int,int>> vat[MAX_N];
int ql[MAX_Q], qr[MAX_Q], qans[MAX_N];

priority_queue<int> pa[MAX_N], pd[MAX_N];
int sh, sm[MAX_SEG];

void init_prime() {
    for (int i = 2; i <= N; i ++) {
        is_prime[i] = 1;
    }
    for (int i = 2; i <= N; i ++) {
        if (is_prime[i]){
            is_prime[i] = ++ pn;
            pid[i].push_back(pn);
            for (int j = i + i; j <= N; j += i) {
                is_prime[j] = 0;
                pid[j].push_back(pn);
            }
        }
    }
}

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

stack<pair<int,int>> st;
set<int> pst[MAX_P];
void insert(set<int> &s, int x) {
    auto it1 = s.insert(x).first, it2 = it1;
    int xl = it1 == s.begin() ? 0 : *-- it1;
    int xr = ++ it2 == s.end() ? 0 : *it2;
    if (xl) {
        st.push(make_pair(x, segment_get(x)));
        segment_modify(x, xl);
    }
    if (xr) {
        st.push(make_pair(xr, segment_get(xr)));
        segment_modify(xr, x);
    }
}
void recycle_solve(int i, int l, int r) {
    int sz = st.size();
    for (int x: rcy[i]) {
        for (int k: pid[x]) {
            insert(pst[k], x);
        }
    }
    if (l == r) {
        qans[l] = segment_query(ql[l], qr[l]);
    } else {
        int mid = l + r >> 1;
        recycle_solve(i << 1, l, mid);
        recycle_solve(i << 1 | 1, mid + 1, r);
    }
    for (; st.size() > sz; st.pop()) {
        pair<int,int> t = st.top();
        segment_modify(t.first, t.second);
    }
    for (int x: rcy[i]) {
        for (int k: pid[x]) {
            pst[k].erase(x);
        }
    }
}

int main() {
    N = read_int();
    init_prime();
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
    }
    for (int x = 2; x <= N; x ++) {
        for (pair<int,int> &s: vat[x]) {
            recycle_modify(1, 1, T, s.first, s.second, x);
        }
    }
    segment_build(N);
    recycle_solve(1, 1, T);
    for (int i = 1; i <= T; i ++) {
        printf(qans[i] < ql[i] ? "NE\n" : "DA\n");
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}