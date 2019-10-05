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
    static int N, C, ans0, ans1;
    static pair<int, int> a[MAX_N];
    static int fath[MAX_N], size[MAX_N];
    N = read_int();
    C = read_int();
    for (int i = 1; i <= N; i ++) {
        int x = read_int();
        int y = read_int();
        a[i].first = x + y;
        a[i].second = x - y;
    }
    sort(a + 1, a + 1 + N);
    for (int i = 1; i <= N; i ++) {
        fath[i] = i;
        size[i] = 1;
    }
    ans0 = N;
    ans1 = 1;
    function<int(int)> get_fath = [&] (int i) {
        return fath[i] == i ? i : fath[i] = get_fath(fath[i]);
    };
    auto merge = [&] (int i, int j) {
        i = get_fath(i);
        j = get_fath(j);
        if (i != j) {
            fath[i] = j;
            size[j] += size[i];
            ans0 --;
            ans1 = ans1 < size[j] ? size[j] : ans1;
        }
    };
    set<pair<int, int>> s;
    for (int i = 1, j = 1; i <= N; i ++) {
        for (; j <= N && a[j].first < a[i].first - C; j ++) {
            s.erase(make_pair(a[j].second, j));
        }
        auto it = s.insert(make_pair(a[i].second, i)).first;
        if (++ it != s.end() && it->first <= a[i].second + C) {
            merge(i, it->second);
        }
        if (-- it != s.begin() && (-- it)->first >= a[i].second - C) {
            merge(i, it->second);
        }
    }
    printf("%d %d\n", ans0, ans1);
    return 0;
}