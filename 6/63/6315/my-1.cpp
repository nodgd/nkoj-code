#include <bits/stdc++.h>

int main()
{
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
    static char *_R_read_ptr = _R_read_buf;
    static char *_R_read_end = _R_read_buf;
    static bool _R_read_eof = false;
    static auto read_char = [&]() {
        if (_R_read_eof)
        {
            return '\0';
        }
        if (_R_read_ptr == _R_read_end)
        {
            _R_read_end = _R_read_buf + fread(_R_read_buf, 1, 1 << 20, stdin);
            _R_read_ptr = _R_read_buf;
        }
        if (_R_read_end == _R_read_buf)
        {
            _R_read_eof = true;
            return '\0';
        }
        return *_R_read_ptr++;
    };
    static auto read_eof = [&]() {
        char ch = read_char();
        while (!_R_read_end && ch <= ' ')
        {
            ch = read_char();
        }
        _R_read_ptr -= !_R_read_eof;
        return _R_read_eof;
    };
    static auto read_visible_char = [&]() {
        char ch = read_char();
        while (!_R_read_eof && ch <= ' ')
        {
            ch = read_char();
        }
        return ch;
    };
    static auto read_string = [&](char *s, bool accept_space = false) {
        char ch = read_char();
        while (!_R_read_eof && (ch < ' ' || (ch == ' ' && !accept_space)))
        {
            ch = read_char();
        }
        if (_R_read_eof)
        {
            return;
        }
        while (ch > ' ' || (accept_space && ch == ' '))
        {
            *s++ = ch;
            ch = read_char();
        }
        *s = 0;
    };
    static auto read_int = [&]() {
        int x = 0;
        bool flag = false;
        char ch = read_char();
        while (!_R_read_eof && ch != '-' && (ch < '0' || ch > '9'))
        {
            ch = read_char();
        }
        if (_R_read_eof)
        {
            return 0;
        }
        if (ch == '-')
        {
            flag = true;
            ch = read_char();
        }
        for (x = 0; ch >= '0' && ch <= '9'; ch = read_char())
        {
            x = x * 10 + (ch - '0');
        }
        return flag ? -x : x;
    };
    static auto read_int64 = [&]() {
        i64 x = 0;
        bool flag = false;
        char ch = read_char();
        while (!_R_read_eof && ch != '-' && (ch < '0' || ch > '9'))
        {
            ch = read_char();
        }
        if (_R_read_eof)
        {
            return 0ll;
        }
        if (ch == '-')
        {
            flag = true;
            ch = read_char();
        }
        for (x = 0; ch >= '0' && ch <= '9'; ch = read_char())
        {
            x = x * 10 + (ch - '0');
        }
        return flag ? -x : x;
    };

    const int MAX_N = 100000 + 5;
    const int MAX_M = 400000 + 5;
    const i64 INF64 = 1000111000222333222ll;
    static int N, M;
    static int S, T, U, V;
    static int ey[MAX_M], ez[MAX_M], enext[MAX_M], elast[MAX_N];
    static i64 dis[4][MAX_N], f[MAX_N][2], ans;
    static int r[MAX_N];
    static bool ok[MAX_N];
    N = read_int();
    M = read_int();
    S = read_int();
    T = read_int();
    U = read_int();
    V = read_int();
    for (int i = 1, j = 1; i <= M; i++)
    {
        int x = read_int();
        int y = read_int();
        int z = read_int();
        ey[j] = y;
        ez[j] = z;
        enext[j] = elast[x];
        elast[x] = j++;
        ey[j] = x;
        ez[j] = z;
        enext[j] = elast[y];
        elast[y] = j++;
    }
    auto dijkstra = [&](int st, i64 d[]) {
        for (int i = 1; i <= N; i++)
        {
            d[i] = INF64;
        }
        priority_queue<pair<i64, int>> pq;
        pq.push(make_pair(0, st));
        d[st] = 0;
        while (pq.size())
        {
            auto tmp = pq.top();
            pq.pop();
            if (d[tmp.second] != -tmp.first)
            {
                continue;
            }
            int u = tmp.second;
            for (int j = elast[u]; j; j = enext[j])
            {
                int v = ey[j];
                if (d[v] > d[u] + ez[j])
                {
                    d[v] = d[u] + ez[j];
                    pq.push(make_pair(-d[v], v));
                }
            }
        }
    };
    dijkstra(S, dis[0]);
    dijkstra(T, dis[1]);
    dijkstra(U, dis[2]);
    dijkstra(V, dis[3]);
    for (int i = 1; i <= N; i++)
    {
        r[i] = i;
        ok[i] = dis[0][i] + dis[1][i] == dis[0][T];
        f[i][0] = dis[2][i];
        f[i][1] = dis[3][i];
    }
    sort(r + 1, r + 1 + N, [&](int i, int j) {
        return dis[0][i] < dis[0][j];
    });
    ans = dis[2][V];
    for (int i = 1; i <= N; i++)
    {
        int u = r[i];
        if (!ok[u])
        {
            continue;
        }
        ans = min(ans, f[u][0] + dis[3][u]);
        ans = min(ans, f[u][1] + dis[2][u]);
        for (int j = elast[u]; j; j = enext[j])
        {
            int v = ey[j];
            if (ok[v])
            {
                f[v][0] = min(f[v][0], f[u][0]);
                f[v][1] = min(f[v][1], f[u][1]);
            }
        }
    }
    printf("%lld\n", ans);
    return 0;
}