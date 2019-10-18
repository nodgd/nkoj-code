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

    const int MAX_N = 50000 + 5;
    const int MAX_LG = 17;
    static int N, M, LG;
    static int ey[MAX_N << 1], ez[MAX_N << 1], enext[MAX_N << 1], elast[MAX_N];
    static int du[MAX_N], top[MAX_N], depth[MAX_N], f[MAX_N][MAX_LG];
    static i64 dis[MAX_N];
    static int ok[MAX_N], okv, a[MAX_N];
    N = read_int();
    for (int i = 1, j = 1; i < N; i ++) {
        int x = read_int();
        int y = read_int();
        du[x] ++;
        du[y] ++;
        int z = read_int();
        ey[j] = y;
        ez[j] = z;
        enext[j] = elast[x];
        elast[x] = j ++;
        ey[j] = x;
        ez[j] = z;
        enext[j] = elast[y];
        elast[y] = j ++;
    }
    function<void(int, int, int, int)> dfs = [&] (int u, int fa, int dfa, int top_) {
        depth[u] = depth[fa] + 1;
        dis[u] = dis[fa] + dfa;
        f[u][0] = fa;
        top[u] = top_;
        for (int j = 1; ; j ++) {
            f[u][j] = f[f[u][j - 1]][j - 1];
            if (!f[u][j]) {
                LG = LG < j - 1 ? j - 1 : LG;
                break;
            }
        }
        for (int j = elast[u]; j; j = enext[j]) {
            int v = ey[j];
            if (v != fa) {
                dfs(v, u, ez[j], u == 1 ? v : top_);
            }
        }
    };
    dfs(1, 0, 0, 0);
    M = read_int();
    for (int i = 1; i <= M; i ++) {
        a[i] = read_int();
    }
    if (M < du[1]) {
        printf("-1\n");
        return 0;
    }
    sort(a + 1, a + 1 + M, [&] (int x, int y) {
        return dis[x] > dis[y];
    });
    i64 l = 0, r = 0;
    for (int i = 1; i <= M; i ++) {
        r = r < dis[a[i]] ? dis[a[i]] : r;
    }
    for (int j = elast[1]; j; j = enext[j]) {
        l = l < ez[j] ? ez[j] : l;
    }
    r += l;
    l = 0;
    while (l < r) {
        auto check = [&] (i64 T){
            ++ okv;
            for (int i = 1; i <= M; i ++) {
                int u = a[i];
                if (dis[u] >= T) {
                    i64 t = T;
                    for (int j = LG; j >= 0; j --) {
                        int v = f[u][j];
                        if (depth[v] >= 2 && dis[u] - dis[v] <= t) {
                            t -= dis[u] - dis[v];
                            u = v;
                        }
                    }
                    ok[u] = okv;
                }
            }
            function<void(int)> check_dfs = [&] (int u) {
                if (ok[u] == okv) {
                    return;
                }
                int ok_son = du[u] != 1;
                for (int j = elast[u]; j; j = enext[j]) {
                    int v = ey[j];
                    if (v != f[u][0]) {
                        check_dfs(v);
                        ok_son &= ok[v] == okv;
                    }
                }
                if (ok_son) {
                    ok[u] = okv;
                }
            };
            for (int j = elast[1]; j; j = enext[j]) {
                int v = ey[j];
                check_dfs(v);
            }
            vector<pair<i64, i64>> r;
            vector<i64> s;
            for (int i = 1; i <= M; i ++) {
                int u = a[i];
                if (dis[u] < T) {
                    if (ok[top[u]] != okv) {
                        ok[top[u]] = okv;
                        r.push_back(make_pair(dis[top[u]], T - dis[u]));
                    } else {
                        s.push_back(T - dis[u]);
                    }
                }
            }
            sort(r.begin(), r.end());
            priority_queue<i64> pq;
            for (int i = 0, j = 0; i < s.size(); i ++) {
                for (; j < r.size() && r[j].first <= s[i]; j ++) {
                    pq.push(r[j].second);
                }
                if (pq.size() && pq.top() > s[i]) {
                    s[i] = pq.top();
                    pq.pop();
                }
            }
            sort(s.begin(), s.end());
            vector<i64> t;
            for (int j = elast[1]; j; j = enext[j]) {
                int v = ey[j];
                if (ok[v] != okv) {
                    t.push_back(ez[j]);
                }
            }
            sort(t.begin(), t.end());
            for (int i = 0, j = 0; i < t.size(); i ++, j ++) {
                for (; j < s.size() && s[j] < t[i]; j ++);
                if (j == s.size()) {
                    return false;
                }
            }
            return true;
        };
        i64 mid = l + r >> 1;
        if (check(mid)) {
            r = mid;
        } else {
            l = mid + 1;
        }
    }
    printf("%lld\n", l);
    return 0;
}