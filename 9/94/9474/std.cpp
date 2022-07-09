#include "bits/stdc++.h"
#define ll          long long
#define pb          push_back
#define ppb         pop_back
#define endl        '\n'
#define pii         pair<ll int,ll int>
#define vi          vector<ll int>
#define pqi         priority_queue<ll>
#define pqd         priority_queue<ll,vi,greater<ll>>
#define all(a)      (a).begin(),(a).end()
#define F           first
#define S           second
#define sz(x)       (ll int)x.size()
#define hell        1000000007
#define rep(i,a,b)  for(ll int i=a;i<b;i++)
#define lbnd        lower_bound
#define ubnd        upper_bound
#define bs          binary_search
#define mp          make_pair
#define ppii        3.141592653
using namespace std;

#define N 100005
// bool prime[10000001];
// vi v;
// int d[10000001];
// void sieve()
// {
//     memset(d, -1, sizeof(d));
//     d[0]=1;
//     d[1]=1;
//     prime[0]=true;
//     prime[1]=true;
//     for(ll i=2;i<=10000000;i++)
//     {
//         d[i]=i;
//         if(prime[i]==false)
//         {
//             v.pb(i);
//             // cnt[i] = cnt[i-1]+1;
//             for(ll j=i*i;j<=10000000;j+=i){
//                 prime[j]=true;
//                 d[j]=i;
//             }
//         }
//     }
// }
ll gcd(ll a,ll b)
{
    if(b==0)
        return a;
    return gcd(b,a%b);
}
ll powx(ll a,ll p)
{
    ll ans=1;
    while(p>0)
    {
        if(p%2!=0)
            ans*=a;
        a*=a;
        p/=2;
    }
    return ans;
}
vector<pii> adj[2*N];
int main()  
{
#ifdef yash_mittal
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
#endif
    ios_base::sync_with_stdio(false);
    cin.tie(NULL); cout.tie(NULL);
    int n,m;
    cin>>n>>m;
    map<pii,int> mp;
    for(int i=0;i<m;i++)
    {
        int a,b,c;
        cin>>a>>b>>c;
        mp[{a,b}] = i+1;
        mp[{b,a}] = i+1;
        adj[a].pb({b,c});
        adj[b].pb({a,c});
    }
    vi dis(n+1,1e15);
    priority_queue<pii,vector<pii>,greater<pii>> q;
    q.push({0,1});
    int par[n+1] = {0};
    while(!q.empty())
    {
        ll d = q.top().F;
        ll x = q.top().S;
        q.pop();
        if(dis[x]<d)
            continue;
        for(auto i:adj[x])
        {
            if(d+i.S<dis[i.F])
            {
                dis[i.F] = d+i.S;
                q.push({dis[i.F],i.F});
                par[i.F] = x;
            }
        }
    }
    for(int i=2;i<=n;i++)
    {
        cout<<mp[{i,par[i]}]<<" ";
    }
    return 0;
}