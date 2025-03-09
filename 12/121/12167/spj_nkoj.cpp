#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <queue>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void quitf(int sco, const char* rep) {
    printf("%d\n", sco);
    printf("%s\n", rep);
    exit(0);
}

const int MAX_N = 200000 + 5;

int N, ans, Ans;
int al[MAX_N], ar[MAX_N], b[MAX_N << 1];
char af[MAX_N];

namespace nkoj9438_william555 {
    #define ll long long
    const int N = 500005;
    using namespace std;
    struct node{ll a,b,c;}p[N];
    struct node2{
        ll x,val,id;
        bool operator<(const node2& a)const{
            return a.x>x;
        }
    };
    priority_queue<node2> que;
    vector<node2> ins[N];
    ll n,m,i,j,a[N],mx,b[N],lim[N],ans[N];
    int solve(){
        n=5e5,m=::N;//m=read();
        for(i=1;i<=m;i++){
            //p[i].a=read(),p[i].b=read(),p[i].c=1;
            p[i].a=::al[i],p[i].b=::ar[i],p[i].c=1;
            a[p[i].a]+=p[i].c,a[p[i].b+1]-=p[i].c;
            ins[p[i].a].push_back((node2){p[i].b,p[i].c,i});
        }
        for(i=1;i<=n;i++) a[i]+=a[i-1];
        for(i=1;i<=n;i++) mx=max(mx,a[i]);
        auto check=[&](ll limit,ll cnt) -> bool {
            for(i=1;i<=n;i++) lim[i]=(a[i]+cnt-limit+1)/2,b[i]=0;
            while(que.size()) que.pop();
            for(i=1;i<=n;i++){
                for(j=0;j<ins[i].size();j++) que.push(ins[i][j]);
                b[i]+=b[i-1],lim[i]+=b[i];
                while(lim[i]>0){
                    if(!que.size()||!cnt||que.top().x<i) return 0;
                    node2 now=que.top();que.pop();
                    ll t=min(cnt,now.val);
                    cnt-=t,now.val-=t,b[i]-=t,b[now.x+1]+=t,lim[i]-=t;
                    if(now.val) que.push(now);
                }
            }
            return 1;
        };
        ll l=0,r=mx;
        while(l<r){
            ll mid=(l+r)/2;
            if(check(mid,mx-mid)||check(mid,mx-mid+1)) r=mid;
            else l=mid+1;
        }
        return l;
    }
}

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    fscanf(fin, "%d", &N);
    for (int i = 1; i <= N; i ++) {
        fscanf(fin, "%d%d", &al[i], &ar[i]);
    }

    if (fscanf(fout, "%d", &ans) != 1) {
        quitf(0, "invalid output, line 1");
    }
    if (fscanf(fout, "%s", af + 1) != 1 || strlen(af + 1) != N) {
        quitf(0, "invalid output, line 2");
    }
    if (fscanf(fout, "%*s") != -1) {
        quitf(0, "extra output");
    }

    Ans = nkoj9438_william555::solve();
    if (ans != Ans) {
        printf("ans=%d, Ans=%d\n", ans, Ans);
        quitf(0, "wrong answer, line 1");
    }
    for (int i = 1; i <= N; i ++) {
        if (af[i] == '1') {
            b[al[i]] ++;
            b[ar[i] + 1] --;
        } else {
            b[1] ++;
            b[al[i]] --;
            b[ar[i] + 1] ++;
        }
    }
    for (int i = 1; i <= N << 1; i ++) {
        b[i] += b[i - 1];
        if (b[i] > ans) {
            quitf(0, "wrong answer, line 2");
        }
    }
    quitf(1, "ok");
    return 0;
}