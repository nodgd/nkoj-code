#include <bits/stdc++.h> 
using namespace std; 
  
const int mxN=1e5; 
int n, m, q, d[mxN], anc[mxN][17], ds[mxN], de[mxN], dt, up[mxN][7], ct[mxN][17][11], ans[mxN]; 
vector<int> adj[mxN]; 
vector<array<int, 2>> ra; 
vector<array<long long, 2>> rb, ta[2][mxN]; 
vector<array<int, 3>> tq[mxN+1]; 
long long ft[mxN+1]; 
  
void dfs1(int u=0, int p=-1) { 
    ds[u]=dt++; 
    anc[u][0]=p; 
    for(int i=1; i<17; ++i) 
        anc[u][i]=~anc[u][i-1]?anc[anc[u][i-1]][i-1]:-1; 
    for(int v : adj[u]) { 
        if(v==p) 
            continue; 
        d[v]=d[u]+1; 
        dfs1(v, u); 
    } 
    de[u]=dt; 
} 
  
int lca(int u, int v) { 
    if(d[u]<d[v]) 
        swap(u, v); 
    for(int i=16; ~i; --i) 
        if(d[u]-(1<<i)>=d[v]) 
            u=anc[u][i]; 
    if(u==v) 
        return u; 
    for(int i=16; ~i; --i) { 
        if(anc[u][i]^anc[v][i]) { 
            u=anc[u][i]; 
            v=anc[v][i]; 
        } 
    } 
    return anc[u][0]; 
} 
  
void dfs2(int u=0, int p=-1) { 
    for(int v : adj[u]) { 
        if(v==p) 
            continue; 
        dfs2(v, u); 
        for(int j=0; j<7; ++j) 
            if(d[up[u][j]]>d[up[v][j]]) 
                up[u][j]=up[v][j]; 
    } 
} 
  
void dfs3(int u=0, int p=-1) { 
    for(int i=0; i<11; ++i) { 
        ct[u][0][i]=u; 
        for(int j=0; j<=min(i, 6); ++j) 
            if(d[ct[u][0][i]]>d[ct[up[u][j]][0][i-j]]) 
                ct[u][0][i]=ct[up[u][j]][0][i-j]; 
    } 
    for(int k=1; k<17; ++k) { 
        for(int i=0; i<6; ++i) { 
            ct[u][k][i]=u; 
            for(int j=0; j<6; ++j) 
                if(d[ct[u][k][i]]>d[ct[ct[u][k-1][i+j]][k-1][5-j]]) 
                    ct[u][k][i]=ct[ct[u][k-1][i+j]][k-1][5-j]; 
        } 
        for(int i=6; i<11; ++i) { 
            ct[u][k][i]=u; 
            for(int j=0; j<6; ++j) 
                if(d[ct[u][k][i]]>d[ct[ct[u][k-1][i+j-5]][k-1][10-j]]) 
                    ct[u][k][i]=ct[ct[u][k-1][i+j-5]][k-1][10-j]; 
        } 
    } 
    for(int v : adj[u]) 
        if(v^p) 
            dfs3(v, u); 
} 
  
pair<int, vector<int>> cq(int u, int v) { 
    pair<int, vector<int>> r=make_pair(0, vector<int>(11)); 
    for(int i=0; i<11; ++i) 
        r.second[i]=ct[u][0][i]; 
    for(int k=16; ~k; --k) { 
        vector<int> a=r.second; 
        for(int i=0; i<6; ++i) 
            for(int j=0; j<6; ++j) 
                if(d[a[i]]>d[ct[r.second[i+j]][k][5-j]]) 
                    a[i]=ct[r.second[i+j]][k][5-j]; 
        for(int i=6; i<11; ++i) 
            for(int j=0; j<6; ++j) 
                if(d[a[i]]>d[ct[r.second[i+j-5]][k][10-j]]) 
                    a[i]=ct[r.second[i+j-5]][k][10-j]; 
        if(d[a[5]]>d[v]) { 
            r.first+=1<<k; 
            r.second=a; 
        } 
    } 
    r.first*=5; 
    while(r.second.size()&&d[r.second.back()]<=d[v]) 
        r.second.pop_back(); 
    r.first+=r.second.size(); 
    reverse(r.second.begin(), r.second.end()); 
    if(r.second.size()>6) 
        r.second.resize(6); 
    return r; 
} 
  
void upd(int i, long long x) { 
    for(++i; i<=n; i+=i&-i) 
        ft[i]+=x; 
} 
  
long long qry(int i) { 
    long long r=0; 
    for(; i; i-=i&-i) 
        r+=ft[i]; 
    return r; 
} 
  
int main() { 
    ios::sync_with_stdio(0); 
    cin.tie(0); 
  
    cin >> n >> m >> q; 
    for(int i=1, u, v; i<n; ++i) { 
        cin >> u >> v, --u, --v; 
        adj[u].push_back(v); 
        adj[v].push_back(u); 
    } 
    dfs1(); 
    for(int i=0; i<n; ++i) 
        for(int j=0; j<7; ++j) 
            up[i][j]=i; 
    for(int a, b, c; m--; ) { 
        cin >> a >> b >> c, --a, --b; 
        int e=lca(a, b); 
        if(d[up[a][c]]>d[e]) 
            up[a][c]=e; 
        if(d[up[b][c]]>d[e]) 
            up[b][c]=e; 
        if(c) { 
            ta[c>3][ds[a]].push_back({ds[b], 1ll<<(c-1)%3*20}); 
            ta[c>3][ds[b]].push_back({ds[a], 1ll<<(c-1)%3*20}); 
        } 
    } 
    dfs2(); 
    memset(ct, -1, sizeof(ct)); 
    dfs3(); 
    for(int i=0, u, v; i<q; ++i) { 
        cin >> u >> v, --u, --v; 
        int w=lca(u, v); 
        pair<int, vector<int>> pu=cq(u, w), pv=cq(v, w); 
        if(pu.first>6e5||pv.first>6e5) { 
            ans[i]=-1; 
            continue; 
        } 
        ans[i]=pu.first+pv.first; 
        for(int j=0; j<pu.second.size(); ++j) { 
            for(int k=0; k<pv.second.size(); ++k) { 
                tq[ds[pv.second[k]]].push_back({ds[pu.second[j]], 1, (int)ra.size()}); 
                tq[ds[pv.second[k]]].push_back({de[pu.second[j]], -1, (int)ra.size()}); 
                tq[de[pv.second[k]]].push_back({ds[pu.second[j]], -1, (int)ra.size()}); 
                tq[de[pv.second[k]]].push_back({de[pu.second[j]], 1, (int)ra.size()}); 
                ra.push_back({i, pu.first+pv.first-j-k-2}); 
                rb.push_back({}); 
            } 
        } 
    } 
    for(int k : {0, 1}) { 
        memset(ft, 0, 8*n+8); 
        for(int i=0; i<n; ++i) { 
            for(auto p : ta[k][i]) 
                upd(p[0], p[1]); 
            for(auto p : tq[i+1]) 
                rb[p[2]][k]+=qry(p[0])*p[1]; 
        } 
    } 
    for(int i=0; i<ra.size(); ++i) { 
        int c=69; 
        if(rb[i][0]) 
            c=1+__builtin_ctzll(rb[i][0])/20; 
        else if(rb[i][1]) 
            c=4+__builtin_ctzll(rb[i][1])/20; 
        ans[ra[i][0]]=min(ra[i][1]+c, ans[ra[i][0]]); 
    } 
    for(int i=0; i<q; ++i) 
        cout << ans[i] << "\n"; 
}