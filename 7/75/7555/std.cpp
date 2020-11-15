#include <bits/stdc++.h>
using namespace std;
const int MAXN=10005;
const int MAXM=100005;
const int start=26;
const int base=27;
const int Log=16;
const long long mod=998244353;
char s[MAXN],t[MAXM];
int n,m;
struct FSM{
    long long val;
    long long len[MAXN][base][Log];
    int next[MAXN][base][Log];
    int last[base];
    int first[base];
    int cnt[base];
    int sz;
    int toInt(char c){
        if(c=='*')return 26;
        return c-'a';
    }
    void build(char *s){
        memset(last,-1,sizeof(last));
        memset(first,-1,sizeof(first));
        memset(cnt,0,sizeof(cnt));
        sz=strlen(s);
        for(int i=0;i<sz;++i){
            cnt[toInt(s[i])]++;
            cnt[start]++;
            if(first[toInt(s[i])]==-1){
                first[toInt(s[i])]=i+1;
            }
        }
        for(int i=0;i<base;++i){
            last[i]=first[i];
            next[0][i][0]=first[i];
            if(~first[i]){
                len[0][i][0]=first[i];
            }
        }
        next[0][start][0]=1;
        len[0][start][0]=1;
        for(int i=sz;i;--i){
            for(int j=0;j<base;++j){
                next[i][j][0]=last[j];
            }
            next[i][start][0]=i==sz?1:i+1;
            last[toInt(s[i-1])]=i;
            for(int j=0;j<base;++j){
                if(~next[i][j][0]){
                    len[i][j][0]=next[i][j][0]-i+sz*(next[i][j][0]<=i);
                }
            }
        }
        for(int i=1;i<Log;++i){
            for(int j=0;j<=sz;++j){
                for(int k=0;k<base;++k){
                    next[j][k][i]=next[next[j][k][i-1]][k][i-1];
                    len[j][k][i]=(len[j][k][i-1]+len[next[j][k][i-1]][k][i-1])%mod;
                }
            }
        }
    }
    long long solve(char *t){
        long long ret=0;
        int root=0;
        for(int l=0,r=0;t[l];l=r){
            do ++r;while(t[r]>='0'&&t[r]<='9');
            if(!cnt[toInt(t[l])])return -1;
            /*
            for(int i=l;i<r;++i){
                cout<<t[i];
            }
            cout<<endl;
            */
            if(l+1==r){
                ret=(ret+len[root][toInt(t[l])][0])%mod;
                root=next[root][toInt(t[l])][0];
            }
            else{
                long long turns=0;
                long long less=0;
                for(int i=l+1;i<r;++i){
                    turns=(turns*10+(less*10+t[i]-'0')/cnt[toInt(t[l])])%mod;
                    less=(less*10+t[i]-'0')%cnt[toInt(t[l])];
                }
                //cout<<turns<<" "<<less<<endl;
                if(less==0){
                    turns=(turns+(mod-1))%mod;
                    less=cnt[toInt(t[l])];
                }
                ret=(ret+turns*sz%mod)%mod;
                for(int i=0;less;++i,less>>=1){
                    if(less&1){
                        ret=(ret+len[root][toInt(t[l])][i])%mod;
                        root=next[root][toInt(t[l])][i];
                    }
                }
            }
        }
        return ret;
    }
    void debug(){
        cout<<"size: "<<sz<<endl;
        cout<<"cnt------------------"<<endl;
        for(int i=0;i<base;++i){
            cout<<cnt[i]<<" ";
        }
        cout<<endl;
        cout<<"next-----------------"<<endl;
        for(int i=0;i<=sz;++i){
            for(int j=0;j<base;++j){
                cout<<next[i][j][0]<<" ";
            }
            cout<<endl;
        }
        cout<<endl;
        cout<<"len-----------------"<<endl;
        for(int i=0;i<=sz;++i){
            for(int j=0;j<base;++j){
                cout<<len[i][j][0]<<" ";
            }
            cout<<endl;
        }
        cout<<endl;
    }
}fsm;
int main() {
    //freopen("10.in","r",stdin);
    //freopen("10.out","w",stdout);
    scanf("%s",s);
    fsm.build(s);
    //fsm.debug();
    scanf("%d",&n);
    for(int i=1;i<=n;++i){
        scanf("%s",t);
        assert(strlen(t)<=100000);
        printf("%lld\n",fsm.solve(t));
    }
    return 0;
}

