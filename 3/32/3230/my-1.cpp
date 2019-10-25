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

    static char _R_read_buf[1ull << 20];
    static char* _R_read_ptr = _R_read_buf;
    static char* _R_read_end = _R_read_buf;
    static bool _R_read_eof = false;
    static auto read_char = [&] () {
        if (_R_read_eof) {
            return '\0';
        }
        if (_R_read_ptr == _R_read_end) {
            _R_read_end = _R_read_buf + fread(_R_read_buf, 1, 1ull << 20, stdin);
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

    typedef pair<int, int> Pii;
    const int MAX_N = 100000 + 5;
    static int N, Q, M;
    static Pii a[MAX_N];
    static Pii q[MAX_N];
    static char ans[MAX_N];
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i].first = read_int();
        a[i].second = read_int();
        if (a[i].first < a[i].second) {
            a[i].first = a[i].second;
        }
    }
    sort(a + 1, a + 1 + N);
    Q = read_int();
    for (int i = 1; i <= Q; i ++) {
        q[i].first = read_int();
        q[i].second = i;
    }
    sort(q + 1, q + 1 + Q);
    M = q[Q].first;
    register int k = 1;
    for (; k <= Q && q[k].first == 0; k ++) {
        ans[q[k].second] = '0';
    }
    register u64 S = 0, T = 0;
    for (register int i = 1, j = 1; i <= M;) {
        //0
        for (; j <= N && a[j].first <= i; j ++) {
            T |= 1ull << a[j].second - 1;
        }
        register bool win = ~S & T;
        S = S << 1 | win;
        for (; k <= Q && q[k].first == i; k ++) {
            ans[q[k].second] = '0' + win;
        }
        i ++;
        //1
        for (; j <= N && a[j].first <= i; j ++) {
            T |= 1ull << a[j].second - 1;
        }
        win = ~S & T;
        S = S << 1 | win;
        for (; k <= Q && q[k].first == i; k ++) {
            ans[q[k].second] = '0' + win;
        }
        i ++;
        //2
        for (; j <= N && a[j].first <= i; j ++) {
            T |= 1ull << a[j].second - 1;
        }
        win = ~S & T;
        S = S << 1 | win;
        for (; k <= Q && q[k].first == i; k ++) {
            ans[q[k].second] = '0' + win;
        }
        i ++;
        //3
        for (; j <= N && a[j].first <= i; j ++) {
            T |= 1ull << a[j].second - 1;
        }
        win = ~S & T;
        S = S << 1 | win;
        for (; k <= Q && q[k].first == i; k ++) {
            ans[q[k].second] = '0' + win;
        }
        i ++;
        //4
        for (; j <= N && a[j].first <= i; j ++) {
            T |= 1ull << a[j].second - 1;
        }
        win = ~S & T;
        S = S << 1 | win;
        for (; k <= Q && q[k].first == i; k ++) {
            ans[q[k].second] = '0' + win;
        }
        i ++;
        //5
        for (; j <= N && a[j].first <= i; j ++) {
            T |= 1ull << a[j].second - 1;
        }
        win = ~S & T;
        S = S << 1 | win;
        for (; k <= Q && q[k].first == i; k ++) {
            ans[q[k].second] = '0' + win;
        }
        i ++;
        //6
        for (; j <= N && a[j].first <= i; j ++) {
            T |= 1ull << a[j].second - 1;
        }
        win = ~S & T;
        S = S << 1 | win;
        for (; k <= Q && q[k].first == i; k ++) {
            ans[q[k].second] = '0' + win;
        }
        i ++;
        //7
        for (; j <= N && a[j].first <= i; j ++) {
            T |= 1ull << a[j].second - 1;
        }
        win = ~S & T;
        S = S << 1 | win;
        for (; k <= Q && q[k].first == i; k ++) {
            ans[q[k].second] = '0' + win;
        }
        i ++;
    }
    printf("%s\n", ans + 1);
    // printf("clock = %d\n", clock());
    return 0;
}