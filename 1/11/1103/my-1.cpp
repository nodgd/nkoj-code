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

    const int MAX_N = 1000 + 5;
    const int MAX_M = 100000 + 5;
    const i64 INF64 = 999999999999999999ll;
    int N, M, S;
    struct Edge {
        int y, z, next;
    };
    static Edge e[MAX_M];
    static int elast[MAX_N];
    N = read_int();
    M = read_int();
    S = read_int();
    for (int i = 1; i <= M; i ++) {
        int x = read_int();
        e[i].y = read_int();
        e[i].z = read_int();
        e[i].next = elast[x];
        elast[x] = i;
    }
    auto spfa = [&] () {
        static i64 dis[MAX_N];
        static int qtim[MAX_N];
        static bool inq[MAX_N];
        bool flag = false;
        auto cmp = [&] (int x, int y) {
            return dis[x] > dis[y];
        };
        priority_queue<int, vector<int>, decltype(cmp)> q(cmp);
        for (int i = 1; i <= N; i ++) {
            dis[i] = INF64;
        }
        dis[S] = 0;
        inq[S] = true;
        q.push(S);
        while (!q.empty()) {
            int u = q.top();
            q.pop();
            inq[u] = false;
            for (int j = elast[u]; j; j = e[j].next) {
                int v = e[j].y, w = e[j].z;
                if (dis[v] > dis[u] + w) {
                    dis[v] = dis[u] + w;
                    if (!inq[v]) {
                        if (++ qtim[v] >= N) {
                            flag = true;
                            break;
                        }
                        inq[v] = true;
                        q.push(v);
                    }
                }
            }
            if (flag) {
                break;
            }
        }
        if (flag) {
            printf("-1\n");
        } else {
            for (int i = 1; i <= N; i ++) {
                if (dis[i] == INF64) {
                    printf("NoPath\n");
                } else {
                    printf("%d\n", dis[i]);
                }
            }
        }
    };
    spfa();
    return 0;
}