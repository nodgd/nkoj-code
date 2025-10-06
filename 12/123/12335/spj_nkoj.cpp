#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void quitf(int sco, const char* rep) {
    printf("%d\n", sco);
    // printf("%s\n", rep);
    exit(0);
}

const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, fin), rp = rb, *rp ++) : *rp ++;
}
inline int read_int() {
    int x = 0;
    char ch = read_char(), flag = 0;
    while (ch != '-' && (ch < '0' || ch > '9')) {
        ch = read_char();
    }
    if (ch == '-') {
        flag = 1;
        ch = read_char();
    }
    for (x = 0; ch >= '0' && ch <= '9'; ch = read_char()) {
        x = x * 10 + (ch - '0');
    }
    return flag ? -x : x;
}

const int MAX_N = 100000 + 5;
const int MAX_M = 500000 + 5;
int N, M, e[MAX_M][3];
char f[MAX_N * 10];
const char g[5][5] = {"0101", "1001", "1101", "0000"};

namespace sd_training {
    constexpr int N(4e5+5),M(4e6+5);
    int hd[N],to[M],nxt[M],e_cnt;
    void addedge(int u,int v){
        to[++e_cnt]=v,nxt[e_cnt]=hd[u],hd[u]=e_cnt;
    }
    int dfn[N],low[N],dfn_cnt,st[N],tp,scc[N],scc_cnt;
    bool in[N];
    void DFS(int u) {
        dfn[u]=low[u]=++dfn_cnt;
        in[st[++tp]=u]=1;
        for(int e(hd[u]),v(to[e]);e;v=to[e=nxt[e]]) {
            if(!dfn[v]) {
                DFS(v);
                // low[u]=std::min(low[u],low[v]);
                if (low[u] > low[v]) low[u] = low[v];
            } else if(in[v]) {
                // low[u]=std::min(low[u],dfn[v]);
                if (low[u] > dfn[v]) low[u] = dfn[v];
            }
        }
        if(low[u]==dfn[u]) {
            ++scc_cnt;
            while(st[tp]^u)
                scc[st[tp]]=scc_cnt,in[st[tp--]]=0;
            scc[u]=scc_cnt,in[st[tp--]]=0;
        }
    }
    int main(void) {
        int n,m;
        // std::cin>>n>>m;
        n = :: N, m = ::M;
        for(int x,y,z;m;--m) {
            // std::cin>>x>>y>>z;
            x = ::e[m][0];
            y = ::e[m][1];
            z = ::e[m][2];
            if(z) {
                addedge(4*x-2,4*x-1);
                addedge(4*x,4*x-3);
                addedge(4*x-2,4*y);
                addedge(4*y-1,4*x-3);
                addedge(4*y-3,4*x-1);
                addedge(4*x,4*y-2);
                addedge(4*y-3,4*y);
                addedge(4*y-1,4*y-2);
            } else {
                addedge(4*x-3,4*y-3);
                addedge(4*y-2,4*x-2);
                addedge(4*x-1,4*y-1);
                addedge(4*y,4*x);
            }
        }
        for(int i(1);i<=4*n;++i) {
            if(!dfn[i]) DFS(i);
        }
        for(int i(1);i<=2*n;++i) {
            if(scc[2*i-1]==scc[2*i]) {
                return 0;
                // return puts("NO"),0;
            }
        }
        return 1;
        // puts("YES");
        // for(int i(1);i<=n;++i)
        //     if(scc[4*i-3]<scc[4*i-2])
        //         if(scc[4*i-1]<scc[4*i])
        //             putchar('C');
        //         else
        //             putchar('A');
        //     else
        //         if(scc[4*i-1]<scc[4*i])
        //             putchar('B');
        //         else
        //             putchar('D');
        // putchar('\n');
        // return 0;
    }
}

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    N = read_int(), M = read_int();
    for (int i = 1; i <= M; i ++) {
        e[i][0] = read_int();
        e[i][1] = read_int();
        e[i][2] = read_int();
    }
    if (fscanf(fout, "%s\n", buf) != 1) {
        quitf(0, "invalid output, line 1");
    }
    if (strcmp(buf, "YES") == 0) {
        if (fscanf(fout, "%s\n", f + 1) != 1 || strlen(f + 1) != N) {
            quitf(0, "invalid output, line 2");
        }
        for (int i = 1; i <= M; i ++) {
            int x = e[i][0], y = e[i][1];
            int z = g[f[x] - 'A'][f[y] - 'A'] - '0';
            if (z != e[i][2]) {
                quitf(0, "wrong answer, bad scheme");
            }
        }
    } else if (strcmp(buf, "NO") == 0) {
        if (sd_training::main()) {
            quitf(0, "wrong answer, expect 'YES'");
        }
    } else {
        quitf(0, "wrong answer, expect 'YES' or 'NO'");
    }
    if (fscanf(fout, "%*s") != -1) {
        quitf(0, "extra output");
    }
    quitf(1, "ok");
    return 0;
}