#include <iostream>
#include <algorithm>

using namespace std;

const int mod = 1e9 + 7;
int prime[10007], lpf[10007], fac[10007], inv_fac[10007], k[10007], power[10007], b[10007], x[10007], y[10007], pre[10007], suf[10007];
bool p[10007];

inline int quick_pow(int x, int p){
	int ans = 1;
	while (p){
		if (p & 1) ans = 1ll * ans * x % mod;
		x = 1ll * x * x % mod;
		p >>= 1;
	}
	return ans;
}

inline void init1(int n){
	int cnt = 0;
	p[0] = p[1] = true;
	lpf[1] = 0;
	for (register int i = 2; i <= n; i++){
		if (!p[i]){
			prime[++cnt] = i;
			lpf[i] = i;
		}
		for (register int j = 1; j <= cnt && i * prime[j] <= n; j++){
			int t = i * prime[j];
			p[t] = true;
			lpf[t] = prime[j];
			if (i % prime[j] == 0) break;
		}
	}
	fac[0] = 1;
	for (register int i = 1; i <= n; i++){
		fac[i] = 1ll * fac[i - 1] * i % mod;
	}
	inv_fac[n] = quick_pow(fac[n], mod - 2);
	for (register int i = n - 1; i >= 0; i--){
		inv_fac[i] = 1ll * inv_fac[i + 1] * (i + 1) % mod;
	}
}

inline void init2(int n, int m){
	power[1] = 1;
	for (register int i = 2; i <= n; i++){
		if (!p[i]){
			power[i] = quick_pow(i, m);
		} else {
			power[i] = 1ll * power[lpf[i]] * power[i / lpf[i]] % mod;
		}
	}
	for (register int i = 0; i <= n; i++){
		b[i] = 1ll * inv_fac[i] * inv_fac[n - i] % mod;
		if ((n - i) % 2 != 0) b[i] = mod - b[i];
	}
}

inline void add(int &x, int y){
	if ((x += y) >= mod) x -= mod;
}

inline int sub(int x, int y){
	return x - y < 0 ? x - y + mod : x - y;
}

inline int lagrange(int n, int x[], int y[], int k){
	int ans = 0;
	for (register int i = 0; i <= n; i++){
		pre[i] = suf[i] = sub(k, x[i]);
		if (i > 0) pre[i] = 1ll * pre[i] * pre[i - 1] % mod;
	}
	for (register int i = n - 1; i >= 0; i--){
		suf[i] = 1ll * suf[i] * suf[i + 1] % mod;
	}
	for (register int i = 0; i <= n; i++){
		int a = 1;
		if (i > 0) a = pre[i - 1];
		if (i < n) a = 1ll * a * suf[i + 1] % mod;
		add(ans, 1ll * y[i] * a % mod * b[i] % mod);
	}
	return ans;
}

int main(){
	int n, mul = 1, pre = 1, ans = 0;
	cin >> n;
	k[0] = 1;
	init1(n + 1);
	for (register int i = 1; i <= n; i++){
		cin >> k[i];
		mul = 1ll * mul * k[i] % mod;
	}
	sort(k + 1, k + n + 1);
	for (register int i = 0; i < n; i++){
		int t = n - i, ti = t + 1;
		pre = 1ll * pre * k[i] % mod;
		init2(ti, t);
		for (register int j = 0; j <= ti; j++){
			x[j] = j;
			y[j] = power[j];
			if (j > 0) add(y[j], y[j - 1]);
		}
		add(ans, 1ll * pre * sub(lagrange(ti, x, y, k[i + 1] - 1), lagrange(ti, x, y, k[i] - 1)) % mod);
	}
	cout << sub(k[n], 1ll * ans * quick_pow(mul, mod - 2) % mod);
	return 0;
}
