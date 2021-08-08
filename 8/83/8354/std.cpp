// iostream is too mainstream
#include <cstdio>
// bitch please
#include <iostream>
#include <algorithm>
#include <vector>
#include <set>
#include <map>
#include <queue>
#include <stack>
#include <list>
#include <chrono>
#include <random>
#include <cstdlib>
#include <cmath>
#include <ctime>
#include <cstring>
#include <iomanip>
#define dibs reserve
#define OVER9000 1234567890123456789LL
#define tisic 47
#define soclose 1e-8
#define patkan 9
#define ff first
#define ss second
using uint = unsigned int;
using cat = long long;
using dbl = long double;
constexpr dbl pi = 3.14159265358979323846;
using namespace std;

#ifdef DONLINE_JUDGE
	// palindromic tree is better than splay tree!
	#define lld I64d
#endif

template <typename T>
T abs(T x) { return (x < 0) ? (-x) : x; }

cat gcd(cat a, cat b) {
	if(a > b) swap(a, b);
	while(a) {
		cat c = b%a;
		b = a;
		a = c;
	}
	return b;
}

cat pw(cat a, cat e, cat mod) {
	if(e <= 0) return 1;
	cat x = pw(a, e/2, mod);
	x = x * x % mod;
	return (e&1) ? x * a % mod : x;
}

template <typename T>
class fin {
	vector<T> node_val;

	int lastone(int x) { return x & (x ^ (x-1)); }

public:
	fin(int N, T init_val) {
		node_val.resize(N+10, init_val);
	}

	void put(int pos, T val) {
		for(int i = pos+1; i < (int)node_val.size(); i += lastone(i))
			node_val[i] += val;
	}

	T get(int pos) {
		T ret = 0;
		for(int i = pos+1; i > 0; i -= lastone(i))
			ret += node_val[i];
		return ret;
	}
};

int N, K;
vector<short> A, B, P, H, pos;
vector<int> C;
vector< vector<int> > cost;
vector< vector<short> > L_lt, R_lt, L_gt, R_gt;
vector< vector<short> > buy_flat_le, buy_flat_ge;
vector< vector<short> > offset_l_le, offset_r_le, offset_l_ge, offset_r_ge;
int st;
int inf_cost = 2000000001;

int solve(int id_mi, int id_mx) {
	int solved_cost = cost[id_mi][id_mx];
	if(solved_cost != -2) return solved_cost;
	if(id_mi != id_mx) {
		if(B[id_mi] >= B[id_mx] && A[id_mi] <= A[id_mx]) return cost[id_mx][id_mi] = cost[id_mi][id_mx] = solve(id_mi, id_mi);
		if(B[id_mi] <= B[id_mx] && A[id_mi] >= A[id_mx]) return cost[id_mx][id_mi] = cost[id_mi][id_mx] = solve(id_mx, id_mx);
	}
	int l = max(L_lt[st][A[id_mi]], L_gt[st][B[id_mx]])+1;
	int r = min(R_lt[st][A[id_mi]], R_gt[st][B[id_mx]])-1;
	if(l == 0 && r == N-1) return cost[id_mx][id_mi] = cost[id_mi][id_mx] = 0;

	int min_cost = inf_cost;
	for(int x = offset_l_le[A[id_mi]][l]; x < offset_r_le[A[id_mi]][r]; x++) {
		int i = buy_flat_le[A[id_mi]][x];
		int next_cost = cost[id_mx][i];
		if(next_cost == -2) next_cost = solve(i, id_mx);
		min_cost = min(min_cost, next_cost+C[i]);
	}
	for(int x = offset_l_ge[B[id_mx]][l]; x < offset_r_ge[B[id_mx]][r]; x++) {
		int i = buy_flat_ge[B[id_mx]][x];
		int next_cost = cost[id_mi][i];
		if(next_cost == -2) next_cost = solve(id_mi, i);
		min_cost = min(min_cost, next_cost+C[i]);
	}
	return cost[id_mx][id_mi] = cost[id_mi][id_mx] = min_cost;
}

int main() {
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cout << fixed << setprecision(12);
	cin >> N >> K;
	H.resize(N);
	pos.resize(N);
	for(int i = 0; i < N; i++) {
		cin >> H[i];
		H[i]--;
		pos[H[i]] = i;
	}
	A.resize(K);
	B.resize(K);
	C.resize(K);
	P.resize(K);
	vector< vector<int> > buy(N);
	for(int i = 0; i < K; i++) {
		cin >> P[i] >> C[i] >> A[i] >> B[i];
		P[i]--, A[i]--, B[i]--;
		buy[P[i]].push_back(i);
	}

	L_lt.resize(N, vector<short>(N, -1));
	L_gt.resize(N, vector<short>(N, -1));
	for(int i = 0; i < N; i++) {
		int mi = H[i], mx = H[i];
		for(int j = i-1; j >= 0; j--) {
			if(H[j] < mi) {
				for(int k = H[j]+1; k <= mi; k++) L_lt[i][k] = j;
				mi = H[j];
			}
			if(H[j] > mx) {
				for(int k = mx; k <= H[j]-1; k++) L_gt[i][k] = j;
				mx = H[j];
			}
		}
	}
	R_lt.resize(N, vector<short>(N, N));
	R_gt.resize(N, vector<short>(N, N));
	for(int i = 0; i < N; i++) {
		int mi = H[i], mx = H[i];
		for(int j = i+1; j < N; j++) {
			if(H[j] < mi) {
				for(int k = H[j]+1; k <= mi; k++) R_lt[i][k] = j;
				mi = H[j];
			}
			if(H[j] > mx) {
				for(int k = mx; k <= H[j]-1; k++) R_gt[i][k] = j;
				mx = H[j];
			}
		}
	}

	vector<int> buy_flat, offset_l(N), offset_r(N);
	for(int i = 0; i < N; i++) {
		offset_l[i] = buy_flat.size();
		for(auto p : buy[i]) buy_flat.push_back(p);
		offset_r[i] = buy_flat.size();
	}
	buy_flat_le.resize(N);
	offset_l_le.resize(N, vector<short>(N));
	offset_r_le.resize(N, vector<short>(N));
	buy_flat_ge.resize(N);
	offset_l_ge.resize(N, vector<short>(N));
	offset_r_ge.resize(N, vector<short>(N));
	for(int val = 0; val < N; val++) {
		for(int i = 0; i < N; i++) {
			offset_l_le[val][i] = buy_flat_le[val].size();
			for(auto p : buy[i]) if(A[p] < val && B[p] >= val) buy_flat_le[val].push_back(p);
			offset_r_le[val][i] = buy_flat_le[val].size();
		}
		for(int i = 0; i < N; i++) {
			offset_l_ge[val][i] = buy_flat_ge[val].size();
			for(auto p : buy[i]) if(A[p] <= val && B[p] > val) buy_flat_ge[val].push_back(p);
			offset_r_ge[val][i] = buy_flat_ge[val].size();
		}
	}

	cost.resize(K, vector<int>(K, -2));
	for(int i = 0; i < K; i++) {
		if(A[i] > H[P[i]] || B[i] < H[P[i]]) {
			cout << "-1\n";
			continue;
		}
		st = P[i];
		int ans = solve(i,i);
		if(ans != inf_cost) ans += C[i];
		cout << (ans == inf_cost ? -1 : ans) << "\n";
	}
}

// look at my code
// my code is amazing
