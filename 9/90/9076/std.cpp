#include <cstdio>
#include <iostream>
#include <cstring>
#include <algorithm>
using namespace std;
typedef long long ll;
const int N = 1e6 + 10, mo = 998244353;
ll n,k,s;
int cnt[N],mx,a[N],p[N],is[N],phi[N];

int gcd(int a,int b) {
	return b == 0 ? a : gcd(b, a % b);
}
void add(ll &x,ll y){
	x=(x+y)%mo;
}

ll ksm(ll x,ll y) {
	ll ret = 1; for (; y; y>>=1) {
		if (y & 1) ret = ret * x % mo;
		x = x * x % mo;
	}
	return ret;
}

void init() {
	n=50000;
	phi[1] = 1;
	for (int i = 2; i <= n; i++) {
		if (!is[i]) p[++p[0]]=i,phi[i]=i-1;
		for (int j=1;j<=p[0]&&p[j]*i<=n;j++){
			is[p[j]*i]=1;
			if (i%p[j]==0) {
				phi[i*p[j]]=phi[i]*p[j];
				break;
			} else phi[i*p[j]]=phi[i]*(p[j]-1);
		}
	}
}

const int E = 7e4;
ll d[E], r[E], M = 65536,fur[E];
ll ans,buc[E],ee[E];

void fwt(ll *a, int sig) {
	for (int m = 1; m < M; m <<= 1) {
		for (int i = 0; i < M; i+=(m<<1)) {
			for (int j = 0; j < m; j++) {
				ll T = a[i + j + m];
				a[i + j + m] = (a[i + j] - T);
				a[i + j] = (a[i + j] + T);
			}
		}
	}
	if (sig == -1) {
		ll ny = ksm(M, mo - 2);
		for (int i = 0; i < M; i++) a[i] = a[i] % mo * ny % mo;
	} else 
	for (int i = 0; i < M; i++) a[i] = a[i] % mo;
}
const int L = 800;
int main() {
	// freopen("choose.in","r",stdin);
	// freopen("choose.out","w",stdout);
	init();
	cin>>n>>k>>s;
	for (int i = 1; i <= n; i++) {
		int x; scanf("%d",&x);a[i]=x;
		cnt[x]++; mx = max(mx, x);
	}
	if (k == 1) {
		printf("%lld\n",cnt[s]*s%mo);
		return 0;
	}
	for (int u = 1; u <= mx; u++) {
		ll c1=0,c2=0,c3=0; //abcd / abcc / abbb
		ll sa=0;
		if (mx / u > L) {
			memset(d,0,sizeof d);
			for (int i = u; i <= mx; i+=u) d[i]=cnt[i];
			fwt(d,1);
			for (int i = 0; i < M; i++) {
				buc[i] = d[i] * d[i] % mo;
				fur[i] = buc[i] * buc[i] % mo;
			}
			fwt(buc, -1);
			fwt(fur, -1);

			// memset(ee,0,sizeof ee);
			// for (int i = u; i <= mx; i+=u) {
			// 	for (int j = u; j <= mx; j+=u) {
			// 		add(ee[i^j], cnt[i] * cnt[j]);
			// 	}
			// }
			// for (int i = 0; i < M; i++) if (ee[i] != buc[i]) {
			// 	printf("WOCAO");
			// }
		} else {
			for (int i = u; i <= mx; i+=u) {
				for (int j = u; j <= mx; j+=u) {
					add(buc[i^j], cnt[i] * cnt[j]);
				}
			}
		}
		if (k == 2) sa = buc[s]; else 
		if (k == 3) {
			int zs=0;
			for (int i=u; i <= mx; i+=u) {
				add(sa, buc[s^i] * cnt[i]);
				zs += cnt[i];
			}
			if (s%u==0) {
				add(sa, -3 * zs * cnt[s] % mo);
				add(sa, 2 * cnt[s] % mo);
			}
		} else {
			if (mx / u > L) {
				c1 = fur[s];
				// ll zz=0;
				// for (int i = u; i <= mx; i+=u) {
				// 	for (int j = u; j <= mx; j+=u) {
				// 		add(zz, buc[s^i^j] * cnt[i] % mo * cnt[j]);
				// 	}
				// }
				// if (zz!=c1) {
				// 	printf("WOCAO2");
				// }
			} else {
				for (int i = u; i <= mx; i+=u) {
					for (int j = u; j <= mx; j+=u) {
						add(c1, buc[s^i^j] * cnt[i] % mo * cnt[j]);
					}
				}
			}

			for (int i = u; i <= mx; i+=u) {
				add(c2, buc[s] * cnt[i]);
			}

			for (int i = u; i <= mx; i+=u) {
				if ((s^i)%u==0) add(c3, cnt[s^i] * cnt[i]);
			}
		}

		if (mx / u <= L) {
			for (int i = u; i <= mx; i+=u) {
				for (int j = u; j <= mx; j+=u) {
					add(buc[i^j], -cnt[i] * cnt[j]);
				}
			}
		} else memset(buc,0,sizeof buc);

		if (k == 4) {
			sa = c1 - c2 * 6 + c3 * 8;
			sa %= mo;
		}
		// if (sa) printf("%d %lld\n",u,sa);
		add(ans,sa*phi[u]);
	}
	if (k>=2)ans=ksm(2,mo-2)*ans%mo;
	if (k>=3)ans=ksm(3,mo-2)*ans%mo;
	if (k>=4)ans=ksm(4,mo-2)*ans%mo;
	cout<<(ans+mo)%mo<<endl;
}
