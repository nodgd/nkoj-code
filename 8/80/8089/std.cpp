#include<cstdio>
#include<cstring>
#include<algorithm>
#include<ctime>
using namespace std;
#define N 50010
int last[N], nxt[N * 4], to[N * 4], len = 1;
int last1[N], nxt1[N * 2], to1[N * 2], len1 = 0;
int vi[N], st[N], bz[N], pd[N], o[N], tot = 0, si[N];
struct {
	int o, k, x, y;
}s[N * 20];
void add(int x, int y)
{
	to[++len] = y;
	nxt[len] = last[x];
	last[x] = len;
}
void add1(int x, int y) {
	to1[++len1] = y;
	nxt1[len1] = last1[x];
	last1[x] = len1;
}
void dfs(int k, int fa) {
	vi[k] = bz[k] = 1;
	st[++st[0]] = k;
	for(int i = last[k]; i; i = nxt[i]) if(to[i] != fa) {
		int x = to[i];
		if(bz[x]) {
			si[x]++;
			pd[x] = 1;
			int j = st[0];
			while(st[j] != x) {
				o[st[j]] = si[x];
				add1(x, st[j]);
				j--;
			}
		}
		if(!vi[x]) dfs(x, k);
	}
	st[0]--;
	bz[k] = 0;
}
// finish time {root = 2; else = 1}
// r 0
// j 1
// c 2
void solve(int k, int fa) {
	s[++tot] = {0, k, 1, 3};
	for(int i = last[k]; i; i = nxt[i]) if(to[i] != fa && o[to[i]] == 0) {
		solve(to[i], k);
		s[++tot] = {1, 0, k, to[i]};
	}
	s[++tot] = {2, k, 2, 3};
	s[++tot] = {0, k, 2, 1};
	int la, fi = 0;
	for(int i = last1[k]; i; i = nxt1[i]) {
		solve(to1[i], k);
		if(fi == 0) {
			fi = to1[i];
			s[++tot] = {0, to1[i], 2, 3};
		}
		else {
			s[++tot] = {1, 0, to1[i], la};
			s[++tot] = {2, la, 2, 3};
			if(la == fi) s[++tot] = {0, la, 3, 4}; else s[++tot] = {0, la, 3, 1};
			if(nxt1[i] == 0 || o[to1[nxt1[i]]] != o[to1[i]]) {
				s[++tot] = {0, la, 2, 4};
				s[++tot] = {1, 0, to1[i], k};
				s[++tot] = {2, k, 4, 3};
				s[++tot] = {0, k, 4, 1};
				fi = 0;
			}
			else s[++tot] = {0, la, 2, 3};
		}
		la = to1[i];
	}
	s[++tot] = {0, k, 3, 2};
}
int main() {
	int n, m, i, j, x, y;
	scanf("%d%d", &n, &m);
	for(i = 1; i <= m; i++) {
		scanf("%d%d", &x, &y);
		add(x, y), add(y, x);
	}
    for (i = 1; i <= n; i ++) {
        if (!vi[i]) {
	        dfs(i, 0);
	        solve(i, 0);
        }
    }
	printf("%d\n", tot);
	for(i = 1; i <= tot; i++) {
		if(s[i].o == 0) printf("r %d %d %d\n", s[i].k, s[i].x, s[i].y);
		else if(s[i].o == 1) printf("j %d %d\n", s[i].x, s[i].y);
		else printf("c %d %d %d\n", s[i].k, s[i].x, s[i].y);
	}
	fprintf(stderr, "clock=%d\n", clock());
	return 0;
}