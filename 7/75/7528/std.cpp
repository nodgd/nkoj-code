#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define forn(i,n) for(int i=0;i<n;i++)
#define for1(i,n) for(int i=1;i<=n;i++)
#define IO ios::sync_with_stdio(false);cin.tie(0)
const int maxn = 2e3+5;
const int maxm = 1e5+5;
int res[maxm],color[maxn][maxn],pos[maxn][maxn],tot = 1;
vector<pair<int,int> >a(maxm);
void dfs(int u,int v,int now,int pre){
    if(now==pre) {
        color[u][now] = v,color[v][now] = u;
        return;
    }
    int vv = color[v][now];
    color[u][now] = v,color[v][now] = u;
    if(!vv) color[v][pre] = 0;
    else dfs(v,vv,pre,now);
}
int main(){
    IO;
    int aa,bb,m;cin>>aa>>bb>>m;
    forn(i,m){
        int u,v;cin>>u>>v;
        u+=1000;
        a[i] = {u,v};
        pos[u][v] = i;
    }   
    int ans = 0;
    forn(i,m){
        int cnt1 = 1,cnt2 = 1,u = a[i].first,v = a[i].second;
        while(color[u][cnt1]) cnt1++;
        while(color[v][cnt2]) cnt2++;
        ans =  max({ans,cnt1,cnt2});
        //cerr<<"@!#!@#@!#    "<<u<<' '<<v<<' '<<cnt1<<' '<<cnt2<<'\n';
        dfs(u,v,cnt1,cnt2);
        /*for1(j,m) {
            int u = a[j].first,v = a[j].second;
            for1(k,ans) cerr<<color[v][k]<<' ';
            cerr<<'\n';
        }*/
    }
    /*for1(i,m) {
        int u = a[i].first,v = a[i].second;
        for1(j,ans) cerr<<color[u][j]<<' ';
        cerr<<'\n';
    }*/
    /*
    for1(i,m) {
        int u = a[i].first,v = a[i].second;
        for1(j,ans) cerr<<color[v][j]<<' ';
        cerr<<'\n';
    }*/
    for1(i,aa){
        int x = 1000+i;
        for1(j,ans) if(color[x][j]) res[pos[x][color[x][j]]] = j;
    }
    cout << ans <<'\n';
    forn(i,m) cout <<res[i]<<' ';
    return 0;
}