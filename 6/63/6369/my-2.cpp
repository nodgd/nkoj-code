#include <bits/stdc++.h>

int main() {
    using namespace std;

    typedef char i8;
    typedef unsigned char u8;
    typedef short i16;
    typedef unsigned short u16;
    typedef int i32;
    typedef unsigned int u32;
    typedef long long i64;
    typedef unsigned long long u64;
    #ifdef __int128_t
        typedef __int128_t i128;
        typedef __uint128_t u128;
    #endif
    typedef float f32;
    typedef double f64;

    static char _R_read_buf[1 << 20];
    static char* _R_read_ptr = _R_read_buf;
    static char* _R_read_end = _R_read_buf;
    static bool _R_read_eof = false;
    static auto read_char = [&] () {
        if (_R_read_eof) {
            return '\0';
        }
        if (_R_read_ptr == _R_read_end) {
            _R_read_end = _R_read_buf + fread(_R_read_buf, 1, 1 << 20, stdin);
            _R_read_ptr = _R_read_buf;
        }
        if (_R_read_end == _R_read_buf) {
            _R_read_eof = true;
            return '\0';
        }
        return *_R_read_ptr ++;
    };
    static auto read_eof = [&] () {
        char ch = read_char();
        while (!_R_read_end && ch <= ' ') {
            ch = read_char();
        }
        _R_read_ptr -= !_R_read_eof;
        return _R_read_eof;
    };
    static auto read_visible_char = [&] () {
        char ch = read_char();
        while (!_R_read_eof && ch <= ' ') {
            ch = read_char();
        }
        return ch;
    };
    static auto read_string = [&] (char* s, bool accept_space = false) {
        char ch = read_char();
        while (!_R_read_eof && (ch < ' ' || (ch == ' '  && !accept_space))) {
            ch = read_char();
        }
        if (_R_read_eof) {
            return;
        }
        while (ch > ' ' || (accept_space && ch == ' ')) {
            *s++ = ch;
            ch = read_char();
        }
        *s = 0;
    };
    static auto read_int = [&] () {
        int x = 0;
        bool flag = false;
        char ch = read_char();
        while (!_R_read_eof && ch != '-' && (ch < '0' || ch > '9')) {
            ch = read_char();
        }
        if (_R_read_eof) {
            return 0;
        }
        if (ch == '-') {
            flag = true;
            ch = read_char();
        }
        for (x = 0; ch >= '0' && ch <= '9'; ch = read_char()) {
            x = x * 10 + (ch - '0');
        }
        return flag ? -x : x;
    };
    static auto read_int64 = [&] () {
        i64 x = 0;
        bool flag = false;
        char ch = read_char();
        while (!_R_read_eof && ch != '-' && (ch < '0' || ch > '9')) {
            ch = read_char();
        }
        if (_R_read_eof) {
            return 0ll;
        }
        if (ch == '-') {
            flag = true;
            ch = read_char();
        }
        for (x = 0; ch >= '0' && ch <= '9'; ch = read_char()) {
            x = x * 10 + (ch - '0');
        }
        return flag ? -x : x;
    };

    const int MAX_N = 100000 + 5;
    const int P = 998244353;
    static int N, Q, A, a[MAX_N];
    static int qk[MAX_N], qp[MAX_N], qnext[MAX_N], qlast[MAX_N], qans[MAX_N];
    static bool is_prime[MAX_N];
    static int PC, prime[MAX_N], minp[MAX_N];
    static int inv[MAX_N << 4], bq[MAX_N], bc[MAX_N];
    N = read_int();
    Q = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
        A = A < a[i] ? a[i] : A;
    }
    for (int i = 1; i <= Q; i ++) {
        int k = read_int();
        int p = read_int();
        p = p > A ? A : p;
        qk[i] = k;
        qp[i] = p;
        qnext[i] = qlast[k];
        qlast[k] = i;
    }
    for (int i = 2; i <= A; i ++) {
        is_prime[i] = true;
    }
    for (int i = 2; i <= A; i ++) {
        if (is_prime[i]) {
            prime[++ PC] = i;
            minp[i] = i;
        }
        for (int j = 1, t; j <= PC && (t = i * prime[j]) <= A; j ++) {
            is_prime[t] = false;
            minp[t] = prime[j];
            if (i % prime[j] == 0) {
                break;
            }
        }
    }
    inv[1] = 1;
    for (int i = 2; i <= (N << 3 | N); i ++) {
        inv[i] = 1ll * (P - P / i) * inv[P % i] % P;
    }
    for (int i = 1; i <= A; i ++) {
        bq[i] = 1;
    }
    for (int i = 1; i <= A; i ++) {
        bc[i] = 1;
    }
    for (int i = 1; i <= N; i ++) {
        for (int t = a[i]; t > 1;) {
            int p = minp[t], q = 0;
            do {
                t /= p;
                q ++;
            } while (t % p == 0);
            int tmp = 1ll * inv[bq[p]] * (bq[p] + q) % P;
            bq[p] += q;
            for (int j = p; j <= A; j += j & -j) {
                bc[j] = 1ll * bc[j] * tmp % P;
            }
        }
        for (int k = qlast[i]; k; k = qnext[k]) {
            int p = qp[k], res = 1;
            for (int j = p; j >= 1; j -= j & -j) {
                res = 1ll * res * bc[j] % P;
            }
            qans[k] = res;
        }
    }
    for (int i = 1; i <= Q; i ++) {
        printf("%d\n", qans[i]);
    }
    return 0;
}