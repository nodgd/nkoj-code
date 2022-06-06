#include <bits/stdc++.h>
using namespace std;


bool check(vector<vector<int> > x, vector<int> goal, int nleft){
	int n = x[0].size();
	vector<int> c(n);
	for(int i = 0; i < n; i ++){
		c[i] = x[0][i] < x[1][i];
	}
	if(c == goal) return true;
	if(nleft == 0) return false;
	nleft--;
	for(int i = 0; i < n; i++){
		swap(x[0][i], x[1][i]);
		if(check(x, goal, nleft)) return true;
		swap(x[0][i], x[1][i]);
		if(i){
			swap(x[0][i], x[0][i-1]);
			if(check(x, goal, nleft)) return true;
			swap(x[0][i], x[0][i-1]);

			swap(x[1][i], x[1][i-1]);
			if(check(x, goal, nleft)) return true;
			swap(x[1][i], x[1][i-1]);
		}
	}
	return false;
}

int steps(vector<vector<int> > x, vector<int> goal){
	int f = 0;
	while(!check(x, goal, f)) f++;
	return f;
}

int check(vector<int> _x, vector<int> _y){
	vector<vector<int> > a;
	int n = (int)_x.size();
	if(n <= 1) return false;
	vector<int> need(n);
	{
		vector<int> x = _x, y = _y;
		vector<int> vals;
		for(int i = 0; i < n; i++){
			vals.push_back(x[i]);
			vals.push_back(y[i]);
		}
		sort(vals.begin(), vals.end());
		for(int i = 0; i < n; i++){
			x[i] = lower_bound(vals.begin(), vals.end(), x[i]) - vals.begin();
			y[i] = lower_bound(vals.begin(), vals.end(), y[i]) - vals.begin();
			need[i] = x[i] > y[i];
		}
		a = {x, y};
	}

	int N = 2 * n;
	vector<vector<vector<int> > > dp_val(n, vector<vector<int>>(2, vector<int>(N, 0)));
	dp_val[0][0][a[0][0]] = 1;
	dp_val[0][1][a[1][0]] = 1;
	for(int i = 0; i < n; i++){
		for(int j = i+1; j < n; j++){
			for(int s : {0, 1}){
				int min_num = N;
				int max_num = -1;
				for(int f = 0; f < N; f++){
					if(dp_val[i][1 ^ s][f]) min_num = min(min_num, f);
					if(dp_val[i][1 ^ s][f]) max_num = max(max_num, f);
				}
				if(max_num == -1) continue;
				set<pair<int,int> > lnums;
				lnums.insert({i, i});
				for(int k = i+1; k <= j; k++){
					set<pair<int,int> > nlnums;
					for(auto [x, y] : lnums){
						if(x != i){
							if((a[s][k] < a[1^s][x]) != (need[x] ^ s)) continue;
						} else {
							if(((a[s][k] < min_num) != (need[i] ^ s)) && ((a[s][k] < max_num) != (need[i] ^ s))) continue;
						}
						// k -> x;
						nlnums.insert({k, y});
					}
					if(k < j){
						for(auto [x, y] : lnums){
							// y -> k;
							if((a[s][y] < a[1^s][k]) != (need[k] ^ s)) continue;
							nlnums.insert({x, k});
						}
					}
					lnums = nlnums;
				}
				for(auto [x, y] : lnums){
					assert(x == j);
					dp_val[j][s][a[s][y]] = 1;
				}
			}
		}
	}
	for(int v = 0; v < N; v++){
		if(dp_val[n-1][0][v] && ((v < a[1][n-1]) == need[n-1])) return true;
		if(dp_val[n-1][1][v] && ((a[0][n-1] < v) == need[n-1])) return true;
	}
	return false;
}

void solve(){
	int n;
	cin >> n;
	vector<vector<int> > a(2, vector<int>(n));
	for(int i = 0; i < 2; i++){
		for(int j = 0; j < n; j++){
			cin >> a[i][j];
			a[i][j]--;
		}
	}

	using ll = int64_t;

	ll ans = ll(n) << (n-1);
	vector<vector<int> > good(n+1, vector<int>(n+1, 0));
	for(int i = n-1; i >= 0; i--){
		for(int j = i+1; j <= n; j++){
			vector<int> x(a[0].begin() + i, a[0].begin() + j);
			vector<int> y(a[1].begin() + i, a[1].begin() + j);
			good[i][j] = check(x, y);
			if(good[i][j-1] || good[i+1][j]) good[i][j] = 1;
			// if(good[i][j]) cerr << i << ' ' << j << '\n';
		}
	}
	map<int, ll> cnt;
	cnt[0] = 1;
	for(int i = 0; i < n; i++){
		ll nleft = ll(1) << (n-1-i);
		map<int, ll> ncnt;
		for(auto [x, f] : cnt){
			ncnt[i+1] += f;
			if(good[x][i+1]){
				ans -= f * nleft;
				ncnt[i+1] += f;
			} else {
				ncnt[x] += f;
			}
		}
		cnt = ncnt;
	}
	cout << ans << '\n';
	// int real_ans = 0;
	// for(int j = 0; j < (1 << n); j++){
	// 	vector<int> goal(n);
	// 	for(int i = 0; i < n; i++) goal[i] = (j >> i) & 1;
	// 	real_ans += steps(a, goal);
	// }
	// cerr << real_ans << '\n';
	// assert(ans == real_ans);
}

int main(){
	ios_base::sync_with_stdio(false), cin.tie(nullptr);
	int T;
	cin >> T;
	while(T--) solve();
}