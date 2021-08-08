#include<bits/stdc++.h>
typedef long long ll;
using namespace std;
const int maxn = 150000 ;

int Vv[maxn],Mm[maxn],In[maxn],Out[maxn],Belong[maxn],Last[maxn],MaxMi[maxn];
int n, m, block, sz, tot, cnt;

struct node
{
	int Ps, V, M;
	bool operator < (const node &x) const
	{
		return M < x.M;
	}
} p[maxn];

struct Edge
{
	int to, next;
} E[maxn];

void addEdge(int u, int v)
{
	E[tot].to = v;
	E[tot].next = Last[u];
	Last[u] = tot++;
}

void dfs(int u)
{
	In[u] = ++cnt;
	p[cnt].M = Mm[u], p[cnt].V = Vv[u], p[cnt].Ps = u;
	for(int i = Last[u]; i != -1; i = E[i].next)
	{
		int v = E[i].to;
		dfs(v);
	}
	Out[u] = cnt;
}


int getAns(int x)
{
	int l = Belong[In[x]], r = Belong[Out[x]];
	int L, R;
	double MaxV = -1;
	int ans = -1;

	L = block * (l - 1) + 1, R = min(L + block - 1, cnt);
	for(int i = L; i <= R; i++)
	{
		if(In[p[i].Ps] > In[x] && Out[p[i].Ps] <= Out[x])
		{
			if(p[i].M > Mm[x])
			{
				if(MaxV<1.0*p[i].M/p[i].V)
				{
					MaxV = 1.0*p[i].M/p[i].V;
					ans = p[i].Ps;
				}
				else if(fabs(MaxV-1.0*p[i].M/p[i].V)<=1e-9)
				{
					if(p[i].Ps>ans)ans=p[i].Ps;
				}
			}
		}
	}
	
	L = l + 1, R = r - 1;
	node c;
	c.M = Mm[x];
	for(int i = L; i <= R; i++)
	{
		int s = block * (i - 1) + 1, e = s + block;
		int pos = upper_bound(p + s, p + e, c) - p;
		if(pos >= e) continue;
		int tmp = MaxMi[pos];
		if(1.0*p[tmp].M/p[tmp].V > MaxV)
		{
			MaxV = 1.0*p[tmp].M/p[tmp].V;
			ans = p[tmp].Ps;
		}
		else if(fabs(1.0*p[tmp].M/p[tmp].V - MaxV)<=1e-9)
		{
			if(ans<p[tmp].Ps)ans=p[tmp].Ps;
		}
	}
	
	L = block * (r - 1) + 1, R = min(L + block - 1, cnt);
	for(int i = L; i <= R; i++)
	{
		if(In[p[i].Ps] > In[x] && Out[p[i].Ps] <= Out[x])
		{
			if(p[i].M > Mm[x])
			{
				if(MaxV<1.0*p[i].M/p[i].V)
				{
					MaxV = 1.0*p[i].M/p[i].V;
					ans = p[i].Ps;
				}
				else if(fabs(MaxV-1.0*p[i].M/p[i].V)<=1e-9)
				{
					if(p[i].Ps>ans)ans=p[i].Ps;
				}
			}
		}
	}
	return ans;
}
int main()
{
	// freopen("density00.in","r",stdin);
	// freopen("density00.out","w",stdout);
	memset(Last, -1, sizeof(Last));
	int fa;
	scanf("%d%d", &n, &m);
	// Mm[0] = -1, Vv[0] = -1;
	scanf("%d%d", &Mm[0], &Vv[0]);
	for(int i = 1; i <= n - 1; i++)
	{
		scanf("%d%d%d", &fa, &Mm[i], &Vv[i]);
		addEdge(fa, i);
	}
	dfs(0);
	block = sqrt(cnt);
	for(int i = 1; i <= cnt; i++)Belong[i] = (i - 1) / block + 1;
	sz = Belong[cnt];
	for(int i = 1; i <= sz; i++)
	{
		int s = block * (i - 1) + 1, e = min(s + block, cnt + 1);
		sort(p + s, p + e);
		double Max = -1;
		int pos,Idx=-1;
		for(int j = e - 1; j >= s; j--)
		{
			if(Max < 1.0*p[j].M/p[j].V)
			{
				Max = 1.0*p[j].M/p[j].V;
				pos = j;
				Idx= p[j].Ps;
			}
			else if(fabs(Max-1.0*p[j].M/p[j].V)<=1e-9)
			{
				if(Idx<p[j].Ps)
				{
					pos=j;
					Idx=p[j].Ps;
				}
			}
			MaxMi[j] = pos;
		}
	}
	
	int k;
	for(int i=1; i<=m; i++)
	{
		scanf("%d", &k);
		printf("%d\n", getAns(k));
	}
}
