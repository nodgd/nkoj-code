#include <cstdio>
#include <cstdlib>
#include <algorithm>
#include <iostream>
#include <random>
#include <set>

using namespace std;

typedef long long LL;

namespace STD{
    const int N = 8e5 + 5;

    int n, m, k;
    struct Point
    {
        int x, y, c, id;
        inline bool operator <(const Point &w) const
        {
            return x == w.x ? (c == w.c ? y < w.y : c > w.c) : x < w.x;
        }
    }p[N];
    set<pair<int, int> > s;
    int res[N];
    struct Segment
    {
        int x, l, r;
        bool operator <(const Segment &w) const
        {
            return x < w.x;
        }
    }sg[N];
    struct Query
    {
        int x, y, d;
        bool operator <(const Query &w) const
        {
            return x < w.x;
        }
    }q[N];
    int xx[N], ss;
    int c[N];
    long long ans;

    inline void Add(int i, int d)
    {
        for(; i <= ss; i += i & -i) c[i] += d;
    }
    inline int Sum(int i)
    {
        int s = 0;
        for(; i; i &= i - 1) s += c[i];
        return s;
    }

    int main(int _n, int _x[], int _y[])
    {
        n = _n;
        for(int i = 0 + 1; i <= n * 1; i ++ ) p[i] = {_x[i], _y[i], 0, i};
        for(int i = n + 1; i <= n * 2; i ++ ) p[i] = {_x[i], _y[i], 1, i};
        sort(p + 1, p + n * 2 + 1);
        for(int i = n * 2; i >= 1; i -- )
            if(p[i].c == 1)
            {
                // printf("*%d %d\n", p[i].x, p[i].y);
                s.insert({p[i].y, i});
            }
            else
            {
                // printf("#%d %d\n", p[i].x, p[i].y);
                set<pair<int, int> >::iterator it = s.lower_bound({p[i].y + 1, 0});
                if(it == s.end()) return 0;
                int j = it->second;
                // printf("*%d %d\n", p[i].id, p[j].id);
                res[p[i].id] = p[j].id - n;
                sg[ ++ m] = /**/ {p[j].x, p[i].y + 1, p[j].y};
                sg[ ++ m] = /**/ {p[i].x, p[i].y + 1, p[j].y};
                q[ ++ k] = /**/ {p[i].x, p[j].y, -1};
                q[ ++ k] = /**/ {p[j].x - 1, p[j].y, 1};
                q[ ++ k] = /**/ {p[i].x, p[i].y, -1};
                q[ ++ k] = /**/ {p[j].x - 1, p[i].y, 1};
                xx[ ++ ss] = p[i].y, xx[ ++ ss] = p[i].y + 1, xx[ ++ ss] = p[j].y;
                s.erase(it);
            }
        
        sort(sg + 1, sg + m + 1);
        sort(q + 1, q + k + 1);
        sort(xx + 1, xx + ss + 1);
        ss = unique(xx + 1, xx + ss + 1) - xx - 1;
        for(int i = 1, j = 1; i <= k; i ++ )
        {
            while(j <= m && sg[j].x <= q[i].x)
            {
                sg[j].l = lower_bound(xx + 1, xx + ss + 1, sg[j].l) - xx;
                sg[j].r = lower_bound(xx + 1, xx + ss + 1, sg[j].r) - xx;
                Add(sg[j].l, 1), Add(sg[j].r, -1);
                j ++ ;
            }
            q[i].y = lower_bound(xx + 1, xx + ss + 1, q[i].y) - xx;
            ans += q[i].d * Sum(q[i].y);
        }

        if(ans) return 0;
        else return 1;
    }
}

const int N = 8e5 + 5;

int n, m, k;
int x[N], y[N];
int p[N], vis[N];
struct Segment
{
    int x, l, r;
    bool operator <(const Segment &w) const
    {
        return x < w.x;
    }
}sg[N];
struct Query
{
    int x, y, d;
    bool operator <(const Query &w) const
    {
        return x < w.x;
    }
}q[N];
int xx[N], ss;
int c[N];
long long ans;
struct Node
{
    LL p;
    int l, r;
    bool operator <(const Node &w) const
    {
        return p < w.p;
    }
}tx[N], ty[N];

inline void AC()
{
    printf("1\n");
    exit(0);
}
inline void WA()
{
    printf("0\n");
    exit(0);
}

