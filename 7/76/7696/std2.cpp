#include <bits/stdc++.h>
#define maxn 100010
using namespace std;
struct Edge{
	int to, next;
}edge[maxn << 1];
struct Block{
	int l, r;
}block[maxn];
int num, head[maxn], vis[maxn], fa[maxn][25], flag[maxn << 1], n, m, special[maxn];
int cnt, node[maxn], dis[220][maxn], d[maxn], dfn[maxn], size[maxn], Index;
int tot, ans, power[25];
queue <int> q;

inline int read(){
	int s = 0, w = 1;
	char c = getchar();
	for (; !isdigit(c); c = getchar()) if (c == '-') w = -1;
	for (; isdigit(c); c = getchar()) s = (s << 1) + (s << 3) + (c ^ 48);
	return s * w;
}

void addedge(int x, int y){ edge[++num] = (Edge){y, head[x]}, head[x] = num; }

bool cmp(Block x, Block y){
	return x.l == y.l ? x.r < y.r : x.l < y.l;
}

void dfs(int u, int pre){
	d[u] = d[pre] + 1, fa[u][0] = pre, dfn[u] = ++Index, size[u] = 1;
	for (int i = 0; fa[u][i]; ++i) fa[u][i + 1] = fa[fa[u][i]][i];
	for (int i = head[u]; i; i = edge[i].next){
		int v = edge[i].to;
		if (!flag[(i + 1) >> 1]){
			special[u] = special[v] = 1;
			continue;
		}
		if (v == pre) continue;
		dfs(v, u);
		size[u] += size[v];
	}
}

void build(){
	q.push(1);
	vis[1] = 1;
	while (!q.empty()){
		int u = q.front(); q.pop();
		for (int i = head[u]; i; i = edge[i].next){
			int v = edge[i].to;
			if (vis[v]) continue;
			flag[(i + 1) >> 1] = 1, vis[v] = 1;
			q.push(v);
		}
	}
	dfs(1, 0);
}

void bfs(int opt, int st){
	q.push(st), dis[opt][st] = 0;
	for (int i = 1; i <= n; ++i) vis[i] = 0; vis[st] = 1;
	while (!q.empty()){
		int u = q.front(); q.pop();
		for (int i = head[u]; i; i = edge[i].next){
			int v = edge[i].to;
			if (vis[v]) continue;
			dis[opt][v] = dis[opt][u] + 1, vis[v] = 1;
			q.push(v);
		}
	}
}

int find(int u, int goal){
	for (int i = 20; i >= 0; --i)
		if (goal >= power[i]) goal -= power[i], u = fa[u][i];
	return u;
}

void solve(int base){
	int goal = (d[base] - d[1]) >> 1;
	int u = find(base, goal);
	tot = 1, block[tot].l = dfn[u], block[tot].r = dfn[u] + size[u] - 1;
	for (int i = 1; i <= cnt; ++i){
		u = node[i];
		if (dis[i][base] > dis[i][1]) continue;
		int goal = (dis[i][1] - dis[i][base]) >> 1;
		int v = find(u, goal);
		++tot;
		block[tot].l = dfn[v], block[tot].r = dfn[v] + size[v] - 1;
	}
	sort(block + 1, block + tot + 1, cmp);
	int lst = 0, sum = 0;
	for (int i = 1; i <= tot; ++i){
		if (block[i].l > lst) sum += block[i].r - block[i].l + 1, lst = block[i].r;
		else if (block[i].r > lst) sum += block[i].r - lst, lst = block[i].r;
	}
	ans = max(ans, sum);
}

int main(int argc, char* argv[]){
    if (argc == 3) {
        freopen(argv[1],"r",stdin); 
        freopen(argv[2],"wb",stdout);
    }
	n = read(), m = read();
	power[0] = 1;
	for (int i = 1; i <= 20; ++i) power[i] = power[i - 1] << 1;
	for (int i = 1; i <= m; ++i){
		int x = read(), y = read();
		addedge(x, y), addedge(y, x);
	}
	build();
	for (int i = 2; i <= n; ++i)
		if (special[i]){
			node[++cnt] = i;
			bfs(cnt, i);
		}
	
	for (int i = 2; i <= n; ++i) solve(i);
	printf("%d\n", n - ans);
	return 0;
}