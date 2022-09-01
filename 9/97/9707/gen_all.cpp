#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x1672f1);
int pid;
char fn[100];

const int MAX_N = 200000 + 5;

int T, N, a[MAX_N], b[MAX_N];
int n[10000 + 5];

vector<int> p[MAX_N];
pair<int,int> val[MAX_N];
vector<int> c[MAX_N];
int loc[MAX_N], vis[MAX_N];

void solve() {
    for (int i = 1; i <= N; i ++) {
        p[a[i]].push_back(i);
    }
    int K = 0;
    for (int i = 1; i <= N; i ++) {
        if (p[i].empty()) continue;
        val[++ K] = make_pair((int)p[i].size(), i);
    }
    sort(val + 1, val + 1 + K, greater<pair<int,int>>());
    // for (int i = 1; i <= K; i ++) {
    //     printf("val[%d]=(%d,%d)\n", i, val[i].first, val[i].second);
    // }
    int C = val[1].first;
    if (C * 2 > N) {
        int x = val[1].second;
        shuffle(p[x].begin(), p[x].end(), Rand);
        for (int i = C * 2 - N; i >= 1; i --) {
            int j = p[x].back();
            p[x].pop_back();
            b[j] = a[j];
        }
    }
    C = min(C, N - C);
    for (int i = 1; i <= C; i ++) {
        int j;
        do {
            j = Rand() % N + 1;
        } while (a[j] == val[1].second || loc[j]);
        loc[j] = i;
    }
    for (int i = 1; i <= K; i ++) {
        int x = val[i].second;
        for (int pb: p[x]) {
            if (loc[pb]) {
                int j = loc[pb];
                c[j].push_back(pb);
                vis[j] = x;
            }
        }
        for (int pb: p[x]) {
            if (!loc[pb]) {
                int j;
                do {
                    j = Rand() % C + 1;
                } while (vis[j] == x);
                c[j].push_back(pb);
                vis[j] = x;
            }
        }
    }
    for (int i = 1; i <= C; i ++) {
        // printf("c[%d]=", i);
        // for (int j = 0; j < c[i].size(); j ++) {
        //     printf("%d,", c[i][j]);
        // }
        // printf("\n");
        for (int j = 0; j < c[i].size(); j ++) {
            int x = c[i][j], y = j ? c[i][j - 1] : c[i].back();
            b[x] = a[y];
        }
    }
    for (int i = 1; i <= N; i ++) {
        p[i].clear(), c[i].clear();
        loc[i] = vis[i] = 0;
    }
}
void gen(int T_, int SN, int permu = 0) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    T = T_;
    if (1ll * T * SN <= 200000) {
        for (int i = 1; i <= T; i ++) {
            n[i] = SN;
        }    
    } else {
        int T0 = min(T / 2, 10);
        for (int i = 1; i <= T; i ++) {
            n[i] = 1;
        }
        for (int i = T + 1; i <= SN; i ++) {
            int j = Rand() % T + 1;
            if (Rand() % 3 != 1) {
                for (j = 1; j < T0 && (Rand() & 1); j ++);
            }
            n[j] ++;
        }
        shuffle(n + 1, n + 1 + T, Rand);
    }

    fprintf(f, "%d\n", T);
    for (int tid = 1; tid <= T; tid ++) {
        N = n[tid];
        vector<int> s;
        for (int i = 1; i <= 10; i ++) {
            int x = Rand() % N + 1;
            s.push_back(x);
        }
        for (int i = 1; i <= N; i ++) {
            if (Rand() & 1) {
                a[i] = Rand() % N + 1;
            } else {
                a[i] = Rand() % s.size();
                a[i] = s[a[i]];
            }
        }
        if (permu) {
            for (int i = 1; i <= N; i ++) {
                a[i] = i;
            }
            shuffle(a + 1, a + 1 + N, Rand);
        }
        solve();
        // printf("tid=%d, N=%d\n", tid, N);
        // for (int i = 1; i <= N; i ++) {
        //     printf("%d%c", a[i], i < N ? ',' : '\n');
        // }
        // for (int i = 1; i <= N; i ++) {
        //     printf("%d%c", b[i], i < N ? ',' : '\n');
        // }
        if (Rand() % 10 == 0) {
            shuffle(b + 1, b + 1 + N, Rand);
        } else {
            while (Rand() % 3 == 0) {
                int i = Rand() % N + 1;
                int j = Rand() % N + 1;
                swap(b[i], b[j]);
            }
        }
        fprintf(f, "%d\n", N);
        for (int i = 1; i <= N; i ++) {
            fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
        }
        // for (int i = 1; i <= N; i ++) {
        //     fprintf(f, "%d%c", b[i], i < N ? ' ' : '\n');
        // }
    }
    fclose(f);

    // sprintf(fn, "my-1.exe < data/%d.in > data/%d.ans", pid, pid);
    // system(fn);
}


int main() {
    gen(50, 10);
    gen(50, 1000);
    gen(50, 1000);
    gen(10000, 200000, 1);
    gen(10000, 200000);
    gen(10000, 200000);
    gen(10000, 200000);
    gen(10000, 200000);
    gen(5, 200000);
    gen(2, 200000);
    return 0;
}