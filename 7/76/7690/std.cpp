#include<cstdio>
#include<vector>
#include<algorithm>
#include<iostream>
#define RI register int
#define CI const int&
using namespace std;
typedef vector <int>:: iterator VI;
const int N=100005;
int n,m,x,y,mx,ret,cur,a[N],rst[N]; vector <int> c[N],p[N]; long long ans=1e18,sum;
inline bool cmp(CI x,CI y) { return x>y; }
class Segment_Tree
{
	private:
		int num[N<<2]; long long sum[N<<2];
	public:
		#define TN CI now=1,CI l=1,CI r=cur
		#define LS now<<1,l,mid
		#define RS now<<1|1,mid+1,r
		inline void modify(CI pos,CI mv,TN)
		{
			num[now]+=mv; sum[now]+=mv*rst[pos]; if (l==r) return; int mid=l+r>>1;
			if (pos<=mid) modify(pos,mv,LS); else modify(pos,mv,RS);
		}
		inline long long query(CI k,TN)
		{
			if (l==r) return 1LL*k*rst[l]; int mid=l+r>>1;
			if (num[now<<1]>=k) return query(k,LS);
			else return sum[now<<1]+query(k-num[now<<1],RS);
		}
		#undef TN
		#undef LS
		#undef R
}SEG;
#define trs(x) (lower_bound(rst+1,rst+cur+1,x)-rst)
int main(int argc, char* argv[])
{
    if (argc == 3) {
        freopen(argv[1],"r",stdin);
        freopen(argv[2],"wb",stdout);
    }
	RI i; for (scanf("%d%d",&n,&m),i=1;i<=m;++i)
	scanf("%d%d",&x,&y),c[y].push_back(x),a[i]=rst[i]=x;
	sort(rst+1,rst+m+1); cur=unique(rst+1,rst+m+1)-rst-1;
	for (i=1;i<=m;++i) SEG.modify(trs(a[i]),1);
	for (i=1;i<=n;++i) mx=max(mx,(int)c[i].size()),p[c[i].size()].push_back(i);
	for (i=1;i<=n;++i) sort(c[i].begin(),c[i].end(),cmp);
	for (i=mx;i;--i)
	{
		ans=min(ans,sum+(ret>i?0:SEG.query(i+1-ret)));
		for (VI it=p[i].begin();it!=p[i].end();++it)
		++ret,sum+=c[*it].back(),SEG.modify(trs(c[*it].back()),-1),
		i!=1&&(p[i-1].push_back(*it),0),c[*it].pop_back();
	}
	return printf("%lld\n",ans),0;
}
