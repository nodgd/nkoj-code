#include <stdio.h>

typedef long long ll;

const int N = 1e5 + 7;
int prime[N], phi[N], mu[N], sum[N];
ll fac[N], f[N], g[N], product1[N], inv_product1[N], product2[N], inv_product2[N];
bool p[N];

inline ll quick_pow(ll x, ll p, ll mod){
	ll ans = 1;
	while (p){
		if (p & 1) ans = ans * x % mod;
		x = x * x % mod;
		p >>= 1;
	}
	return ans;
}

inline void init(int mod){
	int cnt = 0;
	p[0] = p[1] = true;
	phi[1] = 1;
	mu[1] = 1;
	for (register int i = 2; i < N; i++){
		if (!p[i]){
			prime[++cnt] = i;
			phi[i] = i - 1;
			mu[i] = -1;
		}
		for (register int j = 1; j <= cnt && i * prime[j] < N; j++){
			int t = i * prime[j];
			p[t] = true;
			if (i % prime[j] == 0){
				phi[t] = phi[i] * prime[j];
				mu[t] = 0;
				break;
			}
			phi[t] = phi[i] * (prime[j] - 1);
			mu[t] = -mu[i];
		}
	}
	for (register int i = 1; i < N; i++){
		sum[i] = (sum[i - 1] + phi[i]) % (mod - 1);
	}
	fac[0] = 1;
	for (register int i = 1; i < N; i++){
		fac[i] = fac[i - 1] * i % mod;
	}
	for (register int i = 1; i < N; i++){
		f[i] = 1;
	}
	for (register int i = 1; i < N; i++){
		if (mu[i] == 0) continue;
		for (register int j = i; j < N; j += i){
			f[j] = f[j] * (mu[i] == 1 ? j / i : quick_pow(j / i, mod - 2, mod)) % mod;
		}
	}
	g[0] = 1;
	for (register int i = 1; i < N; i++){
		g[i] = g[i - 1] * quick_pow(i, i, mod) % mod;
	}
	product1[0] = product2[0] = 1;
	inv_product1[0] = inv_product2[0] = 1;
	for (register int i = 1; i < N; i++){
		product1[i] = product1[i - 1] * f[i] % mod;
		inv_product1[i] = quick_pow(product1[i], mod - 2, mod);
		product2[i] = product2[i - 1] * quick_pow(f[i], (ll)i * i % (mod - 1), mod) % mod;
		inv_product2[i] = quick_pow(product2[i], mod - 2, mod);
	}
}

inline int min(int a, int b){
	return a < b ? a : b;
}

inline ll func1(int a, int b, int mod){
	int ab = min(a, b);
	ll ans = 1;
	for (register int i = 1, j; i <= ab; i = j + 1){
		int ta = a / i, tb = b / i;
		j = min(a / ta, b / tb);
		ans = ans * quick_pow(inv_product1[i - 1] * product1[j] % mod, (ll)ta * tb, mod) % mod;
	}
	return ans;
}

inline ll solve1(int a, int b, int c, int mod){
	return quick_pow(fac[a], (ll)b * c % (mod - 1), mod) * quick_pow(fac[b], (ll)a * c % (mod - 1), mod) % mod * quick_pow(quick_pow(func1(a, b, mod), c, mod) % mod * quick_pow(func1(a, c, mod), b, mod) % mod, mod - 2, mod) % mod;
}

inline ll sum1(int n){
	return (ll)n * (n + 1) / 2;
}

inline ll func2(int a, int b, int mod){
	int ab = min(a, b);
	ll ans = 1;
	for (register int i = 1, j; i <= ab; i = j + 1){
		int ta = a / i, tb = b / i;
		j = min(a / ta, b / tb);
		ans = ans * quick_pow(inv_product2[i - 1] * product2[j] % mod, sum1(ta) % (mod - 1) * sum1(tb) % (mod - 1), mod) % mod;
	}
	return ans;
}

inline ll solve2(int a, int b, int c, int mod){
	return quick_pow(g[a], sum1(b) % (mod - 1) * sum1(c) % (mod - 1), mod) * quick_pow(g[b], sum1(a) % (mod - 1) * sum1(c) % (mod - 1), mod) % mod * quick_pow(quick_pow(func2(a, b, mod), sum1(c), mod) % mod * quick_pow(func2(a, c, mod), sum1(b), mod) % mod, mod - 2, mod) % mod;
}

inline ll func3(int a, int b, int c, int mod){
	int abc = min(a, min(b, c)), phi_mod = mod - 1;
	ll ans = 1;
	for (register int i = 1, j; i <= abc; i = j + 1){
		int ta = a / i, tb = b / i, tc = c / i;
		j = min(a / ta, min(b / tb, c / tc));
		ans = ans * quick_pow(fac[ta], ((ll)tb * tc % phi_mod * (sum[j] - sum[i - 1]) % phi_mod + phi_mod) % phi_mod, mod) % mod;
	}
	return ans;
}

inline ll func4(int a, int b, int c, int mod){
	int abc = min(a, min(b, c)), phi_mod = mod - 1;
	ll ans = 1;
	for (register int i = 1, j; i <= abc; i = j + 1){
		int ta = a / i, tb = b / i, tc = c / i;
		j = min(a / ta, min(b / tb, c / tc));
		ans = ans * quick_pow(func1(ta, tb, mod), ((ll)tc * (sum[j] - sum[i - 1]) % phi_mod + phi_mod) % phi_mod, mod) % mod;
	}
	return ans;
}

inline ll solve3(int a, int b, int c, int mod){
	return func3(a, b, c, mod) * func3(b, a, c, mod) % mod * quick_pow(func4(a, b, c, mod) * func4(a, c, b, mod) % mod, mod - 2, mod) % mod;
}

int main(){
	int t, p;
	scanf("%d %d", &t, &p);
	init(p);
	for (register int i = 1; i <= t; i++){
		int a, b, c;
		scanf("%d %d %d", &a, &b, &c);
		printf("%lld %lld %lld\n", solve1(a, b, c, p), solve2(a, b, c, p), solve3(a, b, c, p));
	}
	return 0;
}