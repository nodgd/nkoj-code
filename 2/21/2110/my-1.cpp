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
    auto read_string = [&] (char* s) {
        char ch = read_char();
        while (!_R_read_eof && ch <= ' ') {
            ch = read_char();
        }
        if (_R_read_eof) {
            return;
        }
        while (ch > ' ') {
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
    
    const int MAX_N = 100 + 5;
    const int MAX_K = 500 + 5;
    int N, M;
    static char m[MAX_N][MAX_N];
    M = read_int();
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        read_string(m[i] + 1);
    }
    typedef vector<pair<int, int>> Points;
    auto bfs = [&] (int x0, int y0) {
        Points q;
        int qhead = 0;
        q.push_back(make_pair(x0, y0));
        m[x0][y0] = '2';
        const int dx[] = {-1, -1, -1, 0, 0, 1, 1, 1};
        const int dy[] = {-1, 0, 1, -1, 1, -1, 0, 1};
        while (qhead != q.size()) {
            auto a = q[qhead ++];
            for (int i = 0; i < 8; i ++) {
                auto b = make_pair(a.first + dx[i], a.second + dy[i]);
                if (1 <= b.first && b.first <= N && 1 <= b.second && b.second <= M && m[b.first][b.second] == '1') {
                    m[b.first][b.second] = '2';
                    q.push_back(b);
                }
            }
        }
        return q;
    };
    auto cmp = [&] (Points a, const Points &b) {
        if (a.size() != b.size()) {
            return false;
        }
        for (int ii = 0; ii < 2; ii ++) {
            for (int i = 0; i < 4; i ++) {
                sort(a.begin(), a.end());
                bool flag = true;
                for (int j = 1; j < a.size() && flag; j ++) {
                    if (a[j].first - a[0].first != b[j].first - b[0].first || 
                        a[j].second - a[0].second != b[j].second - b[0].second) {
                        flag = false;
                    }
                }
                if (flag) {
                    return true;
                }
                for (int j = 0; j < a.size(); j ++) {
                    int t = a[j].first;
                    a[j].first = a[j].second;
                    a[j].second = -t;
                }
            }
            for (int j = 0; j < a.size(); j ++) {
                swap(a[j].first, a[j].second);
            }
        }
        return false;
    };
    vector<Points> points_table;
    for (int i = 1; i <= N; i ++) {
        for (int j = 1, k; j <= M; j ++) {
            if (m[i][j] == '1') {
                auto c = bfs(i, j);
                int k;
                for (k = 0; k < points_table.size() && !cmp(c, points_table[k]); k ++);
                if (k == points_table.size()) {
                    sort(c.begin(), c.end());
                    points_table.push_back(c);
                }
                for (int l = 0; l < c.size(); l ++) {
                    m[c[l].first][c[l].second] = 'a' + k;
                }
            }
        }
    }
    for (int i = 1; i <= N; i ++) {
        printf("%s\n", m[i] + 1);
    }
    return 0;
}