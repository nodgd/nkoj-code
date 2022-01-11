
#include<bits/stdc++.h>
using namespace std;

#define rep(i,a,n)     for(int i=a;i<n;i++)
#define ll             long long
#define int            long long
#define pb             push_back
#define all(v)         v.begin(),v.end()
#define endl           "\n"
#define x              first
#define y              second
#define gcd(a,b)       __gcd(a,b)
#define mem1(a)        memset(a,-1,sizeof(a))
#define mem0(a)        memset(a,0,sizeof(a))
#define sz(a)          (int)a.size()
#define pii            pair<int,int>
#define hell           1000000007
#define elasped_time   1.0 * clock() / CLOCKS_PER_SEC



template<typename T1,typename T2>istream& operator>>(istream& in,pair<T1,T2> &a){in>>a.x>>a.y;return in;}
template<typename T1,typename T2>ostream& operator<<(ostream& out,pair<T1,T2> a){out<<a.x<<" "<<a.y;return out;}
template<typename T,typename T1>T maxs(T &a,T1 b){if(b>a)a=b;return a;}
template<typename T,typename T1>T mins(T &a,T1 b){if(b<a)a=b;return a;}


#define SIEVE

const int N = 2e5 + 5;

int lp[N+1];
int pr[N];int t=0;

void sieve(){
    for (int i=2; i<N; ++i) {
            if (lp[i] == 0) {
                lp[i] = i;
                pr[t++]=i;
            }
        for (int j=0; j<t && pr[j]<=lp[i] && i*pr[j]<N; ++j)
            lp[i * pr[j]] = pr[j];
    }
}


set<int> g[N];
int depth[N],in[N],a[N];
pii st[21][N];
int LOG[N];
int temp = 0;
vector<int> vec[N];
void dfs(int u,int p){
	depth[u] = depth[p] + 1;
	in[u] = ++temp;
	st[0][temp] = {depth[u],u};
	for(auto i:g[u]){
		if(i != p){
			dfs(i,u);
			temp++;
			st[0][temp] = {depth[u],u};
		}
	}
}

int dis(int u,int v){
	int l = min(in[u],in[v]);
	int r = max(in[u],in[v]);
	int j = LOG[r - l + 1];
	auto s = min(st[j][l],st[j][r - (1 << j) + 1]);
	int d = depth[u] + depth[v] - 2*depth[s.y];
	return d;
 }


const int MOD = hell;
 
struct mod_int {
    int val;
 
    mod_int(long long v = 0) {
        if (v < 0)
            v = v % MOD + MOD;
 
        if (v >= MOD)
            v %= MOD;
 
        val = v;
    }
 
    static int mod_inv(int a, int m = MOD) {
        int g = m, r = a, x = 0, y = 1;
 
        while (r != 0) {
            int q = g / r;
            g %= r; swap(g, r);
            x -= q * y; swap(x, y);
        }
 
        return x < 0 ? x + m : x;
    }
 
    explicit operator int() const {
        return val;
    }
 
    mod_int& operator+=(const mod_int &other) {
        val += other.val;
        if (val >= MOD) val -= MOD;
        return *this;
    }
 
    mod_int& operator-=(const mod_int &other) {
        val -= other.val;
        if (val < 0) val += MOD;
        return *this;
    }
 
    static unsigned fast_mod(uint64_t x, unsigned m = MOD) {
           #if !defined(_WIN32) || defined(_WIN64)
                return x % m;
           #endif
           unsigned x_high = x >> 32, x_low = (unsigned) x;
           unsigned quot, rem;
           asm("divl %4\n"
            : "=a" (quot), "=d" (rem)
            : "d" (x_high), "a" (x_low), "r" (m));
           return rem;
    }
 
    mod_int& operator*=(const mod_int &other) {
        val = fast_mod((uint64_t) val * other.val);
        return *this;
    }
 
    mod_int& operator/=(const mod_int &other) {
        return *this *= other.inv();
    }
 
    friend mod_int operator+(const mod_int &a, const mod_int &b) { return mod_int(a) += b; }
    friend mod_int operator-(const mod_int &a, const mod_int &b) { return mod_int(a) -= b; }
    friend mod_int operator*(const mod_int &a, const mod_int &b) { return mod_int(a) *= b; }
    friend mod_int operator/(const mod_int &a, const mod_int &b) { return mod_int(a) /= b; }
 
    mod_int& operator++() {
        val = val == MOD - 1 ? 0 : val + 1;
        return *this;
    }
 
    mod_int& operator--() {
        val = val == 0 ? MOD - 1 : val - 1;
        return *this;
    }
 
    mod_int operator++(int32_t) { mod_int before = *this; ++*this; return before; }
    mod_int operator--(int32_t) { mod_int before = *this; --*this; return before; }
 
    mod_int operator-() const {
        return val == 0 ? 0 : MOD - val;
    }
 
    bool operator==(const mod_int &other) const { return val == other.val; }
    bool operator!=(const mod_int &other) const { return val != other.val; }
 
    mod_int inv() const {
        return mod_inv(val);
    }
 
    mod_int pow(long long p) const {
        assert(p >= 0);
        mod_int a = *this, result = 1;
 
        while (p > 0) {
            if (p & 1)
                result *= a;
 
            a *= a;
            p >>= 1;
        }
 
        return result;
    }
 
