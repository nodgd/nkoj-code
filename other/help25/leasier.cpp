#include <stdio.h>
#include <math.h>

typedef long long ll;

const int N = 1911570 + 7, M = 632454 + 7, K = 50, P = 2 * 3 * 5 * 7 * 11 * 13, Q = 6, R = 229;
ll sqrt_n, limit;
int prime[N], pi_list[N], id1[M], id2[M], pre_phi[K + 7][P + 7], product[Q + 7];
ll number[M], big_pi_list[M];
bool p[N], vis[M];

inline ll sqrt(ll n){
	ll ans = sqrt((double)n);
	while (ans * ans <= n) ans++;
	return ans - 1;
}

inline ll max(ll a, ll b){
	return a > b ? a : b;
}

inline void init(ll n){
	int cnt = 0, id = 0;
	sqrt_n = sqrt(n);
	limit = max(sqrt_n * sqrt(log2(n)), R);
	p[0] = p[1] = true;
	pi_list[1] = 0;
	for (register ll i = 2; i <= limit; i++){
		if (!p[i]) prime[++cnt] = i;
		pi_list[i] = cnt;
		for (register int j = 1; j <= cnt && i * prime[j] <= limit; j++){
			p[i * prime[j]] = true;
			if (i % prime[j] == 0) break;
		}
	}
	for (register ll i = 1, j; i <= n; i = j + 1){
		ll tn = n / i;
		j = n / tn;
		id++;
		number[id] = tn;
		if (tn <= sqrt_n){
			id1[tn] = id;
		} else {
			id2[j] = id;
		}
	}
	for (register int i = 1; i <= P; i++){
		pre_phi[0][i] = i;
	}
	for (register int i = 1; i <= K; i++){
		for (register int j = 1; j <= P; j++){
			pre_phi[i][j] = pre_phi[i - 1][j] - pre_phi[i - 1][j / prime[i]];
		}
	}
	product[0] = 1;
	for (register int i = 1; i <= Q; i++){
		product[i] = product[i - 1] * prime[i];
	}
}

inline int get_id(ll n, ll m){
	return n <= sqrt_n ? id1[n] : id2[m / n];
}

inline ll cbrt(ll n){
	ll ans = cbrt((double)n);
	while (ans * ans * ans <= n) ans++;
	return ans - 1;
}

ll pi(ll n, ll m);

inline int sum1(int n){
	return n * (n + 1) / 2;
}

inline ll p2(ll n, ll m, ll k){
	ll a = pi(sqrt(n), k), ans = sum1(m - 1) - sum1(a - 1);
	for (register int i = m + 1; i <= a; i++){
		ans += pi(n / prime[i], k);
	}
	return ans;
}

ll phi(ll n, ll m, ll k){
	if (n == 0) return 0;
	if (m == 0) return n;
	if (n <= prime[m]) return 1;
	if (n <= P && m <= K) return pre_phi[m][n];
	if (m <= Q) return n / product[m] * pre_phi[m][product[m]] + pre_phi[m][n % product[m]];
	if (n < prime[m] * prime[m]) return pi(n, k) - m + 1;
	if (n < prime[m] * prime[m] * prime[m]) return pi(n, k) + p2(n, m, k) - m + 1;
	return phi(n, m - 1, k) - phi(n / prime[m], m - 1, k);
}

ll pi(ll n, ll m){
	if (n <= limit) return pi_list[n];
	int id = get_id(n, m);
	if (vis[id]) return big_pi_list[id];
	ll a = pi(cbrt(n), m);
	vis[id] = true;
	return big_pi_list[id] = phi(n, a, m) - p2(n, a, m) + a - 1;
}

int main(){
	ll n;
	scanf("%lld", &n);
	init(n);
	printf("%lld\n", pi(n, n));
	return 0;
}