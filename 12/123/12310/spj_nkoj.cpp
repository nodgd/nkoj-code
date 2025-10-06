#include <cstdio>
#include <cstdlib>
#include <cstring>
#include<algorithm>
#include <cassert>
#include <random>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void quitf(int sco, const char* rep) {
    printf("%d\n", sco);
    printf("%s\n", rep);
    exit(0);
}

const int MAX_N = 100000 + 5;

int T, N, M;
int ex[MAX_N], ey[MAX_N];

namespace rqoi031 {
    typedef unsigned int uint;
    constexpr int N{100000},M{100000};
    template<int N,int M>
    struct graph {
        struct edge {
            int v,w,next;
        };
        edge e[M+5];
        int en,last[N+5];
        constexpr void clear(const int &n) {
            std::fill(last+1,last+n+1,0),en=0;
        }
        constexpr void add_edge(const int &u,const int &v,const int &w) {
            e[++en]={v,w,last[u]},last[u]=en;
        }
        constexpr int &operator()(const int &u) {
            return last[u];
        }
        constexpr const int &operator()(const int &u) const {
            return last[u];
        }
        constexpr edge &operator[](const int &i) {
            return e[i];
        }
        constexpr const edge &operator[](const int &i) const {
            return e[i];
        }
    };
    std::mt19937 rng((random_device())());
    uint val[N+5];
    int u[M+5],v[M+5];
    uint hsh[M+5];
    int deg[N+5];
    graph<N,M> G0,G1;
    int vis[N+5];
    int solve() {
        int n,m;
        // scanf("%d%d",&n,&m);
        n = ::N, m = ::M;
        for(int i=1;i<=n;i++) {
            val[i]=rng();
        }
        std::fill(deg+1,deg+n+1,0);
        for(int i=1;i<=m;i++) {
            // scanf("%d%d",u+i,v+i);
            u[i] = ::ex[i], v[i] = ::ey[i];
            ++deg[u[i]],++deg[v[i]];
        }
        G0.clear(n),G1.clear(n);
        for(int i=1;i<=m;i++) {
            if(deg[u[i]]<deg[v[i]]||(deg[u[i]]==deg[v[i]]&&u[i]<v[i])) {
                G0.add_edge(u[i],v[i],i);
                G1.add_edge(v[i],u[i],i);
            }
            else {
                G0.add_edge(v[i],u[i],i);
                G1.add_edge(u[i],v[i],i);
            }
        }
        std::fill(vis+1,vis+n+1,0);
        std::fill(hsh+1,hsh+m+1,0);
        for(int u=1;u<=n;u++) {
            for(int i=G0(u);i;i=G0[i].next) {
                int &v{G0[i].v};
                vis[v]=G0[i].w;
            }
            for(int i=G1(u);i;i=G1[i].next) {
                int &v{G1[i].v};
                vis[v]=G1[i].w;
            }
            for(int i=G0(u);i;i=G0[i].next) {
                int &v{G0[i].v};
                for(int j=G0(v);j;j=G0[j].next) {
                    int &w{G0[j].v};
                    if(vis[w]!=0) {
                        hsh[G0[i].w]^=val[w];
                        hsh[G0[j].w]^=val[u];
                        hsh[vis[w]]^=val[v];
                    }
                }
            }
            for(int i=G0(u);i;i=G0[i].next) {
                int &v{G0[i].v};
                vis[v]=0;
            }
            for(int i=G1(u);i;i=G1[i].next) {
                int &v{G1[i].v};
                vis[v]=0;
            }
        }
        auto check([&](const int &u,const int &v,const int &w,const int &x,const int &y,const int &z)->bool {
            return (hsh[x]^val[w])!=(hsh[y]^val[u]);
        });
        auto test([&](const int &u,const int &v)->bool {
            for(int i=G0(u);i;i=G0[i].next) {
                int &w{G0[i].v};
                if(v==w) {
                    return true;
                }
            }
            for(int i=G1(u);i;i=G1[i].next) {
                int &w{G1[i].v};
                if(v==w) {
                    return true;
                }
            }
            return false;
        });
        auto find([&](const int &u,const int &v,const int &w)->int {
            for(int i=1;i<=n;i++) {
                if(i==u||i==v||i==w) {
                    continue;
                }
                if(test(i,u)&&test(i,v)&&!test(i,w)) {
                    return i;
                }
            }
            return 0;
        });
        for(int u=1;u<=n;u++) {
            for(int i=G0(u);i;i=G0[i].next) {
                int &v{G0[i].v};
                vis[v]=G0[i].w;
            }
            for(int i=G1(u);i;i=G1[i].next) {
                int &v{G1[i].v};
                vis[v]=G1[i].w;
            }
            for(int i=G0(u);i;i=G0[i].next) {
                int &v{G0[i].v};
                for(int j=G0(v);j;j=G0[j].next) {
                    int &w{G0[j].v};
                    if(vis[w]!=0) {
                        int &k{vis[w]};
                        if(check(u,v,w,i,j,k)||check(v,w,u,j,k,i)||check(w,u,v,k,i,j)) {
                            return 1;
                            /*
                            puts("TAK");
                            {
                                int p{find(u,v,w)};
                                if(p!=0) {
                                    printf("%d %d %d %d\n",u,v,w,p);
                                    return;
                                }
                            }
                            {
                                int p{find(v,w,u)};
                                if(p!=0) {
                                    printf("%d %d %d %d\n",u,v,w,p);
                                    return;
                                }
                            }
                            {
                                int p{find(w,u,v)};
                                if(p!=0) {
                                    printf("%d %d %d %d\n",u,v,w,p);
                                    return;
                                }
                            }
                            assert(false);
                            */
                        }
                    }
                }
            }
            for(int i=G0(u);i;i=G0[i].next) {
                int &v{G0[i].v};
                vis[v]=0;
            }
            for(int i=G1(u);i;i=G1[i].next) {
                int &v{G1[i].v};
                vis[v]=0;
            }
        }
        // puts("NIE");
        return 0;
    }
}

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    fscanf(fin, "%d", &T);
    for (int tid = 1; tid <= T; tid ++) {
        fscanf(fin, "%d%d", &N, &M);
        for (int i = 1; i <= M; i ++) {
            fscanf(fin, "%d%d", &ex[i], &ey[i]);
        }
        if (fscanf(fout, "%s", buf) == 1) {
            if (strcmp(buf, "NIE") == 0) {
                if (rqoi031::solve()) {
                    quitf(0, "wrong answer, expect 'TAK'");
                }
                continue;
            } else if (strcmp(buf, "TAK") == 0) {
                int a[4] = {}, c = 0, x, y;
                if (fscanf(fout, "%d%d%d%d", &a[0], &a[1], &a[2], &a[3]) != 4) {
                    quitf(0, "read a,b,c,d failed");
                }
                sort(a, a + 4);
                if (a[0] == a[1] || a[1] == a[2] || a[2] == a[3]) {
                    quitf(0, "wrong answer, {a,b,c,d} not unique");
                }
                for (int i = 1; i <= M; i ++) {
                    x = ex[i] == a[0] || ex[i] == a[1] || ex[i] == a[2];
                    y = ey[i] == a[1] || ey[i] == a[2] || ey[i] == a[3];
                    c += x & y;
                }
                if (c != 5) {
                    quitf(0, "wrong answer, bad {a,b,c,d}");
                }
                continue;
            }
        }
        quitf(0, "read 'TAK' or 'NIE' failed");
    }
    if (fscanf(fout, "%*s") != -1) {
        quitf(0, "extra output");
    }
    quitf(1, "ok");
    return 0;
}