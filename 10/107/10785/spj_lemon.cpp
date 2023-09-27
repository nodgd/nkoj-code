#include <bits/stdc++.h>

using namespace std;

FILE *fin, *fout, *fsco, *frep;
int full_score;
char buf[1 << 20];
void quitf(int sco, const char* rep) {
    fprintf(fsco, "%d\n", sco);
    fprintf(frep, "%s\n", rep);
    exit(0);
}

namespace Eval_CPP {
    #define rep(i,a,b) for(int i=int(a),_=int(b);i<=_;++i)
    #define per(i,a,b) for(int i=int(a),_=int(b);i>=_;--i)
    typedef long long ll;
    const ll inf=ll(1e15)+1;
    struct node{
        int len;ll cnt;
        node(int len=0,ll cnt=1):len(len),cnt(cnt){}
        node F(){return node{len+1,cnt};}
        node operator+(node o){
            if(len==o.len)return node{len,min(inf,cnt+o.cnt)};
            return len>o.len?*this:o;
        }
    };
    const int N=1e4+10;
    int n,m,a[N][2],b[N][2];
    char s[N],t[N];
    node dp[3][N];
    void init(char *s,int a[N][2],int &n){
        n=strlen(s+1);
        rep(i,1,n){
            rep(j,0,1)a[i][j]=a[i-1][j];
            a[i][s[i]-'0']=i;
        }
    }
    pair<ll,int> main(){
        // scanf("%s%s",s+1,t+1);
        init(s,a,n);
        init(t,b,m);
        rep(i,1,n){
            rep(j,0,m)dp[s[i]-'0'][j]=dp[2][j],dp[2][j]=node();
            rep(k,0,1)if(a[i][k])rep(j,1,m)if(b[j][k])dp[2][j]=dp[2][j]+dp[k][b[j][k]-1].F();
        }
        return make_pair(dp[2][m].cnt, dp[2][m].len);
        // cout<<"cnt="<<dp[2][m].cnt<<",len="<<dp[2][m].len<<endl;
    }
}

long long K;
int L;

int main(int argc, char* argv[]) {
    fin = fopen(argv[1], "r");
    fout = fopen(argv[2], "r");
    full_score = atoi(argv[4]);
    fsco = fopen(argv[5], "w");
    frep = fopen(argv[6], "w");

    fscanf(fin, "%lld%d", &K, &L);
    fclose(fin);

    auto read_string = [] (char str[]) {
        if (fscanf(fout, "%s", buf) != 1) {
            quitf(0, "read line failed");
        }
        int n = strlen(buf);
        if (n > L) {
            quitf(0, "length > L");
        }
        for (int i = 0; i < n; i ++) {
            str[i + 1] = buf[i];
            if (buf[i] < '0' || buf[i] > '1') {
                quitf(0, "neither '0' nor '1'");
            }
        }
    };
    read_string(Eval_CPP::s);
    read_string(Eval_CPP::t);
    if (fscanf(fout, "%s", buf) != -1) {
        quitf(0, "extra output");
    }

    auto res = Eval_CPP::main();
    if (res.first != K) {
        quitf(0, "wrong answer, cnt != K");
    }
    quitf(full_score, "ok");
    return 0;
}