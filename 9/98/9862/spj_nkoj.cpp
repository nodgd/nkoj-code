#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <bitset>

using namespace std;

void judge_exit(int sco, const char* rep) {
    printf("%d\n", sco);
    // printf("%s\n", rep);
    exit(0);
}

const int BUFFER_SIZE = 1 << 20;
struct Reader {
    char rb[BUFFER_SIZE], *rp, *rt, reof;
    FILE *rf;
    Reader(const char* file_name) {
        rp = rt = rb;
        reof = 0;
        rf = fopen(file_name, "r");
        if (!rf) judge_exit(0, "file error");
    }
    ~Reader() {
        fclose(rf);
    }

    inline char read_char() {
        if (rp == rt) {
            if (reof) return (char)-1;
            rt = rb + fread(rb, 1, BUFFER_SIZE, rf), rp = rb;
            reof |= rt == rb;
            if (reof) return (char)-1;
        }
        return *rp ++;
    }
    inline long long read_longlong() {
        long long x = 0;
        char ch = 0, flag = 0;
        while ((ch = read_char()) != '-' && (ch < '0' || ch > '9')) {
            if (reof) judge_exit(0, "read_longlong failed");
        }
        if (ch == '-') flag = 1, ch = read_char();
        while (ch >= '0' && ch <= '9') {
            x = x * 10 + (ch - '0');
            ch = read_char();
        }
        return flag ? -x : x;
    }
    inline long long read_longlong(long long l, long long r) {
        long long x = read_longlong();
        if (x < l || x > r) judge_exit(0, "read_longlong out of range");
        return x;
    } 
    inline int read_int() {
        return read_longlong();
    }
    inline int read_int(int l, int r) {
        return read_longlong(l, r);
    }
    inline int read_string(char* s, int max_length = INT_MAX) {
        char ch = 0, *s0 = s;
        while ((ch = read_char()) <= ' ') {
            if (reof) judge_exit(0, "read_string failed");
        }
        while (ch > ' ') {
            *s ++ = ch;
            if (s - s0 == max_length) break;
            ch = read_char();
        }
        return s - s0;
    }
    inline void read_eof() {
        char ch = 0;
        while ((ch = read_char()) <= ' ' && !reof);
        if (!reof) judge_exit(0, "read_eof failed");
    }
} fin("input.txt"), fout("output.txt");

typedef long long i64;
const int MAX_N = 2000 + 5;
const int MAX_M = 2000 * 2000 + 5;

int T, N, M;
i64 row[MAX_N], col[MAX_N];
struct Condition {
    int x, y, z;
} b[MAX_M];
i64 a[MAX_N][MAX_N];

namespace william555_code {
    typedef long long ll;
    const int N=2005,inf=2e9,M=N*N;
    int n,m;
    ll a[N],b[N],c[N][N],s[N];
    int cnt[N],id[N];
    bitset<N> mark[N],now;
    int lst[N],to[M],nxt[M],len[M],ec;
    inline void ae(int x,int y,int z){
        to[++ec]=y,nxt[ec]=lst[x],len[ec]=z,lst[x]=ec;
    }
    int vis[N];
    void dfs(int x){
        vis[x]=1;
        for(int i=lst[x];i;i=nxt[i]){
            int y=to[i];
            if(vis[y])continue;
            dfs(y);
            if(s[y]!=a[y]){
                ll d=a[y]-s[y];
                s[y]+=d,c[y][len[i]]+=d;
                s[x]-=d,c[x][len[i]]-=d;
            }
        }
    }
    bool solve(){
        n=::N,m=::M;
        ll s1=0,s2=0;
        for(int i=1;i<=n;i++)a[i]=::row[i],s1+=a[i];
        for(int i=1;i<=n;i++)b[i]=::col[i],s2+=b[i];
        for(int i=1;i<=n;i++)mark[i].set(),mark[i][0]=0;
        for (int i=1;i<=m;i++) {
            int x=::b[i].x,y=::b[i].y,z=::b[i].z;
            mark[x][y]=0;c[x][y]=z;
        }
        if(s1!=s2)return 0;
        for(int i=1;i<=n;i++){
            ll sum=0;int lst=0;
            for(int j=1;j<=n;j++){
                if(mark[j][i])lst=j,c[j][i]=0;
                else sum+=c[j][i];
            }
            if(lst==0&&sum!=b[i])return 0;
            c[lst][i]=b[i]-sum;
        }
        for(int i=1;i<=n;i++){
            s[i]=0;
            for(int j=1;j<=n;j++){
                s[i]+=c[i][j];
            }
        }
        ec=0;
        for(int i=1;i<=n;i++)lst[i]=0,vis[i]=0;
        for(int i=1;i<=n;i++){
            for(int j=i+1;j<=n;j++){
                now=mark[i]&mark[j];
                int p=now._Find_first();
                if(p<=n)ae(i,j,p),ae(j,i,p);
            }
        }
        for(int i=1;i<=n;i++){
            dfs(i);
            if(s[i]!=a[i])return 0;
        }
        return 1;
    }
}

int main() {
    T = fin.read_int();
    for (int tid = 1; tid <= T; tid ++) {
        N = fin.read_int(), M = fin.read_int();
        for (int i = 1; i <= N; i ++) {
            row[i] = fin.read_longlong();
        }
        for (int i = 1; i <= N; i ++) {
            col[i] = fin.read_longlong();
        }
        for (int i = 1; i <= M; i ++) {
            b[i].x = fin.read_int();
            b[i].y = fin.read_int();
            b[i].z = fin.read_int();
        }
        int Ans = william555_code::solve();
        // fprintf(stderr, "tid=%d, N=%d,M=%d, Ans=%d\n", tid, N, M, Ans);

        static char res[100], buf[1000];
        const char yes[20] = "Botany!", no[20] = "NoSolution!";
        int res_len = fout.read_string(res, 100 - 1);
        res[res_len] = 0;
        if (strcmp(res, Ans ? yes : no)) {
            sprintf(buf, "Case %d: wrong answer yes/no", tid);
            judge_exit(0, buf);
        }
        if (Ans) {
            for (int i = 1; i <= N; i ++) {
                for (int j = 1; j <= N; j ++) {
                    a[i][j] = fout.read_longlong();
                    row[i] -= a[i][j], col[j] -= a[i][j];
                }
            }
            for (int i = 1; i <= N; i ++) {
                if (row[i]) {
                    sprintf(buf, "Case %d: wrong answer row_sum", tid);
                    judge_exit(0, buf);
                }
                if (col[i]) {
                    sprintf(buf, "Case %d: wrong answer col_sum", tid);
                    judge_exit(0, buf);
                }
            }
            for (int i = 1; i <= M; i ++) {
                if (a[b[i].x][b[i].y] != b[i].z) {
                    sprintf(buf, "Case %d: wrong answer a[i][j]", tid);
                    judge_exit(0, buf);
                }
            }
        }
    }
    fin.read_eof(), fout.read_eof();
    judge_exit(1, "ok");
    return 0;
}