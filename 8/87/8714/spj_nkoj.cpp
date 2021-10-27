#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>
#include <vector>
#include <set>

////////////////////////////////////////////////////////////////
enum JudgeResut {
    _wa = 0,
    _ok = 1,
};
void quitf(JudgeResut res, const char* rep) {
    printf("%d\n", (int)res);
    exit(0);
}
void assertf(bool x) {
    if (!x) quitf(_wa, "Assert failed!");
}
struct MyTestlibIO {
    FILE *f;
    int readInt() {
        int x;
        if (fscanf(f, "%d", &x) != 1) quitf(_wa, "Read int failed!");
        return x;
    }
} inf, ouf;
void registerNKOJChecker() {
    inf.f = fopen("input.txt", "r");
    ouf.f = fopen("output.txt", "r");
    if (!inf.f || !ouf.f) quitf(_wa, "File not found!");
}
////////////////////////////////////////////////////////////////

inline void Exit (int x)
{
	if (x == 1) quitf(_wa,"Wrong answer!");
	if (x == 2) quitf(_wa,"Illegal output!");
}
inline void Test1 (void)
{
	int n = inf.readInt();
	int a[200000 + 10] = {0}, b[200000 + 10] = {0};
	for (int i = 1; i <= n; ++i) a[i] = ouf.readInt();
	for (int i = 1; i <= n; ++i) b[i] = a[i];
	std::sort(b + 1, b + n + 1);
	for (int i = 1; i <= n; ++i) if (b[i] != i) Exit(2);
	for (int i = n; i >= 2; --i) (a[i] += n - a[i-1]) %= n;
	std::sort(a + 2, a + n + 1);
	for (int i = 2; i <= n; ++i) if (a[i] != i - 1) Exit(1);
	quitf(_ok,"The answer is correct!");
}
inline void Test2 (void)
{
	int n = inf.readInt();
	int a[200000 + 10] = {0}, b[200000 + 10] = {0};
	for (int i = 1; i <= n; ++i) a[i] = ouf.readInt();
	for (int i = 1; i <= n; ++i) b[i] = a[i];
	std::sort(b + 1, b + n + 1);
	for (int i = 1; i <= n; ++i) if (b[i] != i) Exit(2);
	for (int i = 1; i <= n; ++i) (a[i] += a[i-1]) %= (n + 1);
	std::sort(a + 1, a + n + 1);
	for (int i = 1; i <= n; ++i) if (a[i] != i) Exit(1);
	quitf(_ok,"The answer is correct!");
}
inline void Test3 (void)
{
	int n = inf.readInt();
	int a[100 + 10] = {0}, b[100 + 10] = {0};
	for (int i = 1; i <= n; ++i) a[i] = inf.readInt();
	for (int i = 1; i <= n; ++i) assertf(a[i] % n == 0);
	for (int i = 1; i <= n; ++i) assertf(1 <= a[i] / n and a[i] / n <= 32768);
	for (int i = 1; i <= n; ++i) b[i] = ouf.readInt();
	for (int i = 1; i <= n; ++i) if (b[i] % n == 0) Exit(2);
	for (int i = 1; i <= n; ++i) if (b[i] < 1 or b[i] > 1000000000) Exit(2);
	long long suma2 = 0, sumb2 = 0;
	for (int i = 1; i <= n; ++i) suma2 += 1LL * a[i] * a[i];
	for (int i = 1; i <= n; ++i) sumb2 += 1LL * b[i] * b[i];
	if (suma2 != sumb2) Exit(1);
	quitf(_ok,"The answer is correct!");
}
inline void Test4 (void)
{
	int n = inf.readInt();
	int a[100 + 10] = {0}, b[100 + 10] = {0};
	for (int i = 1; i <= n; ++i) a[i] = inf.readInt();
	for (int i = 1; i <= n; ++i) assertf(a[i] % n == 0);
	for (int i = 1; i <= n; ++i) assertf(1 <= a[i] / n and a[i] / n <= 20);
	for (int i = 1; i <= n; ++i) b[i] = ouf.readInt();
	for (int i = 1; i <= n; ++i) if (b[i] % n == 0) Exit(2);
	for (int i = 1; i <= n; ++i) if (b[i] < 1 or b[i] > 1000000000) Exit(2);
	long long suma2 = 0, sumb2 = 0;
	for (int i = 1; i <= n; ++i) suma2 += 1LL * a[i] * a[i];
	for (int i = 1; i <= n; ++i) sumb2 += 1LL * b[i] * b[i];
	if (suma2 != sumb2) Exit(1);
	quitf(_ok,"The answer is correct!");
}
inline void Test5 (void)
{
	int n = inf.readInt();
	int a[100 + 10] = {0}, b[100 + 10] = {0};
	for (int i = 1; i <= n; ++i) a[i] = inf.readInt();
	for (int i = 2; i <= n; ++i) assertf(1 <= a[i] and a[i] < i);
	for (int i = 1; i <= n; ++i) b[i] = ouf.readInt();
	for (int i = 1; i <= n; ++i) if (b[i] <= b[i-1]) Exit(2);
	for (int i = 2; i <= n; ++i)
	{
		for (int j = 1; j <= i; ++j) if (b[i] % b[j] == 0) a[i]--;
		if (a[i] != 0) Exit(1);
	}
	quitf(_ok,"The answer is correct!");
}
inline void Test6 (void)
{
	int n = inf.readInt(), m = inf.readInt();
	std::vector<int> G[200];
	for (int i = 1; i <= n; ++i)
	{
		int k = ouf.readInt();
		for (int x; k--; ) x = ouf.readInt(), G[i].push_back(x), G[0].push_back(x); 
	}
	std::sort(G[0].begin(), G[0].end());
	if ((int)G[0].size() != m) Exit(2);
	for (int i = 1; i <= m; ++i) if (G[0][i-1] != i) Exit(2);
	for (int i = 1; i < n; ++i) for (int j = i + 1; j <= n; ++j)
	{
		bool flag = false;
		for (int x : G[i]) for (int y : G[j]) if (std::abs(x - y) == 1) flag = true;
		if (!flag) Exit(1);
	}
	quitf(_ok,"The answer is correct!");
}
inline void Test7 (void)
{
	int n = inf.readInt(), m = inf.readInt();
	std::vector<int> G[200];
	for (int i = 1; i <= n; ++i)
	{
		int k = ouf.readInt();
		for (int x; k--; ) x = ouf.readInt(), G[i].push_back(x), G[0].push_back(x); 
	}
	std::sort(G[0].begin(), G[0].end());
	if ((int)G[0].size() != m) Exit(2);
	for (int i = 1; i <= m; ++i) if (G[0][i-1] != i) Exit(2);
	for (int i = 1; i < n; ++i) for (int j = i + 1; j <= n; ++j)
	{
		bool flag = false;
		for (int x : G[i]) for (int y : G[j]) if (std::abs(x - y) == 1) flag = true;
		if (!flag) Exit(1);
	}
	quitf(_ok,"The answer is correct!");
}
int a[2000][2000] = {0}, b[2000][2000] = {0};
inline void Test8 (void)
{
	int n = inf.readInt(), m = inf.readInt(), k = inf.readInt();
	for (int i = 1; i <= n; ++i) for (int j = 1; j <= m; ++j) a[i][j] = ouf.readInt();
	for (int i = 1; i <= n; ++i) for (int j = 1; j <= m; ++j) if (a[i][j] < 1 or a[i][j] > k) Exit(2);
	for (int i = 1; i <= n; ++i) for (int j = 1; j <= m; ++j) b[i][j] = a[i][j];
	for (int i = 1; i <= n; ++i)
	{
		std::sort(b[i] + 1, b[i] + m + 1);
		for (int j = 2; j <= m; ++j) if (b[i][j] != b[i][j-1] + 1) Exit(2);
	}
	for (int i = 1; i <= n; ++i) for (int j = 1; j <= m; ++j) b[j][i] = a[i][j];
	for (int j = 1; j <= m; ++j)
	{
		std::sort(b[j] + 1, b[j] + n + 1);
		for (int i = 2; i <= n; ++i) if (b[j][i] != b[j][i-1] + 1) Exit(2);
	}
	quitf(_ok,"The answer is correct!");
}
inline void Test9 (void)
{
	int n = inf.readInt(), m = inf.readInt(), k = inf.readInt();
	for (int i = 1; i <= n; ++i) for (int j = 1; j <= m; ++j) a[i][j] = ouf.readInt();
	for (int i = 1; i <= n; ++i) for (int j = 1; j <= m; ++j) if (a[i][j] < 1 or a[i][j] > k) Exit(2);
	for (int i = 1; i <= n; ++i) for (int j = 1; j <= m; ++j) b[i][j] = a[i][j];
	for (int i = 1; i <= n; ++i)
	{
		std::sort(b[i] + 1, b[i] + m + 1);
		for (int j = 2; j <= m; ++j) if (b[i][j] != b[i][j-1] + 1) Exit(2);
	}
	for (int i = 1; i <= n; ++i) for (int j = 1; j <= m; ++j) b[j][i] = a[i][j];
	for (int j = 1; j <= m; ++j)
	{
		std::sort(b[j] + 1, b[j] + n + 1);
		for (int i = 2; i <= n; ++i) if (b[j][i] != b[j][i-1] + 1) Exit(2);
	}
	quitf(_ok,"The answer is correct!");
}
inline void Test10 (void)
{
	int n = inf.readInt(), m = inf.readInt();
	std::set<std::set<int>> p,q; int a[600][600] = {0}; bool vis[200000] = {false};
	for (int i = 1; i <= n; ++i) for (int j = 1; j <= n; ++j) a[i][j] = ouf.readInt();
	for (int i = 1; i <= n; ++i) for (int j = 1; j <= n; ++j) if (a[i][j] < 1 or a[i][j] > m) Exit(2);
	for (int i = 1; i <= n; ++i) for (int j = 1; j <= n; ++j) vis[a[i][j]] = true;
	for (int i = 1; i <= m; ++i) if (!vis[i]) Exit(2);
	for (int i = 1; i <= n; ++i)
	{
		std::set<int> s;
		for (int j = 1; j <= n; ++j) s.insert(a[i][j]);
		p.insert(s);
	}
	for (int j = 1; j <= n; ++j)
	{
		std::set<int> s;
		for (int i = 1; i <= n; ++i) s.insert(a[i][j]);
		q.insert(s);
	}
	if (p != q) Exit(1);
	quitf(_ok,"The answer is correct!");
}
signed main()
{
	registerNKOJChecker();	
	int Testcase = inf.readInt();
	if (Testcase == 1) Test1();
	if (Testcase == 2) Test2();
	if (Testcase == 3) Test3();
	if (Testcase == 4) Test4();
	if (Testcase == 5) Test5();
	if (Testcase == 6) Test6();
	if (Testcase == 7) Test7();
	if (Testcase == 8) Test8();
	if (Testcase == 9) Test9();
	if (Testcase == 10) Test10();
	return 0;
}
