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
const int MAX_N = 100000 + 5;
const int MAX_SEG1 = 1 << 18 | 5;
const int MAX_SEG2 = 30000000 + 5;
#define mid (l + r >> 1)

int N, Q;
int a[MAX_N];

namespace SEG1 {
    i64 s[MAX_N];
    int mx[MAX_SEG1], qres;
    i64 get_sum(int l, int r) {
        i64 res = 0;
        for (int i = r; i >= 1; i -= i & -i) {
            res += s[i];
        }
        for (int i = l - 1; i >= 1; i -= i & -i) {
            res -= s[i];
        }
        return res;
    }
    inline void update(int i) {
        mx[i] = max(mx[i << 1], mx[i << 1 | 1]);
    }
    void __build(int i, int l, int r) {
        if (l == r) {
            mx[i] = a[l];
        } else {
            __build(i << 1, l, mid);
            __build(i << 1 | 1, mid + 1, r);
            update(i);
        }
    }
    void build() {
        __build(1, 1, N);
        for (int i = 1; i <= N; i ++) {
            s[i] = s[i - 1] + a[i];
        }
        for (int i = N; i >= 1; i --) {
            s[i] -= s[i & i - 1];
        }
    }
    void __modify(int i, int l, int r, int pos) {
        if (l == r) {
            mx[i] = a[l];
            return;
        }
        if (pos <= mid) {
            __modify(i << 1, l, mid, pos);
        } else {
            __modify(i << 1 | 1, mid + 1, r, pos);
        }
        update(i);
    }
    void modify(int pos, int val) {
        val -= a[pos];
        for (int i = pos; i <= N; i += i & -i) {
            s[i] += val;
        }
        a[pos] += val;
        __modify(1, 1, N, pos);
    }
    void __left_gt(int i, int l, int r, int pos, int val) {
        if (mx[i] <= val) {
            return;
        }
        if (l == r) {
            qres = l;
            return;
        }
        if (mid < pos) {
            __left_gt(i << 1 | 1, mid + 1, r, pos, val);
        }
        if (!qres) {
            __left_gt(i << 1, l, mid, pos, val);
        }
    }
    int left_gt(int pos, i64 val) {
        if (val > 1e9) {
            return 0;
        }
        qres = 0;
        __left_gt(1, 1, N, pos, val);
        return qres;
    }
    void __right_gt(int i, int l, int r, int pos, int val) {
        if (mx[i] <= val) {
            return;
        }
        if (l == r) {
            qres = l;
            return;
        }
        if (pos <= mid) {
            __right_gt(i << 1, l, mid, pos, val);
        }
        if (!qres) {
            __right_gt(i << 1 | 1, mid + 1, r, pos, val);
        }
    }
    int right_gt(int pos, i64 val) {
        if (val > 1e9) {
            return N + 1;
        }
        qres = 0;
        __right_gt(1, 1, N, pos, val);
        return qres ? qres : N + 1;
    }
}

namespace SEG2 {
    struct Interval {
        int l, r;
        Interval() : l(0), r(0) {}
        Interval(int l_, int r_) : l(l_), r(r_) {}
        bool operator < (const Interval &t) const {
            return l < t.l || l == t.l && r < t.r;
        }
        bool operator == (const Interval &t) const {
            return l == t.l && r == t.r;
        }
    };
    map<Interval, int> va;
    int root[MAX_N], total;
    struct Node {
        int ls, rs, sum;
    } node[MAX_SEG2];

