#include <bits/stdc++.h>
using namespace std;

#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;
   
#define int long long 
#define pb push_back
#define S second
#define F first
#define f(i,n) for(int i=0;i<n;i++)
#define fast ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0)
#define vi vector<int>
#define pii pair<int,int>
#define all(x) x.begin(),x.end()

#define ordered_set tree<pii, null_type,less<pii>, rb_tree_tag,tree_order_statistics_node_update>

const int MOD = 1e9 + 7;

const int N = 1e5 + 10;
const int Q = 1e4 + 10;

vector<int> g[N];
bool vis[N];
int n,q;
int b[N];

int s[N];

int last_div[N]; // f(x) : largest divisor not equal to x 

vector< pair<pii,pii> > go[N]; //go[i] contains queries ; [[distance , value],[index,count]]

vector<pii> c_vals[Q]; //For each query, store {value , count} after computing go

int sz[N]; //size of the centroid subtree
ordered_set dep[N]; //dep[i] is multiset of depths w.r.t centroid having value i 
int nn; //number of nodes in the centroid subtree
 
void pre()
{
    //compute largest divisor
    for(int i=1;i<N;i++)
    {
        for(int j=i+i;j<N;j+=i)
        {
            last_div[j] = max(last_div[j] , i);
        }
    }
    
    last_div[1] = 1;
    
    //compute s array
    s[0] = 1;
    s[1] = 2;
    
    for(int i=2;i<N;i++) 
    {
        s[i] = (1 + (i*s[i-1]))%MOD;
    }    

    for(int i=0;i<N;i++) assert(s[i] != 0);
    
    for(int i=0;i<N;i++) s[i]--;
}
    
 
//---------------Centroid Decomposition-------------------------
//reference : https://www.codechef.com/viewsolution/7402256
 
//To find sizes of nodes
void dfs1(int node,int par)
{
   sz[node] = 1;
   nn++;
    
   for(auto x : g[node])
       if(!vis[x] && x != par) dfs1(x,node),sz[node]+=sz[x];
}
 
//Find centroid from the sizes
int dfs2(int node,int par)
{
    for(auto x : g[node])
        if(!vis[x] && x != par && sz[x] > (nn/2)) return dfs2(x,node);
        
	return node;
}
 
//Add/Remove the data of the distances  
void dfs3(int node,int par,int dist,int ad)
{
    nn++;
    
    if(ad == 1)
    {
        dep[b[node]].insert({dist,node});
    }
    else
    {
        dep[b[node]].erase({dist,node});
    }
    
    for(auto x : g[node])
        if(!vis[x] && x != par) dfs3(x,node,dist+1,ad);
}
 
//Add/Remove the answers to the nodes
void dfs4(int node,int par,int dist,int ad)
{
    for(auto & x : go[node])
    {
        x.S.S += dep[x.F.S].order_of_key({x.F.F + 1 - dist,-1})*ad;
    }
    
    for(auto x : g[node])
        if(!vis[x] && x != par) dfs4(x,node,dist+1,ad);
}
 
//Main centroid decomposition function
void decompose(int root)
{
	nn = 0;
    dfs1(root,root);
    
    int centroid = dfs2(root,root);
   
    //add for all and calculate for all
    nn = 0;
    dfs3(centroid,-1,0,1);
    dfs4(centroid,-1,0,1);
    dfs3(centroid,-1,0,-1);
    
    //now remove the repeated things for subtrees
    for(auto x : g[centroid])
    {
        if(vis[x]) continue;
        
        nn = 1;
        dfs3(x,centroid,1,1);
        dfs4(x,centroid,1,-1);
        dfs3(x,centroid,1,-1);
    }
    
    vis[centroid] = 1;
    
    //remove centroid from the tree and recurse
    for(auto x : g[centroid])
        if(!vis[x]) decompose(x);
}

//number of ways to form valid sequence and where we can select 0 elements as well
int get_ways(vector<pii> & c_vals,int ee)
{
   if(c_vals.empty()) return 1; 
    
   if(ee != c_vals.back().F && c_vals.back().S == 0) return 1;
   else if(ee == c_vals.back().F && c_vals.back().S == 0)
   {
       c_vals.pop_back();
       return get_ways(c_vals,ee);
   }
    
   int res = s[c_vals.back().S];

   if(ee == c_vals.back().F)
   {
       c_vals.pop_back();
       res = (res + 1)*get_ways(c_vals,ee);
   }
   else
   {
       c_vals.pop_back();
       res = 1 + (res*get_ways(c_vals,ee));
   }
    
   res %= MOD;
    
   return res;
}

signed main()
{
    fast;
    
    pre();
    
    cin >> n;
    
    for(int i=1;i<=n;i++) cin >> b[i];
    
    int u,v;
    
    f(i,n-1)
    {
        cin >> u >> v;
        g[u].pb(v);
        g[v].pb(u);
    }
    
    cin >> q;
    
    f(i,q)
    {
        cin >> u >> v;
        
        int val = b[u];
        
        while(val != 1)
        {
            go[u].push_back({{v,val},{i,0}});
            val = last_div[val];
        }
        
        go[u].push_back({{v,val},{i,0}});
    }
    
    decompose(1);
    
    for(int i=1;i<=n;i++)
    {
        for(auto x : go[i])
        {
            c_vals[x.S.F].pb({x.F.S,x.S.S});
        }
    }
    
    for(int i=0;i<q;i++)
    {
        sort(all(c_vals[i]));
        
        c_vals[i].back().S--;
        
        cout << get_ways(c_vals[i] , c_vals[i].back().F)  << '\n';
    }
}