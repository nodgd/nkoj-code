#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x250213d);
int sid, pid;
char fn[1000];

const int MAX_N = 500000 + 5;
const int MAX_M = 1000000 + 5;

void gen_one(int N, int M, string Ty) {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");

    M = min(M * 1ll, N * (N - 1ll) >> 1);
    static pair<int,int> ed[MAX_M];

    if (Ty[0] == '3' || Ty[0] == '4' || 
        Ty[0] == '7' && Ty.back() == '1') {
        // 树、基环树
        static int fa[MAX_N];
        int ty = Ty[1] - '0';
        M = N - 1;
        for (int i = 2, j; i <= N; i ++) {
            if (ty == 1) j = i - 1;
            if (ty == 2) j = i >> 1;
            if (ty == 3) j = Rand() % (i - 1) + 1;
            if (ty == 4) j = Rand() % 5 + 1, j = min(j, i - 1);
            if (ty == 5) j = i - 1 - Rand() % 10, j = max(j, 1);
            if (ty == 6) j = i - max(1, (i - 1) % 233);
            if (ty == 7) j = Rand() % 233 ? i - 1 : 1;
            fa[i] = j;
            ed[i - 1] = make_pair(j, i);
        }
        if (Ty[0] == '4') {
            int x, y;
            while (1) {
                x = Rand() % N + 1;
                y = Rand() % N + 1;
                if (x == y || x == fa[y] || y == fa[x]) continue;
                if (Ty.back() == '0') break;
                if (y == fa[fa[x]] || x == fa[fa[y]] || fa[x] == fa[y]) break;
            }
            ed[++ M] = make_pair(x, y);
        }
    } else if (Ty[0] == '5' || Ty[0] == '6') {
        // 完全图 或者 每个点度数 >= N-2
        static int f[MAX_N];
        for (int i = 1; i <= N; i ++) f[i] = 0;
        int k = Ty[0] == '5' ? 0 : 
                Ty.back() == '1' ? 1 : 
                Rand() % (N / 2 - 1) + 2;
        for (int x, y; k --; ) {
            do {
                x = Rand() % N + 1;
            } while (f[x]);
            do {
                y = Rand() % N + 1;
            } while (f[y] || x == y);
            f[x] = y, f[y] = x;
        }

        M = 0;
        for (int i = 1; i <= N; i ++) {
            for (int j = i + 1; j <= N; j ++) {
                if (j == f[i]) continue;
                ed[++ M] = make_pair(i, j);
            }
        }
    } else if (Ty[0] == '7') {
        // 无解的二分图
        static int c[MAX_N];
        int cnt[2] = {};
        for (int i = 1; i <= N; i ++) {
            c[i] = Rand() % 2;
            if (i == 2 || i == N) c[i] = c[i - 1] ^ 1;
            cnt[c[i]] ++;
        }
        M = min(M * 1ll, 1ll * cnt[0] * cnt[1]);
        
        set<pair<int,int>> es;
        for (int i = 2, j; i <= N; i ++) {
            do {
                j = Rand() % (i - 1) + 1;
            } while (c[i] == c[j]);
            es.insert(make_pair(j, i));
            do {
                j = Rand() % (i - 1) + 1;
            } while (c[N - i + 1] == c[N - j + 1]);
            es.insert(make_pair(N - i + 1, N - j + 1));
        }
        while (es.size() < M) {
            int x, y;
            do {
                x = Rand() % N + 1;
                y = Rand() % N + 1;
                if (x > y) swap(x, y);
            } while (x == y || es.count(make_pair(x, y)));
            es.insert(make_pair(x, y));
        }
        int M_ = 0;
        for (auto t: es) ed[++ M_] = t;
    } else if (Ty == "931") {
        static int id = 20;
        sprintf(fn, "data_noi/TestData%03d.in", id --);
        FILE *fin = fopen(fn, "r");
        fscanf(fin, "%d%d", &N, &M);
        for (int i = 1; i <= M; i ++) {
            fscanf(fin, "%d%d%*s", &ed[i].first, &ed[i].second);
        }
        fclose(fin);
    } else {
        // 一般的弦图
        static int fa[MAX_N], g[MAX_N];
        static vector<int> er[MAX_N];
        long long M_ = 0;
        fa[N] = 0, g[N] = 0;
        for (int i = N - 1, j; i >= 1; i --) {
            if (Ty[1] == '1') j = N - Rand() % (N - i);
            if (Ty[1] == '2') j = i + 1 + Rand() % min(N / 3, 10), j = min(j, N);
            fa[i] = j, g[i] = g[j] + 1;
            M_ += g[i];
        }
        M = min(M * 1ll, M_);
        for (int i = 1; i <= N; i ++) g[i] = i < N;
        for (int i = N, x; i <= M; i ++) {
            do {
                x = Rand() % (N - 1) + 1;
            } while (g[x] > g[fa[x]]);
            g[x] ++;
        }
        er[N].clear(), M_ = 0;
        for (int i = N - 1; i >= 1; i --) {
            er[i] = er[fa[i]];
            shuffle(er[i].begin(), er[i].end(), Rand);
            er[i].resize(g[i] - 1);
            er[i].push_back(fa[i]);
            sort(er[i].begin(), er[i].end());
            for (int x: er[i]) ed[++ M_] = make_pair(i, x);
        }
        assert(M_ == M);

        // 强制无解，加边删边，但是有要保证连通，额好烦
        while (Ty.back() == '0') {
            if (M >= N && (Rand() % 2 || M == N * (N - 1ll) / 2)) {
                while (1) {
                    int i = Rand() % M + 1;
                    int x = ed[i].first, y = ed[i].second;
                    if (fa[x] == y || fa[y] == x) continue;
                    ed[i] = ed[M], M --;
                    break;
                }
            } else {
                sort(ed + 1, ed + 1 + M);
                while (1) {
                    int x = Rand() % N + 1;
                    int y = Rand() % N + 1;
                    if (x == y) continue;
                    if (x > y) swap(x, y);
                    int i = lower_bound(ed + 1, ed + 1 + M, make_pair(x, y)) - ed;
                    if (ed[i] == make_pair(x, y)) continue;
                    ed[++ M] = make_pair(x, y);
                    break;
                }
            }

            fprintf(f, "%d %d\n", N, M);
            for (int i = 1; i <= M; i ++) {
                fprintf(f, "%d %d\n", ed[i].first, ed[i].second);
            }
            fclose(f);
            sprintf(fn, "my-1.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
            system(fn);
            sprintf(fn, "data/%d-%02d.out", sid, pid);
            f = fopen(fn, "r");
            fscanf(f, "%s", fn);
            fclose(f);
            char ans = fn[0];
            sprintf(fn, "data/%d-%02d.in", sid, pid);
            FILE *f = fopen(fn, "w");
            if (ans == 'N') break;
        }
    }

    static int p[MAX_N], fath[MAX_N];
    function<int(int)> get_fath = [&] (int i) {
        return fath[i] == i ? i : fath[i] = get_fath(fath[i]);
    };
    for (int i = 1; i <= N; i ++) p[i] = i, fath[i] = i;
    shuffle(p + 1, p + 1 + N, Rand);
    shuffle(ed + 1, ed + 1 + M, Rand);
    fprintf(f, "%d %d\n", N, M);
    set<pair<int,int>> es;
    for (int i = 1; i <= N; i ++) fath[i] = i;
    for (int i = 1; i <= M; i ++) {
        int x = ed[i].first, y = ed[i].second;
        assert(1 <= x && x <= N && 1 <= y && y <= N && x != y);
        if (x > y) swap(x, y);
        assert(!es.count(make_pair(x, y)));
        es.insert(make_pair(x, y));
        fath[get_fath(x)] = get_fath(y);
        if (Rand() & 1) swap(x, y);
        fprintf(f, "%d %d\n", p[x], p[y]);
    }
    fclose(f);
    for (int i = 1; i <= N; i ++) {
        assert(get_fath(1) == get_fath(i));
    }

    sprintf(fn, "my-1.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
    sprintf(fn, "data/%d-%02d.out", sid, pid);
    f = fopen(fn, "r");
    fscanf(f, "%s", fn + 100);
    fclose(f);
    if (pid == 1) printf("\n(sid=%d)", sid);
    printf("%c", fn[100]);
    if (sid == 0) {
        f = fopen(fn, "w");
        fprintf(f, "%s\n", fn + 100);
        fclose(f);
    }
}

int main() {
    sid = 1, pid = 0;
    gen_one(10, 18, "111");
    gen_one(10, 25, "121");
    gen_one(10, 43, "121");
    gen_one(10, 31, "110");
    gen_one(10, 37, "120");

    sid = 2, pid = 0;
    gen_one(20, 31, "211");
    gen_one(20, 67, "221");
    gen_one(20, 101, "221");
    gen_one(20, 50, "210");
    gen_one(20, 83, "220");

    sid = 3, pid = 0;
    gen_one(1e5, 1e6, "311");
    gen_one(1e5, 1e6, "321");
    gen_one(1e5, 1e6, "331");
    gen_one(1e5, 1e6, "341");
    gen_one(1e5, 1e6, "351");
    gen_one(1e5, 1e6, "361");
    gen_one(1e5, 1e6, "371");

    sid = 4, pid = 0;
    gen_one(1e5, 1e6, "411");
    gen_one(1e5, 1e6, "421");
    gen_one(1e5, 1e6, "431");
    gen_one(1e5, 1e6, "441");
    gen_one(1e5, 1e6, "450");
    gen_one(1e5, 1e6, "461");
    gen_one(1e5, 1e6, "470");

    sid = 5, pid = 0;
    gen_one(1, 1e6, "51");
    gen_one(2, 1e6, "51");
    gen_one(20, 1e6, "51");
    gen_one(500, 1e6, "51");

    sid = 6, pid = 0;
    gen_one(3, 1e6, "61");
    gen_one(20, 1e6, "61");
    gen_one(20, 1e6, "60");
    gen_one(500, 1e6, "61");
    gen_one(500, 1e6, "60");

    sid = 7, pid = 0;
    gen_one(20, 1e6, "731");
    gen_one(100, 1e6, "741");
    gen_one(1e5, 1e6, "761");
    gen_one(20, 50, "70");
    gen_one(100, 800, "70");
    gen_one(1e5, 3e5, "70");

    sid = 8, pid = 0;
    gen_one(100, 180, "811");
    gen_one(100, 400, "821");
    gen_one(100, 1111, "821");
    gen_one(100, 2333, "810");
    gen_one(100, 5050, "820");

    sid = 9, pid = 0;
    gen_one(1e5, 2e5, "911");
    gen_one(1e5, 1e6, "921");
    gen_one(5e5, 1e6, "921");
    gen_one(5e5, 1e6, "931");
    gen_one(1e5, 1e6, "910");
    gen_one(5e5, 1e6, "920");

    sid = 0, pid = 0;
    gen_one(10, 25, "121");
    gen_one(20, 50, "221");
    gen_one(1e5, 1e6, "321");
    gen_one(1e5, 1e6, "470");
    gen_one(100, 1e6, "51");
    gen_one(100, 1e6, "60");
    gen_one(100, 800, "70");
    gen_one(100, 666, "821");
    gen_one(5e5, 1e6, "921");

    return 0;
}