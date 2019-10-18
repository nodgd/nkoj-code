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
        const int MAX_M = 400000 + 5;
        const int INF32 = 999999999;
        struct Point {
            int x, y, id;
        };
        struct Edge {
            int x, y, z;
        };
        static int N, X, E;
        static Point p[MAX_N];
        static Edge e[MAX_M];
        N = read_int();
        for (int i = 1; i <= N; i ++) {
            p[i].x = read_int();
            p[i].y = read_int();
            X = X < p[i].x ? p[i].x : X;
            X = X < p[i].y ? p[i].y : X;
            p[i].id = i;
        }
        auto create_edge = [&] () {
            static int c[MAX_N], xy[MAX_N];
            sort(p + 1, p + 1 + N, [&] (const Point &a, const Point &b) {
                int t = (a.x - a.y) - (b.x - b.y);
                return t ? t < 0 : a.y < b.y;
            });
            for (int i = 1; i <= X; i ++) {
                c[i] = 0;
            }
            for (int i = 1; i <= N; i ++) {
                xy[i] = p[i].x + p[i].y;
                int k = 0;
                for (int j = p[i].y; j >= 1; j -= j & -j) {
                    k = xy[k] < xy[c[j]] ? c[j] : k;
                }
                if (k) {
                    e[++ E].x = p[k].id;
                    e[E].y = p[i].id;
                    e[E].z = xy[i] - xy[k];
                }
                for (int j = p[i].y; j <= X; j += j & -j) {
                    c[j] = xy[c[j]] < xy[i] ? i : c[j];
                }
            }
        };
        create_edge();
        for (int i = 1; i <= N; i ++) {
            p[i].y = X + 1 - p[i].y;
        }
        create_edge();
        for (int i = 1; i <= N; i ++) {
            swap(p[i].x, p[i].y);
        }
        create_edge();
        for (int i = 1; i <= N; i ++) {
            p[i].y = X + 1 - p[i].y;
        }
        create_edge();
        auto kruscal = [&] () {
            static int fath[MAX_N];
            sort(e + 1, e + 1 + E, [&] (const Edge &a, const Edge &b) {
                return a.z < b.z;
            });
            function<int(int)> get_fath = [&] (int i) {
                return fath[i] == i ? i : fath[i] = get_fath(fath[i]);
            };
            for (int i = 1; i <= N; i ++) {
                fath[i] = i;
            }
            i64 ans = 0;
            for (int i = 1, cnt = 0; i <= E && cnt < N - 1; i ++) {
                int x = get_fath(e[i].x);
                int y = get_fath(e[i].y);
                if (x != y) {
                    cnt ++;
                    ans += e[i].z;
                    fath[x] = y;
                }
            }
            printf("%lld\n", ans);
        };
        kruscal();
        return 0;
    }