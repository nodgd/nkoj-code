#include<bits/stdc++.h>
using namespace std;
const int N=2e5+5;
typedef pair<int,int> pp;
int n,cnt,a[N][26];
long long ans;
string s1,s2;
map<string,vector<string>>mp;
vector<int>p[N],val[N];
long long get(vector<string>g)
{
	int n=g.size();
	int m=g[0].size();
	for (int i=0;i<=cnt;i++)
	{
		for (int j=0;j<26;j++) a[i][j]=0;
		p[i].clear();
	}
	cnt=0;
	long long ans=1ll*n*(n-1);
	sort(g.begin(),g.end());
	for (int i=0;i<n;i++)
	{
		val[i].resize(m+1);
		int v=0;
		p[v].emplace_back(i);
		for (int j=m-1;j>=0;j--)
		{
			int x=g[i][j]-'a';
			if (!a[v][x]) a[v][x]=++cnt;
			v=a[v][x];
			p[v].emplace_back(i);
			val[i][j]=v;
		}
	}
	vector<pp>d;
	d.emplace_back(n,-1);
	for (int i=n-2;i>=0;i--)
	{
		int lcp=0;
		while (lcp<m && g[i][lcp]==g[i+1][lcp]) lcp++;
		while (d.back().second>=lcp) d.pop_back();
		d.emplace_back(i+1,lcp);
		vector<int>w;
		for (int j=1;j<m;j++) if (g[i][j]<g[i][j-1]) w.emplace_back(j);
		w.emplace_back(m);
		for (int j=1;j<d.size();j++)
		{
			int l=d[j].first,r=d[j-1].first;
			int lcp=d[j].second;
			if (lcp<m) lcp=*upper_bound(w.begin(),w.end(),lcp);
			int v=val[i][lcp];
			ans-=lower_bound(p[v].begin(),p[v].end(),r)-lower_bound(p[v].begin(),p[v].end(),l);
		}
	}
	return ans;
}
int main()
{
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cin>>n;
	for (int i=1;i<=n;i++)
	{
		cin>>s1;
		s2=s1;
		sort(s2.begin(),s2.end());
		mp[s2].emplace_back(s1);
	}
	int nn=0;
	for (auto it:mp)
	{
		int s=it.second.size();
		ans+=get(it.second);
		ans+=1ll*1337*nn*s;
		nn+=s;
	}
	cout<<ans;
	return 0;
}
