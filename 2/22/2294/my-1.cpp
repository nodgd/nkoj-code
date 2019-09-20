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

    const int MAX_C = 100000 + 5;
    int N, C, F;
    static pair<int, int> a[MAX_C];
    static i64 sl[MAX_C], sr[MAX_C];
    N = read_int();
    C = read_int();
    F = read_int();
    for (int i = 1; i <= C; i ++) {
        a[i].first = read_int();
        a[i].second = read_int();
    }
    sort(a + 1, a + 1 + C);
    i64 s = 0;
    priority_queue<int> pq;
    for (int i = 1; i <= N >> 1; i ++) {
        s += a[i].second;
        pq.push(a[i].second);
    }
    for (int i = (N >> 1) + 1; i <= C - (N >> 1); i ++) {
        sl[i] = s;
        if (a[i].second < pq.top()) {
            s = s - pq.top() + a[i].second;
            pq.pop();
            pq.push(a[i].second);
        }
    }
    while (!pq.empty()) {
        pq.pop();
    }
    s = 0;
    for (int i = C; i >= C - (N >> 1) + 1; i --) {
        s += a[i].second;
        pq.push(a[i].second);
    }
    int ans = -1;
    for (int i = C - (N >> 1); i >= (N >> 1) + 1; i --) {
        sr[i] = s;
        if (sl[i] + sr[i] + a[i].second <= F) {
            ans = a[i].first;
            break;
        }
        if (a[i].second < pq.top()) {
            s = s - pq.top() + a[i].second;
            pq.pop();
            pq.push(a[i].second);
        }
    }
    printf("%d\n", ans);
    return 0;
}