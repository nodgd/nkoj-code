#include <bits/stdc++.h>
#define ll long long
#define mp make_pair
#define fi first
#define se second
#define pb push_back
#define vi vector<int>
#define pi pair<int, int>
#define mod 1000000007
#define db double
template<typename T> bool chkmin(T &a, T b){return (b < a) ? a = b, 1 : 0;}
template<typename T> bool chkmax(T &a, T b){return (b > a) ? a = b, 1 : 0;}
ll ksm(ll a, ll b) {if (b == 0) return 1; ll ns = ksm(a, b >> 1); ns = ns * ns % mod; if (b & 1) ns = ns * a % mod; return ns;}
using namespace std;
const int maxn = 200005;
int x[maxn], y[maxn];
pair<db, int> cs[maxn];
int n;
db res[maxn];
const int N = 79;
db r[N], t[N];
const db d = 2 * acos(-1.0) / (N);

db ans[maxn];
int main() {
    cin >> n;
    for (int i = 1; i <= n; i++)
        scanf("%d%d", &x[i], &y[i]);
    for (int i = 0; i < N; i++)
        r[i] = cos(d * i), t[i] = sin(d * i);
    db mn = 1e9, mx = -1e9;
    for (int i = 0; i < N * N; i++) {
        db cr = (d / N) * i;
        db u = cos(cr), v = sin(cr);
        db res = 0;
        for (int j = 0; j < N; j++)
            res += abs(u * r[j] + v * t[j]);
        chkmax(mx, res), chkmin(mn, res);
    }
    db mid = (mx + mn) / 2;
    for (int i = 0; i < N; i++) {
        for (int j = 1; j <= n; j++)
            cs[j] = mp(x[j] * r[i] + y[j] * t[i], j);
        sort(cs + 1, cs + n + 1);
        db sum = 0;
        for (int i = 1; i <= n; i++)
            sum += cs[i].fi;
        db cur = 0;
        for (int i = 1; i <= n; i++) {
            int id = cs[i].se;
            db nr = sum - (2 * cur) - (n - 2 * i + 2) * cs[i].fi; 
            cur += cs[i].fi;
            ans[id] += nr;
        }
    }
    for (int i = 1; i <= n; i++) {
        ans[i] /= mid;
        printf("%.10lf\n", ans[i]);
    }
    return 0;
}