    friend ostream& operator<<(ostream &stream, const mod_int &m) {
        return stream << m.val;
    }
    friend istream& operator >> (istream &stream, mod_int &m) {
        return stream>>m.val;   
    }
};
#define NCR
mod_int fact[N],inv[N],pre[N];
void init(int n=N){
	fact[0]=inv[0]=inv[1]=1;
	pre[0] = 1,pre[1] = 2;
	rep(i,1,N)fact[i]=i*fact[i-1];
	rep(i,2,N)inv[i]=fact[i].inv(),pre[i] = pre[i - 1] + inv[i];
}
mod_int C(int n,int r){
	if(r>n || r<0)return 0;
	return fact[n]*inv[n-r]*inv[r];
}


const int maxn=200005;
int ctree[maxn];
int sz[maxn];
map<int,vector<int>>mp[maxn];
map<int,vector<int>>mp2[maxn];
/**** CENTROID DECOMPOSITION****/
void dfs1(int u,int par){
	 sz[u]=1;
	 temp++;
	 for(auto i:g[u]){
	 	if(i!=par){
		            dfs1(i,u);
		            sz[u]+=sz[i];
	 	}
	 }
}
int dfs2(int u,int par){
	 for(auto i:g[u]){
	 	if(i!=par && sz[i]>temp/2){
             		return dfs2(i,u);
	 	}
	 }
	 return u;
}

void dfs3(int u,int par,int centroid,int depth,int ppar){
	mp[centroid][a[u]].push_back(depth);
	if(ppar != -1){
		mp2[centroid][a[u]].push_back(dis(ppar,u));
	}
	for(auto i:g[u]){
		if(i != par){
			dfs3(i,u,centroid,depth + 1,ppar);
		}
	}
}

void decompose(int u,int par){
   temp=0;
   dfs1(u,u);
   int centroid=dfs2(u,u);
   dfs3(centroid,centroid,centroid,0,par);


   for(auto &i:mp[centroid])sort(all(i.y));
   for(auto &i:mp2[centroid])sort(all(i.y));


   ctree[centroid] = par;
   for(auto i:g[centroid]){
   	  g[i].erase(centroid);
   	  decompose(i,centroid);
   } 
   g[centroid].clear();
}
// void get(){
//     int n; cin >> n;;
//     vector<mod_int> pw(n+1,1);
//     for(int i=1;i<=n;i++){
//         cin>>a[i];
//         pw[i] = 2*pw[i-1];
//         vec[a[i]].push_back(i);
//     }
// }
int solve(){
 		int n; cin >> n;
 		vector<mod_int> pw(n + 1,1);
 		for(int i = 1; i <= n; i++){
 			cin >> a[i];
 			pw[i] = 2*pw[i - 1];
 			vec[a[i]].push_back(i);
 		}
 		for(int i = 2; i <= n; i++){
 			int u,v; cin >> u >> v;
 			g[u].insert(v);
 			g[v].insert(u);
 		}
 		for(int i = 2; i <= 2*n; i++){
 			LOG[i] = LOG[i/2] + 1;
 		}

 		dfs(1,1);
 		for(int x = 1; x <= 20; x++){
 			for(int i = 1; i + (1 << (x - 1)) < 2*n; i++){
 				st[x][i] = min(st[x - 1][i],st[x - 1][i + (1 << (x - 1))]);
 			}
 		}
 		decompose(1,-1);

 		
 		auto get = [&](vector<int>&vec,int j){
 			return upper_bound(all(vec),j) - vec.begin();
 		};

 		

 		


 		auto query = [&](int u,int val,int r){
 			int res = 0;
 			int x = u;
 			while(u > 0){
 				int k = r - dis(x,u);
 				if(k >= 0){
 					res += get(mp[u][val],k);
 				}

 				int v = ctree[u];
 				if(v == -1)break;
 				k = r - dis(v,x);
 				if(k >= 0){
 					res -= get(mp2[u][val],k);	
 				}
 				u = v;
 			}
 			return res;
 		};	


 		int q; cin >> q;
 		rep(i,0,q){
 			int x,r; cin >> x >> r;
 			vector<int> cnts;
 			int val = a[x];
 			while(true){
 				int cnt = query(x,val,r);
 				cnts.push_back(cnt);
 				if(val == 1)break;
 				val /= lp[val];
 			}
 			cnts[0]--;
 			
 			mod_int ans = fact[cnts[0]]*(pre[cnts[0]]);
 			mod_int val2 = ans;
 			for(int i = 1; i < cnts.size(); i++){
 				if(cnts[i] == 0)break;
 				val2 *= (fact[cnts[i]]*pre[cnts[i]] - 1);
 				ans = ans + val2;
 			}
 			cout << ans << endl;
 		}

 return 0;
}
void maximum(int a,int b){
    if(a>b)
    cout<<"a";
    else if(b>a)
    cout<<"b";
    else
    cout<<"a==b";
}
signed main(){
    ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    //freopen("input.txt", "r", stdin);
    //freopen("output.txt", "w", stdout);
    #ifdef SIEVE
    sieve();
    #endif
    #ifdef NCR
    init();
    #endif
    int t=1;//cin>>t;
    while(t--){solve();}
    // int test_cases;
    // cin>>test_cases;
    // for(int zzz=1;zzz<=test_cases;zzz++)
    // solve();
    return 0;
}

// int main(){
//     ios_base::sync_with_stdio(false),cin.tie(false),cout.tie(false);
//     freopen("input.txt","r",stdin);
//     freopen("output.txt","w",stdout);
//     #ifdef SIEVE
//     sieve();
//     #endif
//     #ifdef NCR
//     init();
//     #endif
//     int t=1;
//     cin>>t;
//     while(t--){solve();}
//     int test_cases;
//     cin>>test_cases;
//     for(int zzz=1;zzz<test_cases;zzz++)
// }
