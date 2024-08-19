#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11391);
int pid;
char fn[1000];

const int MAX_N = 100000 + 5;
const int MAX_M = 300000 + 5;

void gen_one(int M_, string Ty) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    static pair<int,int> e[MAX_M];
    static tuple<int,int,int> tr[MAX_M];

    int N = 3, M = 3, T = 1;
    e[1] = make_pair(1, 2);
    e[2] = make_pair(2, 3);
    e[3] = make_pair(1, 3);
    tr[1] = make_tuple(1, 2, 3);

    while (M + 3 <= M_) {
        int i = Rand() % T + 1;
        if (Ty == "B") {
            for (int j = 1; j <= 7; j ++) {
                i = min(i, (int)(Rand() % T + 1));
            }
        }
        int x[3] = {get<0>(tr[i]), get<1>(tr[i]), get<2>(tr[i])};
        if (Ty == "A") shuffle(x, x + 2, Rand);
        N ++;
        e[++ M] = make_pair(N, x[0]);
        e[++ M] = make_pair(N, x[1]);
        e[++ M] = make_pair(N, x[2]);
        tr[i] = make_tuple(N, x[0], x[1]);
        tr[++ T] = make_tuple(N, x[0], x[2]);
        tr[++ T] = make_tuple(N, x[2], x[1]);
    }
    printf("pid=%d, N=%d,M=%d,T=%d\n", pid, N, M, T);

    static int p[MAX_N], pi[MAX_N];
    for (int i = 1; i <= N; i ++) p[i] = i;
    shuffle(p + 1, p + 1 + N, Rand);
    shuffle(e + 1, e + 1 + M, Rand);
    for (int i = 1; i <= N; i ++) pi[p[i]] = i;
    M = min(M, 100000);

    static vector<int> g[MAX_N];
    static int d[MAX_N];
    for (int i = 1; i <= N; i ++) {
        g[i].clear();
    }
    for (int i = 1; i <= M; i ++) {
        int x = e[i].first, y = e[i].second;
        g[x].push_back(y);
        g[y].push_back(x);
    }
    int d10 = 0, d20 = 0, d30 = 0;
    for (int i = 1; i <= N; i ++) {
        d[i] = g[i].size();
        d10 += d[i] >= 10;
        d20 += d[i] >= 20;
        d30 += d[i] >= 30;
    }
    printf("    d10=%d, d20=%d, d30=%d\n", d10, d20, d30);
    
    static pair<int,int> q[MAX_N];
    set<pair<int,int>> qs;
    int Q = 1e5;
    Q = min(1ll * Q, N * (N - 1ll) / 2);
    for (int i = 1; i <= Q; i ++) {
        int x, y, z;
        if (Rand() % 5) {
            do {
                x = y = Rand() % N + 1;
                for (int j = 1; j <= 3 && d[y]; j ++) {
                    y = g[y][Rand() % d[y]];
                    if (Rand() % 10 == 0) break;
                }
                if (x > y) swap(x, y);
            } while (x == y || qs.count(make_pair(x, y)));
        } else {
            do {
                x = Rand() % N + 1;
                y = Rand() % N + 1;
                for (; Rand() % 3; ) {
                    z = Rand() % N + 1;
                    x = d[x] < d[z] ? z : x;
                }
                for (; Rand() % 3; ) {
                    z = Rand() % N + 1;
                    y = d[x] < d[z] ? z : y;
                }
                if (x > y) swap(x, y);
            } while (x == y || qs.count(make_pair(x, y)));
        }
        q[i] = make_pair(x, y);
        qs.insert(q[i]);
    }
    shuffle(q + 1, q + 1 + Q, Rand);

    int W = 1e8;
    fprintf(f, "%d %d\n", N, M);
    for (int i = 1; i <= M; i ++) {
        int x = e[i].first, y = e[i].second;
        if (Rand() & 1) swap(x, y);
        int w = Rand() % W + 1;
        fprintf(f, "%d %d %d\n", p[x], p[y], w);
    }
    fprintf(f, "%d\n", Q);
    for (int i = 1; i <= Q; i ++) {
        int x = q[i].first, y = q[i].second;
        if (Rand() & 1) swap(x, y);
        fprintf(f, "%d %d\n", p[x], p[y]);
    }
    fclose(f);

    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    Rand.seed(11391);
    gen_one(1e5, "A");

    Rand.seed(11391);
    gen_one(2e5, "A");

    Rand.seed(11391);
    gen_one(1e5, "B");
}