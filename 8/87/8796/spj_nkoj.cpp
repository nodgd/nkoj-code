// Author: HeRaNO
// Edit to adapte NKOJ: nodgd

#include <cstdio>
#include <cstdlib>
#include <algorithm>
#include <string>
#include <vector>

////////////////////////////////////////////////////////////////
enum JudgeResut {
    _wa = 0,
    _ok = 1,
};
void quitf(JudgeResut res, const char* rep, ...) {
    printf("%d\n", (int)res);
    exit(0);
}
void assertf(bool x) {
    if (!x) quitf(_wa, "Assert failed!");
}
struct MyTestlibIO {
    FILE *f;
    int readInt() {
        int x = 0;
        if (fscanf(f, "%d", &x) != 1) quitf(_wa, "Read int failed!");
        return x;
    }
    int readInt(int l, int r) {
        int x = 0;
        if (fscanf(f, "%d", &x) != 1) quitf(_wa, "Read int failed!");
        if (x < l || x > r) quitf(_wa, "Read int failed!");
        return x;
    }
    std::string readToken() {
        static char buf[1 << 20];
        if (fscanf(f, "%s", buf) != 1) quitf(_wa, "Read token failed!");
        return buf;
    }
} inf, ouf;
void registerNKOJChecker() {
    inf.f = fopen("input.txt", "r");
    ouf.f = fopen("output.txt", "r");
    if (!inf.f || !ouf.f) quitf(_wa, "File not found!");
}
////////////////////////////////////////////////////////////////

const int X = 1e5 + 5;

int c[X], x[X], y[X];
bool vis[X];
std::vector <std::pair<int, int> > h[X], v[X], vx[X];

inline int lowbit(int x) { return x & -x; }
inline void modify(int x, int v) { for (; x <= X; x += lowbit(x)) c[x] += v; return ; }
inline int query(int x) { int r = 0; for (; x; x -= lowbit(x)) r += c[x]; return r; }
inline int query(int l, int r) { return query(r) - query(l - 1); }

int main()
{
	registerNKOJChecker();
	int n = inf.readInt();
	for (int i = 1; i <= n; i++)
		x[i] = inf.readInt(), y[i] = inf.readInt();
	std::string pans = ouf.readToken();
	std::string jans = "DA";
	if (pans != jans)
		quitf(_wa, "Wrong answer");
	if (jans == "NE")
		quitf(_ok, "OK");
	for (int i = 1, p = n >> 1; i <= p; i++)
	{
		int A = ouf.readInt(1, n);
		int B = ouf.readInt(1, n);
		if (vis[A] || vis[B])
			quitf(_wa, "Endpoint appears twice or more.");
		vis[A] = vis[B] = true;
		if (x[A] == x[B])
		{
			v[x[A]].push_back({y[A], i});
			v[x[A]].push_back({y[B], i});
			vx[std::min(y[A], y[B])].push_back({x[A], 1});
			vx[std::max(y[A], y[B]) + 1].push_back({x[A], -1});
		}
		else if (y[A] == y[B])
		{
			h[y[A]].push_back({x[A], i});
			h[y[A]].push_back({x[B], i});
		}
		else
			quitf(_wa, "Line %d is neither horizontal nor vertical", i);
	}
	for (int x = 1; x <= 100000; x++)
		if (v[x].size())
		{
			sort(v[x].begin(), v[x].end());
			for (int i = 0; i < (int)v[x].size(); i += 2)
				if (v[x][i].second != v[x][i + 1].second)
					quitf(_wa, "Line %d and %d intersect.", v[x][i].second, v[x][i + 1].second);
		}
	for (int y = 1; y <= 100000; y++)
	{
		for (auto i : vx[y]) modify(i.first, i.second);
		if (h[y].size())
		{
			sort(h[y].begin(), h[y].end());
			for (int i = 0; i < (int)h[y].size(); i += 2)
			{
				if (h[y][i].second != h[y][i + 1].second)
					quitf(_wa, "Line %d and %d intersect.", h[y][i].second, h[y][i + 1].second);
				if (query(h[y][i].first, h[y][i + 1].first))
					quitf(_wa, "Line %d intersects with %d vertical line(s).", h[y][i].second, query(h[y][i].first, h[y][i + 1].first));
			}
		}
	}
	quitf(_ok, "OK");
	return 0;
}
