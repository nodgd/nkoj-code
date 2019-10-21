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

    struct Point {
        int x, y;
        Point(int x_ = 0, int y_ = 0 ) :x(x_), y(y_) {}
        void read() {
            x = read_int();
            y = read_int();
        }
        bool operator < (const Point &a) const {
            return x < a.x || (x == a.x && y < a.y);
        }
    };
    struct Rectangle {
        Point a, b;
        Rectangle() {}
        void read() {
            a.read();
            b.read();
            if (a.x > b.x) {
                swap(a.x, b.x);
            }
            if (a.y > b.y) {
                swap(a.y, b.y);
            }
        }
        Point get(int i) {
            if (i == 0) {
                return a;
            } else if (i == 1) {
                return Point(a.x, b.y);
            } else if (i == 2) {
                return Point(b.x, a.y);
            } else {
                return b;
            }
        }
    };
    struct SetNode {
        int i, l, r;
        SetNode(int i_, int l_, int r_) : i(i_), l(l_), r(r_) {}
        bool operator < (const SetNode &n) const {
            return l < n.l || (l == n.l && r < n.r);
        }
    };
    int T = read_int();
    while (T --) {
        const int MAX_N = 1000 + 5;
        static Point st, en;
        static int N;
        static Rectangle rec[MAX_N];
        st.read();
        en.read();
        N = read_int();
        for (int i = 1; i <= N; i ++) {
            rec[i].read();
        }
        map<Point, int> pid;
        function<void(const Point&)> add_point = [&] (const Point &p) {
            if (!pid.count(p)) {
                pid[p] = pid.size() + 1;
            }
        };
        add_point(st);
        add_point(en);
        for (int i = 1; i <= N; i ++) {
            for (int j = 0; j < 4; j ++) {
                add_point(rec[i].get(j));
            }
        }
        function<void(function<Point(Point)>)> create_graph = [&] (function<Point(Point)> trans) {
            static int ri[MAX_N];
            for (int i = 1; i <= N; i ++) {
                ri[i] = i;
            }
            sort(ri + 1, ri + 1 + N, [&] (int i, int j)) {
                return trans(rec[i].a).y < trans(rec[j].a).y;
            };
            set<SetNode> seg;
            for (int i = 1; i <= N; i ++) {
                int j = ri[i];
                
            }




        };
        create_graph([] (Point p) { return p; });
        create_graph([] (Point p) { return Point(p.x, -p.y); });
        create_graph([] (Point p) { return Point(p.y, p.x); });
        create_graph([] (Point p) { return Point(p.y, -p.x); });




    }





    return 0;
}