    void add2(int &i, int l, int r, int pos, int val) {
        i = i ? i : ++ total;
        node[i].sum += val;
        if (l == r) {
            return;
        }
        if (pos <= mid) {
            add2(node[i].ls, l, mid, pos, val);
        } else {
            add2(node[i].rs, mid + 1, r, pos, val);
        }
    }
    void add1(int l, int r, int val) {
        for (int i = r; i <= N; i += i & -i) {
            add2(root[i], 1, N, l, val);
        }
    }
    int get_sum2(int i, int l, int r, int ql, int qr) {
        if (!i || ql <= l && r <= qr) {
            return node[i].sum;
        }
        int res = 0;
        if (ql <= mid) {
            res += get_sum2(node[i].ls, l, mid, ql, qr);
        }
        if (qr > mid) {
            res += get_sum2(node[i].rs, mid + 1, r, ql, qr);
        }
        return res;
    }
    int get_sum1(int l, int r) {
        int res = 0;
        for (int i = r; i >= 1; i -= i & -i) {
            res += get_sum2(root[i], 1, N, l, N);
        }
        Interval t = (Interval) {l, r};
        if (va.find(t) != va.end()) {
            res -= va[t];
        }
        return res;
    }
    Interval expend_self(Interval t, int lim_l, int lim_r) {
        i64 sum = SEG1::get_sum(t.l, t.r);
        while (1) {
            if (t.l > lim_l && a[t.l - 1] <= sum) {
                t.l = SEG1::left_gt(t.l - 1, sum) + 1;
                t.l = max(t.l, lim_l);
                sum = SEG1::get_sum(t.l, t.r);
            } else if (t.r < lim_r && a[t.r + 1] <= sum) {
                t.r = SEG1::right_gt(t.r + 1, sum) - 1;
                t.r = min(t.r, lim_r);
                sum = SEG1::get_sum(t.l, t.r);
            } else {
                break;
            }
        }
        return t;
    }
    Interval expend_fath(Interval t, int lim_l, int lim_r) {
        if (t.l > lim_l && (t.r == lim_r || a[t.l - 1] < a[t.r + 1])) {
            t.l --;
        } else {
            t.r ++;
        }
        t = expend_self(t, lim_l, lim_r);
        return t;
    }
    void build() {
        va[Interval(1, N)] = N;
        for (int i = 1; i <= N; i ++) {
            Interval t1 = expend_self(Interval(i, i), 1, N);
            int last_len = 0;
            while (va.find(t1) == va.end()) {
                Interval t2 = expend_fath(t1, 1, N);
                int len = t1.r - t1.l + 1;
                va[t1] = len - last_len;
                last_len = len;
                t1 = t2;
            }
            va[t1] -= last_len;
        }
        for (auto t: va) {
            add1(t.first.l, t.first.r, t.second);
        }
    }
    void modify(int pos, int val) {
        int old_val = a[pos];
        if (val == old_val) {
            return;
        }
        vector<Interval> td, ta;
        for (int p = max(pos - 1, 1); p <= min(pos + 1, N); p ++) {
            Interval t1 = expend_self(Interval(p, p), 1, N);
            while (1) {
                td.push_back(t1);
                if (t1.l == 1 && t1.r == N) {
                    break;
                }
                t1 = expend_fath(t1, 1, N);
            }
        }
        SEG1::modify(pos, val);
        for (int p = max(pos - 1, 1); p <= min(pos + 1, N); p ++) {
            Interval t1 = expend_self(Interval(p, p), 1, N);
            while (1) {
                ta.push_back(t1);
                if (t1.l == 1 && t1.r == N) {
                    break;
                }
                t1 = expend_fath(t1, 1, N);
            }
        }
        auto cmp = [] (const Interval &a, const Interval &b) {
            return a.r - a.l < b.r - b.l || a.r - a.l == b.r - b.l && a.l < b.l;
        };
        sort(td.begin(), td.end(), cmp);
        sort(ta.begin(), ta.end(), cmp);
        int nd = unique(td.begin(), td.end()) - td.begin();
        int na = unique(ta.begin(), ta.end()) - ta.begin();
        td.resize(nd);
        ta.resize(na);
        for (int i = 0, j = 0; i < nd || j < na; ) {
            if (i < nd && j < na && td[i] == ta[j]) {
                int new_va = td[i].r - td[i].l + 1 - get_sum1(td[i].l, td[i].r);
                add1(td[i].l, td[i].r, new_va - va[td[i]]);
                va[td[i]] = new_va;
                i ++, j ++;
            } else if (i < nd && (j == na || cmp(td[i], ta[j]))) {
                add1(td[i].l, td[i].r, -va[td[i]]);
                va.erase(td[i]);
                i ++;
            } else {
                int new_va = ta[j].r - ta[j].l + 1 - get_sum1(ta[j].l, ta[j].r);
                va[ta[j]] = new_va;
                add1(ta[j].l, ta[j].r, new_va);
                j ++;
            }
        }
    }
    int query(int l, int r) {
        int ll = l, rr = r;
        Interval t1 = expend_self(Interval(l, l), l, r);
        while (t1.r != r) {
            ll = t1.r + 1;
            t1 = expend_fath(t1, l, r);
        }
        Interval t2 = expend_self(Interval(r, r), l, r);
        while (t2.l != l) {
            rr = t2.l - 1;
            t2 = expend_fath(t2, l, r);
        }
        int res = get_sum1(ll, rr);
        res += ll - l + r - rr;
        res = r - l + 1 - res;
        return res;
    }
}

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
    }
    SEG1::build();
    SEG2::build();
    Q = read_int();
    for (int i = 1; i <= Q; i ++) {
        int op = read_int(), x = read_int(), y = read_int();
        if (op == 1) {
            SEG2::modify(x, y);
        } else {
            int res = SEG2::query(x, y);
            printf("%d\n", res);
        }
    }
    return 0;
}