inline int ReadYesNo()
{
    string s;
    cin >> s;
    if(s != "Yes" && s != "No") WA();
    return s == "Yes";
}

inline void PreCheck()
{
    for(int i = 1; i <= n; i ++ )
        if(scanf("%d", &p[i]) == 1)
        {
            int j = p[i];
            if(j < 1 || j > n || vis[j]) WA();
            vis[j] = 1;
            j += n;
            if(x[i] >= x[j] || y[i] >= y[j]) WA();

            sg[ ++ m] = /**/ {x[j], y[i] + 1, y[j]};
            sg[ ++ m] = /**/ {x[i], y[i] + 1, y[j]};
            q[ ++ k] = /**/ {x[i], y[j], -1};
            q[ ++ k] = /**/ {x[j] - 1, y[j], 1};
            q[ ++ k] = /**/ {x[i], y[i], -1};
            q[ ++ k] = /**/ {x[j] - 1, y[i], 1};
            xx[ ++ ss] = y[i], xx[ ++ ss] = y[i] + 1, xx[ ++ ss] = y[j];

            tx[i] = {(LL)x[i] << 30 | x[j], y[i], y[j]};
            ty[i] = {(LL)y[i] << 30 | y[j], x[i], x[j]};
        }
        else WA();
}

inline void Add(int i, int d)
{
    for(; i <= ss; i += i & -i) c[i] += d;
}
inline int Sum(int i)
{
    int s = 0;
    for(; i; i &= i - 1) s += c[i];
    return s;
}
inline void Check1()
{
    sort(sg + 1, sg + m + 1);
    sort(q + 1, q + k + 1);
    sort(xx + 1, xx + ss + 1);
    ss = unique(xx + 1, xx + ss + 1) - xx - 1;
    for(int i = 1, j = 1; i <= k; i ++ )
    {
        while(j <= m && sg[j].x <= q[i].x)
        {
            sg[j].l = lower_bound(xx + 1, xx + ss + 1, sg[j].l) - xx;
            sg[j].r = lower_bound(xx + 1, xx + ss + 1, sg[j].r) - xx;
            Add(sg[j].l, 1), Add(sg[j].r, -1);
            j ++ ;
        }
        q[i].y = lower_bound(xx + 1, xx + ss + 1, q[i].y) - xx;
        ans += q[i].d * Sum(q[i].y);
    }

    if(ans) WA();
}

typedef unsigned long long ULL;
// mt19937_64 mrand(2466998165);
inline ULL mrand() {
    ULL x = 0;
    x = x << 15 ^ rand();
    x = x << 15 ^ rand();
    x = x << 15 ^ rand();
    x = x << 15 ^ rand();
    x = x << 15 ^ rand();
    return x;
}
ULL s[N];
inline void Check2(Node t[])
{
    sort(t + 1, t + n + 1);
    for(int i = 1, j = 1; i <= n; i = j + 1)
    {
        while(j < n && t[j + 1].p == t[i].p) j ++ ;
        ss = 0;
        for(int k = i; k <= j; k ++ ) xx[ ++ ss] = t[k].l, xx[ ++ ss] = t[k].r;
        sort(xx + 1, xx + ss + 1);
        ss = unique(xx + 1, xx + ss + 1) - xx - 1;
        for(int k = 1; k <= ss + 1; k ++ ) s[k] = 0;
        for(int k = i; k <= j; k ++ )
        {
            ULL v = mrand();
            t[k].l = lower_bound(xx + 1, xx + ss + 1, t[k].l) - xx;
            t[k].r = lower_bound(xx + 1, xx + ss + 1, t[k].r) - xx;
            s[t[k].l] ^= v, s[t[k].r] ^= v;
        }
        for(int k = 1; k <= ss; k ++ ) s[k] ^= s[k - 1];
        for(int k = i; k <= j; k ++ )
        {
            if(s[t[k].l - 1] ^ s[t[k].r]) WA();
        }
    }
}

inline void Check()
{
    PreCheck();
    Check1();
    Check2(tx);
    Check2(ty);
}

inline void Read()
{
    freopen("input.txt", "r", stdin);
    scanf("%d", &n);
    for(int i = 1; i <= n * 2; i ++ ) scanf("%d%d", &x[i], &y[i]);
}
inline void Work()
{
    freopen("output.txt", "r", stdin);
    int out = ReadYesNo();
    if(out) Check();
    else if(STD::main(n, x, y)) WA();
    AC();
}

int main()
{
    Read(), Work();
    return 0;
}