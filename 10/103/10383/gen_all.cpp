/*
一定要卡完以下所有情况
1. S在树上，子树自底向上01 {1A} 或者010 {1B} 分层，不能分更多层
2. S在树上，w[S]<0，直接消掉变全0 {1C}
3. S二元环，另一点是T，T很贵不能过，S子树01或者010分层
4. S二元环，另一点是T，操作过T，则S,T都只能01分层
5. S多元环，环上010或者101或者000或者111，子树比环贵/子树比环便宜
*/

#include <bits/stdc++.h>

using namespace std;

mt19937_64 Rand(0x103bbb);
int sid, pid;
char fn[100];

typedef long long i64;
const int MAX_N = 5000 + 5;

int N, S;
int aw[MAX_N], ap[MAX_N], go[MAX_N];
int R, rv[MAX_N], rk[MAX_N];
vector<int> son[MAX_N], trv[MAX_N];

void gen_write() {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");

    static int id[MAX_N], goo[MAX_N];
    for (int i = 1; i <= N; i ++) id[i] = i;
    if (sid != 2) {
        shuffle(id + 1, id + 1 + N, Rand);
    }
    for (int i = 1; i <= N; i ++) goo[id[i]] = id[go[i]];

    fprintf(f, "%d %d\n", N, id[S]);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", aw[id[i]], i < N ? ' ' : '\n');
        if (sid == 4) assert(aw[id[i]] >= 0);
    }
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", ap[id[i]], i < N ? ' ' : '\n');
        if (sid == 3) assert(ap[id[i]] == 0);
    }
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", goo[i], i < N ? ' ' : '\n');
    }
    fclose(f);
    sprintf(fn, "my-1.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}

void init_ring() {
    int x = S;
    for (int i = 1; i <= N << 1; i ++) {
        rk[x] ++;
        x = go[x];
    }
    R = 0;
    for (int i = 1; i <= N; i ++) {
        rk[i] = rk[i] >= 2;
        R += rk[i];
    }
    for (int i = 1; i <= N; i ++) {
        son[i].clear();
        trv[i].clear();
    }
    for (int i = 1; i <= N; i ++) {
        if (!rk[i]) {
            son[go[i]].push_back(i);
        }
    }
    if (rk[S]) {
        x = S;
        for (int i = R; i >= 1; i --) {
            x = go[x];
            rv[i] = x;
            rk[x] = i;
        }
        for (int i = 1; i <= R; i ++) {
            x = rv[i];
            priority_queue<pair<int,int>> pq;
            pq.push(make_pair((int)Rand(), x));
            while (pq.size()) {
                int u = pq.top().second;
                pq.pop();
                trv[x].push_back(u);
                for (int v: son[u]) {
                    pq.push(make_pair((int)Rand(), v));
                }
            }
        }
    } else {
        R = 1;
        rv[1] = S;
        x = S;
        priority_queue<pair<int,int>> pq;
        pq.push(make_pair((int)Rand(), x));
        while (pq.size()) {
            int u = pq.top().second;
            pq.pop();
            trv[x].push_back(u);
            for (int v: son[u]) {
                pq.push(make_pair((int)Rand(), v));
            }
        }
    }
    // printf("R=%d\n", R);
    // for (int i = 1; i <= R; i ++) {
    //     printf("rv[%d]=%d, trv=", i, rv[i]);
    //     for (int v: trv[i]) {
    //         printf("%d,", v);
    //     }
    //     printf("\n");
    // }
}

void gen_one(int N_, string Ty) {
    N = N_, S = 1;
    int W = 1e9, P = 1e9;
    fprintf(stderr, "gen_one: sid=%d,pid=%d, N=%d,Ty=%s\n", sid, pid + 1, N, Ty.c_str());

    if (Ty[0] == '4') {
        // 只有一个大环
        for (int i = 1; i <= N; i ++) {
            go[i] = i == 1 ? N : i - 1;
        }
    } else {
        // 先单走一块无关的东西
        go[N - 0] = N - 1;
        go[N - 1] = N - 2;
        go[N - 2] = Rand() & 1 ? N : N - 1;
        int nl = 0, nr = 0;
        if (Ty[0] == '1') { // S在树上
            go[N - 3] = N - 4;
            go[N - 4] = N - 3;
            go[1] = N - 3;
            nl = 2;
            nr = N - 5;
        } else if (Ty[0] == '2') {  // S在二元环
            go[1] = 2;
            nl = 2;
            nr = N - 3;
        } else if (Ty[0] == '3') {  // S在多元环上
            nl = Rand() % (N / 6) + N / 3;
            nr = N - 3;
            go[1] = nl - 1;
            for (int i = 2; i < nl; i ++) {
                go[i] = i - 1;
            }
        } else {
            fprintf(stderr, "Ty[0] error");
        }

        // 树的部分，随便搞搞
        if (Ty[2] == '1') { //随机树
            for (int i = nl; i <= nr; i ++) {
                go[i] = Rand() % (i - 1) + 1;
            }
        } else if (Ty[2] == '2') {  // 高树
            for (int i = nl; i <= nr; i ++) {
                go[i] = i - 1 - Rand() % 10;
                go[i] = max(go[i], 1);
            }
        } else if (Ty[2] == '3') {  // 完全二叉树
            for (int i = nl; i <= nr; i ++) {
                go[i] = i >> 1;
            }
        } else {
            fprintf(stderr, "Ty[2] error");
            exit(0);
        }
    }
    init_ring();

    // 权值的设计就比较有意思了，先全局赋值随机
    for (int i = 1; i <= N; i ++) {
        aw[i] = Rand() % (W << 1 | 1) - W - 1;
        ap[i] = Rand() % (P + 1);
    }
    auto gen_w01 = [&] (vector<int> &ver) {
        int n = ver.size();
        int n1 = Rand() % n;
        for (int j = 0; j < n; j ++) {
            if (Rand() % 10) {
                aw[ver[j]] = j <= n1 ? abs(aw[ver[j]]) : -abs(aw[ver[j]]);
            }
        }
    };
    auto gen_w010 = [&] (vector<int> &ver) {
        int n = ver.size();
        int n1 = Rand() % n, n2 = Rand() % n;
        if (n1 > n2) swap(n1, n2);
        for (int j = 0; j < n; j ++) {
            if (Rand() % 10) {
                aw[ver[j]] = j <= n1 ? -abs(aw[ver[j]]) : 
                    j <= n2 ? abs(aw[ver[j]]) : -abs(aw[ver[j]]);
            }
        }
    };
    auto gen_w000 = [&] (vector<int> &ver) {
        int WW = W / N;
        int n = ver.size();
        for (int j = 0; j < n; j ++) {
            aw[ver[j]] = aw[ver[j]] <= 0 ? aw[ver[j]] : aw[ver[j]] / N;
        }
    };
    if (Ty[1] == 'A') { // 每个子树明显01分层
        for (int i = 1; i <= R; i ++) {
            gen_w01(trv[rv[i]]);
        }
    } else if (Ty[1] == 'B') {  // 每个子树明显010分层
        for (int i = 1; i <= R; i ++) {
            gen_w010(trv[rv[i]]);
        }
    } else if (Ty[1] == 'C') {  // 每个子树明显000分层
        for (int i = 1; i <= R; i ++) {
            gen_w000(trv[rv[i]]);
        }
    } else if (Ty[1] == 'D') {  // 上面三种的混合
        for (int i = 1; i <= R; i ++) {
            int k = Rand() % 3;
            if (k == 0) gen_w01(trv[rv[i]]);
            if (k == 1) gen_w010(trv[rv[i]]);
            if (k == 2) gen_w000(trv[rv[i]]);
        }
    } else if (Ty[1] == 'E' || Ty[1] == 'F') {  // 就纯随机不改了
        ;
    } else if (Ty[1] == 'G') {  // 廉价纯随机
        for (int i = 1; i <= R; i ++) {
            for (int v: trv[rv[i]]) {
                aw[v] /= N;
            }
        }
    } else if (Ty[1] == 'H') {  // 负的纯随机
        for (int i = 1; i <= R; i ++) {
            for (int v: trv[rv[i]]) {
                aw[v] = -abs(aw[v]);
            }
        }
    } else if (Ty[1] == 'I') {  // 正的纯随机
        for (int i = 1; i <= R; i ++) {
            for (int v: trv[rv[i]]) {
                aw[v] = abs(aw[v]);
            }
        }
    } else {
        fprintf(stderr, "Ty[1] error aw");
        exit(0);
    }
    if (sid == 4) {
        for (int i = 1; i <= N; i ++) {
            aw[i] = max(aw[i], 0);
        }
    }

    if (sid == 3) {
        for (int i = 1; i <= N; i ++) {
            ap[i] = 0;
        }
    } else {
        if (Ty[1] == 'A' || Ty[1] == 'B' || Ty[1] == 'F') { //操作便宜
            P = W / N;
            for (int i = 1; i <= N; i ++) {
                ap[i] = Rand() % (P + 1);
            }
        } else if (Ty[1] == 'C' || Ty[1] == 'D') {  // 树上操作便宜，环上操作贵
            for (int i = 1; i <= N; i ++) {
                for (int v: trv[rv[i]]) {
                    if (!rk[v]) ap[i] /= N;
                }
            }
        } else if (Ty[1] == 'E' || Ty[1] == 'G' || Ty[1] == 'H' || Ty[1] == 'I') {  // 正常操作就是纯随机
            ;
        } else {
            fprintf(stderr, "Ty[1] error ap");
            exit(0);
        }
    }
    gen_write();
}


int main() {
    int n;

    sid = 1, pid = 0;
    n = 20;
    gen_one(n, "1A1");
    gen_one(n, "1A2");
    gen_one(n, "1A3");
    gen_one(n, "1B1");
    gen_one(n, "1B2");
    gen_one(n, "1B3");
    gen_one(n, "1C1");
    gen_one(n, "1C2");
    gen_one(n, "1C3");
    gen_one(n, "1E1");
    gen_one(n, "1E2");
    gen_one(n, "1F2");
    gen_one(n, "1F3");
    gen_one(n, "1G2");
    gen_one(n, "1G3");
    gen_one(n, "2A2");
    gen_one(n, "2B2");
    gen_one(n, "2C2");
    gen_one(n, "2D1");
    gen_one(n, "2D2");
    gen_one(n, "2D3");
    gen_one(n, "2E2");
    gen_one(n, "2F2");
    gen_one(n, "2G2");
    gen_one(n, "3A1");
    gen_one(n, "3A2");
    gen_one(n, "3B2");
    gen_one(n, "3B3");
    gen_one(n, "3C2");
    gen_one(n, "3D1");
    gen_one(n, "3D2");
    gen_one(n, "3D3");
    gen_one(n, "3E2");
    gen_one(n, "3E3");
    gen_one(n, "3F1");
    gen_one(n, "3F2");
    gen_one(n, "3G1");
    gen_one(n, "3G2");
    gen_one(n, "3G3");
    gen_one(n, "3H1");
    gen_one(n, "3H2");
    gen_one(n, "3H3");
    gen_one(n, "3I1");
    gen_one(n, "3I2");
    gen_one(n, "3I3");
    gen_one(n, "1H2");
    gen_one(n, "1I2");

    sid = 2, pid = 0;
    n = 5000;
    gen_one(n, "4A1");
    gen_one(n, "4B1");
    gen_one(n, "4C1");
    gen_one(n, "4D1");
    gen_one(n, "4D1");
    gen_one(n, "4E1");
    gen_one(n, "4E1");
    gen_one(n, "4F1");
    gen_one(n, "4F1");
    gen_one(n, "4G1");
    gen_one(n, "4G1");

    sid = 3, pid = 0;
    n = 5000;
    gen_one(n, "1A1");
    gen_one(n, "1A2");
    gen_one(n, "1A3");
    gen_one(n, "1B1");
    gen_one(n, "1B2");
    gen_one(n, "1B3");
    gen_one(n, "1C1");
    gen_one(n, "1C2");
    gen_one(n, "1C3");
    gen_one(n, "1E1");
    gen_one(n, "1E2");
    gen_one(n, "2A2");
    gen_one(n, "2B2");
    gen_one(n, "2C2");
    gen_one(n, "2D1");
    gen_one(n, "2D2");
    gen_one(n, "2D3");
    gen_one(n, "2E2");
    gen_one(n, "3A1");
    gen_one(n, "3A2");
    gen_one(n, "3B2");
    gen_one(n, "3B3");
    gen_one(n, "3C2");
    gen_one(n, "3D1");
    gen_one(n, "3D2");
    gen_one(n, "3D3");
    gen_one(n, "3E2");
    gen_one(n, "3E3");

    sid = 4, pid = 0;
    n = 5000;
    gen_one(n, "1A1");
    gen_one(n, "1A2");
    gen_one(n, "1A3");
    gen_one(n, "1B1");
    gen_one(n, "1B2");
    gen_one(n, "1B3");
    gen_one(n, "1E1");
    gen_one(n, "1E2");
    gen_one(n, "1F2");
    gen_one(n, "1F3");
    gen_one(n, "1G2");
    gen_one(n, "1G3");
    gen_one(n, "2A2");
    gen_one(n, "2B2");
    gen_one(n, "2C2");
    gen_one(n, "2D1");
    gen_one(n, "2D2");
    gen_one(n, "2D3");
    gen_one(n, "2E2");
    gen_one(n, "2F2");
    gen_one(n, "2G2");
    gen_one(n, "3A1");
    gen_one(n, "3A2");
    gen_one(n, "3B2");
    gen_one(n, "3B3");
    gen_one(n, "3C2");
    gen_one(n, "3D1");
    gen_one(n, "3D2");
    gen_one(n, "3D3");
    gen_one(n, "3E2");
    gen_one(n, "3E3");
    gen_one(n, "3F1");
    gen_one(n, "3F2");
    gen_one(n, "3G1");
    gen_one(n, "3G2");
    gen_one(n, "3G3");

    sid = 5, pid = 0;
    n = 5000;
    gen_one(n, "1A1");
    gen_one(n, "1A2");
    gen_one(n, "1A3");
    gen_one(n, "1B1");
    gen_one(n, "1B2");
    gen_one(n, "1B3");
    gen_one(n, "1C1");
    gen_one(n, "1C2");
    gen_one(n, "1C3");
    gen_one(n, "1E1");
    gen_one(n, "1E2");
    gen_one(n, "1F2");
    gen_one(n, "1F3");
    gen_one(n, "1G2");
    gen_one(n, "1G3");
    gen_one(n, "1H2");
    gen_one(n, "1I2");
    gen_one(n, "2A2");
    gen_one(n, "2B2");
    gen_one(n, "2C2");
    gen_one(n, "2D1");
    gen_one(n, "2D2");
    gen_one(n, "2D3");
    gen_one(n, "2E2");
    gen_one(n, "2F2");
    gen_one(n, "2G2");
    gen_one(n, "3A1");
    gen_one(n, "3A2");
    gen_one(n, "3B2");
    gen_one(n, "3B3");
    gen_one(n, "3C2");
    gen_one(n, "3D1");
    gen_one(n, "3D2");
    gen_one(n, "3D3");
    gen_one(n, "3E2");
    gen_one(n, "3E3");
    gen_one(n, "3F1");
    gen_one(n, "3F2");
    gen_one(n, "3G1");
    gen_one(n, "3G2");
    gen_one(n, "3G3");
    gen_one(n, "3H1");
    gen_one(n, "3H2");
    gen_one(n, "3H3");
    gen_one(n, "3I1");
    gen_one(n, "3I2");
    gen_one(n, "3I3");

    return 0;
}