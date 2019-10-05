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

    const int MAX_N = 100 + 5;
    const int MAX_M = 50000 + 5;
    const int P = 100000007;
    const int INF32 = 999999999;
    static int N, M;
    static int f[2][MAX_M], g[2][MAX_M];
    static int fb[MAX_M], gb[MAX_M];
    N = read_int();
    M = read_int();
    for (int j = 0; j <= M; j ++) {
        f[0][j] = -INF32;
    }
    f[0][0] = 0;
    g[0][0] = 1;
    for (int i = 1; i <= N; i ++) {
        int a = read_int();
        int b = read_int();
        int c = read_int();
        for (int j0 = 0; j0 < a; j0 ++) {
            int m = (M - j0) / a;
            deque<int> q;
            int qcg = 0, qsg = 0;
            auto push_back = [&] (int k) {
                while (q.size() && fb[q.back()] < fb[k]) {
                    if (fb[q.front()] == fb[q.back()]) {
                        qsg -= gb[q.back()];
                        qsg += qsg < 0 ? P : 0;
                        qcg --;
                    }
                    q.pop_back();
                }
                q.push_back(k);
                if (q.size() == 1) {
                    qsg = gb[k];
                    qcg = 1;
                } else if (fb[k] == fb[q.front()]) {
                    qsg += gb[k];
                    qsg -= qsg >= P ? P : 0;
                    qcg ++;
                }
            };
            auto pop_front = [&] (int k) {
                while (q.size() && q.front() < k) {
                    qsg -= gb[q.front()];
                    qsg += qsg < 0 ? P : 0;
                    qcg --;
                    q.pop_front();
                }
                if (qcg == 0 && q.size()) {
                    int tmp = fb[q.front()];
                    for (int kk: q) {
                        if (fb[kk] == tmp) {
                            qsg += gb[kk];
                            qsg -= qsg >= P ? P : 0;
                            qcg ++;
                        } else {
                            break;
                        }
                    }
                }
            };
            for (int k = 0; k <= m; k ++) {
                fb[k] = f[i & 1 ^ 1][j0 + k * a] - k * c;
                gb[k] = g[i & 1 ^ 1][j0 + k * a];
                push_back(k);
                pop_front(k - b);
                f[i & 1][j0 + k * a] = fb[q.front()] + k * c;
                g[i & 1][j0 + k * a] = qsg;
            }
        }
    }
    int ans_f = -INF32, ans_g = 0;
    for (int j = 0; j <= M; j ++) {
        if (ans_f < f[N & 1][j]) {
            ans_f = f[N & 1][j];
            ans_g = g[N & 1][j];
        } else if (ans_f == f[N & 1][j]) {
            ans_g += g[N & 1][j];
            ans_g -= ans_g >= P ? P : 0;
        }
    }
    printf("%d\n%d\n", ans_f, ans_g);
    return 0;
}