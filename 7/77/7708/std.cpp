#include <vector>
#include <cstdio>
#include <cstring>
#include <algorithm>

const int N = 2e5 + 30;
const int INF = 0x3f3f3f3f;

std::vector < int > s[N];

int n, m, x, y, sum;
int b[N];

struct SEGMENTTREE
{
    int l, r, lz, min;
}t[N << 2];

int read()
{
    int ss = 0; char ch = getchar();
    while (ch > '9' || ch < '0') ch = getchar();
    while (ch <= '9' && ch >= '0') ss = (ss << 3) + (ss << 1) + ch - '0', ch = getchar();
    return ss;
}

void build(int p, int l, int r)
{
    t[p].l = l, t[p].r = r, t[p].min = INF;
    if (l == r) return ;
    int mid = l + r >> 1;
    build (p << 1, l, mid), build(p << 1 | 1, mid + 1, r);
}

inline void spread(int p)
{
    t[p << 1].lz += t[p].lz, t[p << 1 | 1].lz += t[p].lz;
    t[p << 1].min += t[p].lz, t[p << 1 | 1].min += t[p].lz;
    t[p].lz = 0;
}

void insert(int p, int pos, int val)
{
    if (t[p].l == t[p].r) {t[p].min = std::min(t[p].min, val); return ; }
    if (t[p].lz) spread(p);
    int mid = t[p].l + t[p].r >> 1;
    if (pos <= mid) insert(p << 1, pos, val);
    else insert(p << 1 | 1, pos, val);
    t[p].min = std::min(t[p << 1].min, t[p << 1 | 1].min);
}

void change(int p, int l, int r, int s)
{
    if (t[p].l >= l && t[p].r <= r) {t[p].min += s, t[p].lz += s; return ;}
    if (t[p].lz) spread(p);
    int mid = t[p].l + t[p].r >> 1;
    if (l <= mid) change(p << 1, l, r, s);
    if (mid < r) change(p << 1 | 1, l, r, s);
    t[p].min = std::min(t[p << 1].min, t[p << 1 | 1].min);
}

int ask(int p, int l, int r)
{
    if (t[p].l >= l && t[p].r <= r) return t[p].min;
    if (t[p].lz) spread(p);
    int mid = t[p].l + t[p].r >> 1, tot = INF;
    if (l <= mid) tot = std::min(tot, ask(p << 1, l, r));
    if (mid < r) tot = std::min(tot, ask(p << 1 | 1, l, r));
    return tot;
}

int main(int argc, char* argv[])
{
    if (argc == 3) {
        freopen(argv[1], "r", stdin);
        freopen(argv[2], "wb", stdout);
    }
    n = read();
    for (int i = 1; i <= n; ++ i) b[i] = read(), sum += (b[i] == 0);
    m = read();
    for (int i = 1; i <= m; ++ i) x = read(), y = read(), s[x].push_back(y);
    build(1, 0, n); insert(1, 0, 0);
    for (int i = 1; i <= n; ++ i)
    {
        for (int j = 0; j < s[i].size(); ++ j) insert(1, s[i][j], ask(1, 0, s[i][j]));
        change(1, 0, i - 1, b[i] ? 1 : -1);
    }
    printf ("%d\n", ask(1, 0, n) + sum);
    return 0;
}