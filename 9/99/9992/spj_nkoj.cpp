#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <random>
#include <set>

using namespace std;

FILE *fin, *fout;
char buf[1000];
void quitf(int sco, const char* rep) {
    printf("%d\n", sco);
    exit(0);
}
#define _ok 1
#define _wa 0





/* 出题人写的SPJ*/

#define li inline
#define ll __int128
#define abs(a) ((a)>0?(a):-(a))
namespace Miller_Rabin
{
	const int Pcnt=12;
	const ll p[Pcnt]={2,3,5,7,11,13,17,19,61,2333,4567,24251};
	li ll pow(ll a,ll b,ll p)
	{
		ll ans=1;
		for(;b;a=a*a%p,b>>=1)if(b&1)ans=ans*a%p;
		return ans;
	}
	li bool check(ll x,ll p)
	{
		if(x%p==0||pow(p%x,x-1,x)^1)return true;
		ll t,k=x-1;
		while((k^1)&1)
		{
			t=pow(p%x,k>>=1,x);
			if(t^1&&t^x-1)return true;
			if(!(t^x-1))return false;
		}return false;
	}
	inline bool MR(ll x)
	{
		if(x<2)return false;
		for(int i=0;i^Pcnt;++i)
		{
			if(!(x^p[i]))return true;
			if(check(x,p[i]))return false;
		}return true;
	}
}
namespace Pollard_Rho
{
	std::mt19937 rng(510);
	#define Rand(x) (rng()%(x)+1)
	li ll gcd(const ll a,const ll b){return b?gcd(b,a%b):a;}
	li ll mul(const ll x,const ll y,const ll X)
	{
		ll k=(1.0L*x*y)/(1.0L*X)-1,t=x*y-k*X;
		while(t<0)t+=X;return t;
	}
	li ll PR(const ll x,const ll y)
	{
		int t=0,k=1;ll v0=Rand(x-1),v=v0,d,s=1;
		while(true)
		{
			v=(mul(v,v,x)+y)%x,s=mul(s,abs(v-v0),x);
			if(!(v^v0)||!s)return x;
			if(++t==k){if((d=gcd(s,x))^1)return d;v0=v,k<<=1;}
		}
	}
	li void Resolve(ll x,std::set<int> &s)
	{
		if(!(x^1))return;
		if(Miller_Rabin::MR(x)){s.emplace(x);return;}
		ll y=x;while((y=PR(x,Rand(x)))==x);while(!(x%y))x/=y;
		Resolve(x,s);Resolve(y,s);
	}
	li int cnt(ll x)
	{
		std::set<int> s;
		Resolve(x,s);
		return s.size();
	}
}
using Pollard_Rho::cnt;

int main(int argc, char* argv[]){
	// registerTestlibCmd(argc, argv);
	// registerLemonChecker(argc, argv);
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(_wa, "file error");
    }

	// int T=inf.readInt();
    int T;
    fscanf(fin, "%d", &T);
	while(T--){
		// long long n=inf.readLong(),x=ouf.readLong(1,(long long)1e18),y=ouf.readLong(1,(long long)1e18);
        long long n, x, y, INF64 = 1e18;
        fscanf(fin, "%lld", &n);
        if (fscanf(fout, "%lld%lld", &x, &y) != 2) {
            quitf(_wa, "read x,y failed");
        } else if (x < 1 || x > INF64 || y < 1 || y > INF64) {
            quitf(_wa, "x,y out of range");
        }

		if(x-y!=n)
			quitf(_wa,"WA!");
		if(cnt(x)!=cnt(y))
			quitf(_wa,"WA!");
	}
	quitf(_ok,"AC!");
}
