#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
typedef __int128_t i128;

const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, stdin), rp = rb, *rp ++) : *rp ++;
}
inline i64 read_int() {
    i64 x = 0;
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

int T, N, Kmax, Kmin;
i64 A, B, C, L, R, ans;
i64 sg, qmax, q[MAX_N];
i64 m[MAX_N], lm[MAX_N];
int rk[MAX_N], pos[MAX_N], arr[MAX_N];

void solve_case0() {// A=0，sg值是纯循环，要特判
    Kmin = B / C;
    for (int i = 1; i <= N; i ++) {
        sg ^= q[i] % (Kmin + 1);
    }
    ans = (R - sg) / (Kmin + 1);
    ans -= (L - 1 - sg) / (Kmin + 1);
    
}
void solve_case1() {// A>=C，sg值就等于石子数，没有循环，要特判
    for (int i = 1; i <= N; i ++) {
        sg ^= q[i];
    }
    ans = L <= sg && sg <= R;
}
void solve_case2() {// A<C
    sort(q + 1, q + N + 1);
    // 算mex区间长度=k的最小石子数m[k]
    Kmin = B / C;
    Kmax = ((i128)A * qmax + B) / C;
    for (int k = 0; k <= Kmax + 1; k ++) {
        m[k] = ((i128)C * k - B + A - 1) / A;
        m[k] = max(m[k], (i64)k);
    }

    // 算k该插入到sg值排列的第几个空隙rk[k]，和此时排列的开头对应的石子数lm[k]
    i64 l = 0;
    lm[0] = 0, rk[0] = 0;
    for (int k = 1; k <= Kmax; k ++) {
        lm[k] = lm[k - 1];
        lm[k] += (m[k] - lm[k] - 1) / k * k;
        rk[k] = m[k] - lm[k];
    }

    // 搞个树状数组，根据rk[k]倒序填入k得到sg值排列
    static int bn, bs, bc[MAX_N];
    auto bit__init = [] () {
        bn = Kmax + 1;
        for (bs = 1; bs << 1 <= bn; bs <<= 1);
        for (int j = 1; j <= bn; j ++) {
            bc[j] = j & -j;
        }
    };
    auto bit__add = [] (int j, int d) {
        for (j ++; j <= bn; j += j & -j) {
            bc[j] += d;
        }
    };
    auto bit__find = [] (int rk) {//树状数组求[0,Kmax]的第rk个1
        int j = 0, s = bs;
        for (rk ++; s; s >>= 1) {
            if (j + s <= bn && bc[j + s] < rk) {
                rk -= bc[j += s];
            }
        }
        return j + 1 - 1;// 树状数组本身+1，但偏移量-1
    };

    bit__init();
    for (int k = Kmax; k >= 0; k --) {
        pos[k] = bit__find(rk[k]);
        arr[pos[k]] = k;
        bit__add(pos[k], -1);
    }

    // 把给定的每堆石子的sg值算出来
    for (int k = 0, i = 1; k <= Kmax; k ++) {
        bit__add(pos[k], 1);
        for (; i <= N && q[i] < m[k + 1]; i ++) {
            int rk_ = (q[i] - lm[k]) % (k + 1);
            int pos_ = bit__find(rk_);
            sg ^= arr[pos_];
        }
    }

    // 最后，算[L,R]内sg值符合要求的石子数量有多少种
    if (sg > Kmax) return;
    i64 x = m[sg];
    for (int k = sg; k <= Kmax; k ++) {
        if (x < lm[k]) { // sg值排列要跳过若干个循环了！
            i64 l = max(L, x), r = min(R, lm[k] - 1);
            if (l <= r) {
                ans += (r - x % k) / k;
                ans -= (l - 1 - x % k + k - 1) / k - 1;
                L = r + 1;
            }
            x += (lm[k] - x + k - 1) / k * k;
            x += pos[k] < pos[sg];
        } else if (k != sg && m[k] <= x) {
            x ++; // sg值排列在x的左边插入了其他数
        }
    }
    if (L <= R && x <= R) { // 还没完呢
        int k = Kmax + 1;
        L = max(L, x);
        ans += (R - x % k) / k;
        ans -= (L - 1 - x % k + k - 1) / k - 1;
    }
}

int main() {
    for (T = read_int(); T --; ) {
        A = read_int(), B = read_int(), C = read_int();
        N = read_int();
        N --, qmax = 0, sg = 0, ans = 0;
        for (int i = 1; i <= N; i ++) {
            q[i] = read_int();
            qmax = max(qmax, q[i]);
        }
        L = read_int(), R = read_int();
        qmax = max(qmax, R);
        if (A == 0) {
            solve_case0();
        } else if (A >= C || ((i128)A * qmax + B) / C >= qmax) {
            solve_case1();
        } else {
            solve_case2();
        }
        printf("%lld\n", ans);
    }
    return 0;
}