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
    char* _R_read_ptr = _R_read_buf;
    char* _R_read_end = _R_read_buf;
    bool _R_read_eof = false;
    auto read_char = [&] () {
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
    auto read_eof = [&] () {
        char ch = read_char();
        while (!_R_read_end && ch <= ' ') {
            ch = read_char();
        }
        _R_read_ptr -= !_R_read_eof;
        return _R_read_eof;
    };
    auto read_visible_char = [&] () {
        char ch = read_char();
        while (!_R_read_eof && ch <= ' ') {
            ch = read_char();
        }
        return ch;
    };
    auto read_string = [&] (char* s, bool accept_space = false) {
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
    auto read_int = [&] () {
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
    auto read_int64 = [&] () {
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
    static int N, A, K;
    static int a[MAX_N];
    static i64 ans;
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = a[i - 1] ^ read_int();
        A = A < a[i] ? a[i] : A;
    }
    for (K = 1; 1 << K <= A; K ++);
    struct TrieNode {
        TrieNode* son[2];
    };
    sort(a, a + 1 + N);
    ans = 0;
    function<TrieNode*(int, int, int, int, int)> solve = [&] (int l, int r, int L, int R, int k) {
        if (l > r) {
            return (TrieNode*)NULL;
        } else if (k == -1) {
            TrieNode* tr = new TrieNode();
            tr->son[0] = NULL;
            tr->son[1] = NULL;
            return tr;
        }
        int M = L | 1 << k;
        int m = lower_bound(a + l, a + 1 + r, M) - a;
        TrieNode* tr0 = solve(l, m - 1, L, M, k - 1);
        TrieNode* tr1 = solve(m, r, M, R, k - 1);
        if (tr0 && tr1) {
            int res = 0x7fffffff;
            for (int i = m; i <= r; i ++) {
                int x = a[i], t = 1 << k;
                TrieNode* p = tr0;
                for (int j = k - 1; j >= 0; j --) {
                    int c = x >> j & 1;
                    if (p->son[c]) {
                        p = p->son[c];
                    } else {
                        t += 1 << j;
                        p = p->son[!c];
                    }
                }
                res = res > t ? t : res;
            }
            ans += res;
        }
        TrieNode *tr = new TrieNode();
        tr->son[0] = tr0;
        tr->son[1] = tr1;
        return tr;
    };
    solve(0, N, 0, 1 << K, K - 1);
    printf("%lld\n", ans);
    return 0;
}