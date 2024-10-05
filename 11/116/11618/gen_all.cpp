#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11618);
int pid;
char fn[1000];

const int MAX_T = 1000 + 5;
const int MAX_N = 100 + 5;
const int MAX_M = 300 + 5;

void gen_one() {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    // 分配每组数据的范围
    int T = 1000;
    static pair<int,int> nm[MAX_T];
    for (int i = 1; i <= T; i ++) {
        if (i <= T / 10) {
            nm[i] = make_pair(100, 300);
        } else {
            nm[i] = make_pair(50, 150);
        }
    }
    shuffle(nm + 1, nm + 1 + T, Rand);

    static int N, M, E, B;
    static pair<int,int> e[MAX_M];
    static int bs[MAX_N], gr[MAX_N];
    static set<pair<int,int>> se;
    static int p[MAX_N], fath[MAX_N];

    function<void(int)> _1 = [&] (int ty) {// 二分图，边双缩点后是链(ty=1)或者树(ty=2)
        // printf("_1\n");
        E = 0;
        // 先划分点数
        B = Rand() % (N / 5) + 1;
        // printf("B=%d\n", B);
        for (int i = 1; i <= B; i ++) {
            bs[i] = 1;
        }
        for (int i = B; i < N; ) {
            while (1) {
                int j = Rand() % B + 1;
                int t = bs[j] == 1 ? 3 : 1;
                if (i + t > N) continue;
                bs[j] += t, i += t;
                break;
            }
        }
        int M_ = 0;
        for (int i = 1; i <= B; i ++) {
            M_ += (bs[i] >> 1) * (bs[i] + 1 >> 1);
            // printf("%d,", bs[i]);
        }
        M = min(M, M_);
        // printf("M=%d\n", M);
        // 再构成点双
        for (int i = 1, l = 1, r; i <= B; i ++, l = r + 1) {
            r = l + bs[i] - 1;
            // printf("i=%d, l=%d, r=%d\n", i, l, r);
            // 和前驱连边
            while (i > 1) {
                int x, y = Rand() % bs[i] + l;
                if (ty == 1) {
                    x = l - 1 - Rand() % bs[i - 1];
                } else {
                    x = Rand() % (l - 1) + 1;
                }
                if (x + y & 1) {
                    e[++ E] = make_pair(x, y);
                    // printf("E=%d,x=%d,y=%d\n", E, x, y);
                    break;
                }
            }
            // 点双内连边
            if (bs[i] == 1) continue;
            for (int j = l; j <= r; j ++) {
                gr[j] = i;
            }
            for (int j = l; j + 1 <= r; j ++) {
                e[++ E] = make_pair(j, j + 1);
                // printf("E=%d,x=%d,y=%d\n", E, j, j + 1);
            }
            int d = Rand() % (r - l - 1 >> 1) * 2 + 3;
            assert(l + d <= r);
            for (int j = l; j + d <= r; ) {
                e[++ E] = make_pair(j, j + d);
                // printf("E=%d,x=%d,y=%d\n", E, j, j + d);
                if (j + d == r) break;
                j += Rand() % d + 1;
                j = min(j, r - d);
            }
        }
        // printf("E=%d\n", E);
        if (E > M) return _1(ty);
        assert(E <= M);
        // 再补一些边
        se.clear();
        for (int i = 1; i <= E; i ++) {
            int x = e[i].first, y = e[i].second;
            // printf("%d %d\n", x, y);
            assert(x < y);
            se.insert(make_pair(x, y));
        }
        // printf("\n");
        while (E < M) {
            while (1) {
                int x = Rand() % N + 1;
                int y = Rand() % N + 1;
                if (x >= y || gr[x] != gr[y]) continue;
                if (x + y + 1 & 1) continue;
                if (se.count(make_pair(x, y))) continue;
                e[++ E] = make_pair(x, y);
                // printf("%d %d\n", x, y);
                se.insert(e[E]);
                break;
            }
        }
    };
    auto _2 = [&] (int ex, int ty) {// 二分图+ex条边
        M -= ex;
        _1(ty);
        M += ex;
        while (E < M) {
            while (1) {
                int x = Rand() % N + 1;
                int y = Rand() % N + 1;
                if (x >= y) continue;
                if (x + y & 1) continue;
                if (se.count(make_pair(x, y))) continue;
                e[++ E] = make_pair(x, y);
                se.insert(e[E]);
                break;
            }
        }
    };
    auto _6 = [&] () {// 纯随连通图
        se.clear();
        for (int i = 1; i <= M; i ++) {
            int x, y;
            if (i < N) {
                y = i + 1;
                x = Rand() % i + 1;
            } else {
                do {
                    x = Rand() % N + 1;
                    y = Rand() % N + 1;
                } while (x >= y || se.count(make_pair(x, y)));
            }
            e[i] = make_pair(x, y);
            se.insert(e[i]);
        }
    };
    auto _7 = [&] () {// 纯随不连通
        se.clear();
        int n = Rand() % (N / 3) + N / 3;
        for (int i = 1; i <= M; i ++) {
            int x, y;
            do {
                x = Rand() % N + 1;
                y = Rand() % N + 1;
            } while (x >= y || se.count(make_pair(x, y)) || (x > n) != (y > n));
            e[i] = make_pair(x, y);
            se.insert(e[i]);
        }
    };
    function<int(int)> get_fath = [&] (int i) {
        return fath[i] == i ? i : fath[i] = get_fath(fath[i]);
    };

    fprintf(f, "%d\n", T);
    for (int tid = 1; tid <= T; tid ++) {
        N = nm[tid].first;
        M = nm[tid].second;
        int Ty = Rand() % 7 + 1;
        printf("tid=%d, N=%d, M=%d, Ty=%d\n", tid, N, M, Ty);
        
        if (Ty == 1) _1(1);
        else if (Ty == 2) _1(2);
        else if (Ty == 3) _2(1, 1);
        else if (Ty == 4) _2(1, 2);
        else if (Ty == 5) _2(Rand() % 9 + 2, 1);
        else if (Ty == 6) _6();
        else if (Ty == 7) _7();
        else assert(0);

        for (int i = 1; i <= N; i ++) {
            p[i] = fath[i] = i;
        }
        se.clear();
        for (int i = 1; i <= M; i ++) {
            assert(se.count(e[i]) == 0);
            se.insert(e[i]);
            int x = e[i].first, y = e[i].second;
            assert(1 <= x && x < y && y <= N);
            fath[get_fath(x)] = get_fath(y);
        }
        for (int i = 1; Ty < 7 && i <= N; i ++) {
            assert(get_fath(1) == get_fath(i));
        }
        shuffle(p + 1, p + 1 + N, Rand);
        shuffle(e + 1, e + 1 + M, Rand);
        fprintf(f, "%d %d\n", N, M);
        for (int i = 1; i <= M; i ++) {
            int x = e[i].first, y = e[i].second;
            if (Rand() % 2) swap(x, y);
            fprintf(f, "%d %d\n", p[x], p[y]);
        }
        if (tid < T) fprintf(f, "\n");
        fflush(f);
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one();
}