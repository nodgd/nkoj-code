#include <bits/stdc++.h>

using namespace std;

mt19937_64 Rand(11812);
int sid, pid;
char fn[1000];

typedef unsigned long long u64;
const int MAX_N = 200000 + 5;

void gen_one(int N, int pid_ = 0, string Ty = "") {
    pid = pid_ ? pid_ : ++ pid;
    sprintf(fn, "data/%d-%02d.in", sid, pid);
    printf("%s  ", fn);
    FILE *f = fopen(fn, "w");

    int M = N;

    auto gen_tree = [&] (pair<int,int> e[], string ty) -> void {
        printf("%s  ", ty.c_str());
        static int p[MAX_N], d[MAX_N], x, y;
        if (ty == "purfer") {
            for (int i = 1; i <= N; i ++) d[i] = 1;
            for (int i = 1; i <= N - 2; i ++) p[i] = Rand() % N + 1;
            for (int i = 1; i <= N - 2; i ++) d[p[i]] ++;
            x = y = 0;
            for (int i = 1, j = 1; i <= N - 2; i ++) {
                if (!x) for (; j <= N && d[x = j] != 1; j ++);
                d[x] --, d[y = p[i]] --;
                if (Rand() & 2) swap(x, y);
                e[i] = make_pair(x, y);
                x = d[p[i]] == 1 ? p[i] : 0;
            }
            for (x = 1; !d[x]; x ++);
            for (y = N; !d[y]; y --);
            if (Rand() & 2) swap(x, y);
            e[N - 1] = make_pair(x, y);
        } else {
            for (int i = 1; i <= N; i ++) p[i] = i;
            shuffle(p + 1, p + 1 + N, Rand);
            for (int i = 2, j; i <= N; i ++) {
                if (ty == "line") j = i - 1;
                else if (ty == "heap") j = i >> 1;
                else if (ty == "star") j = 1;
                else if (ty == "zhua") j = Rand() % 300 ? i - 1 : 1;
                else if (ty == "mix") {
                    j = i >> 1;
                    if (i > N * 0.2) j = i - 1;
                    if (i > N * 0.4) j = i - 1 - Rand() % 10;
                    if (i > N * 0.6) j = Rand() % 5 + N / 5 + 1;
                    if (i > N * 0.8) j = Rand() % (i - 1) + 1;
                    j = max(min(j, i - 1), 1);
                }
                int x = p[i], y = p[j];
                if (Rand() & 1) swap(x, y);
                e[i - 1] = make_pair(x, y);
            }
        }
        shuffle(e + 1, e + N, Rand);
    };
    auto relable_dfn = [&] (pair<int,int> e[]) -> void {
        printf("relable  ");
        static vector<int> ee[MAX_N];
        static int id[MAX_N], id_;
        for (int i = 1; i <= N; i ++) ee[i].clear();
        for (int i = 1; i < N; i ++) {
            int x = e[i].first, y = e[i].second;
            ee[x].push_back(y), ee[y].push_back(x);
        }
        function<void(int,int)> dfs = [&] (int u, int fa) -> void {
            id[u] = ++ id_;
            for (int v: ee[u]) if (v != fa) dfs(v, u);
        };
        id_ = 0, dfs(Rand() % N + 1, 0);
        for (int i = 1; i < N; i ++) {
            e[i].first = id[e[i].first];
            e[i].second = id[e[i].second];
        }
    };

    static pair<int,int> ea[MAX_N], eb[MAX_N];

    if (sid == 4) {
        // 第一棵树选择一种
        if (pid == 1) gen_tree(ea, "line");
        if (pid == 2) gen_tree(ea, "heap");
        if (pid == 3) gen_tree(ea, "star");
        if (pid == 4) gen_tree(ea, "zhua");
        if (pid == 5) gen_tree(ea, "mix");
        // 第二棵树用purfer序随机生成
        gen_tree(eb, "purfer");
    } else if (sid == 5) {
        // 两棵树都随机链
        gen_tree(ea, "line");
        gen_tree(eb, "line");
    } else if (sid == 6) {
        // 第一棵树编号就是DFS序
        if (pid == 1) gen_tree(ea, "line");
        if (pid == 2) gen_tree(ea, "heap");
        if (pid == 3) gen_tree(ea, "star");
        if (pid == 4) gen_tree(ea, "zhua");
        if (pid == 5) gen_tree(ea, "mix");
        relable_dfn(ea);
        // 第二棵树连接(i,i+1)
        for (int i = 1; i < N; i ++) eb[i] = make_pair(i, i + 1);
    } else if (Ty == "") {
        if (pid % 10 == 1) gen_tree(ea, "line"), gen_tree(eb, "heap");
        if (pid % 10 == 2) gen_tree(ea, "line"), gen_tree(eb, "star");
        if (pid % 10 == 3) gen_tree(ea, "line"), gen_tree(eb, "zhua");
        if (pid % 10 == 4) gen_tree(ea, "line"), gen_tree(eb, "mix");
        if (pid % 10 == 5) gen_tree(ea, "heap"), gen_tree(eb, "star");
        if (pid % 10 == 6) gen_tree(ea, "heap"), gen_tree(eb, "zhua");
        if (pid % 10 == 7) gen_tree(ea, "heap"), gen_tree(eb, "mix");
        if (pid % 10 == 8) gen_tree(ea, "star"), gen_tree(eb, "zhua");
        if (pid % 10 == 9) gen_tree(ea, "star"), gen_tree(eb, "mix");
        if (pid % 10 == 0) gen_tree(ea, "zhua"), gen_tree(eb, "mix");
        if (pid > 10) for (int i = 1; i < N; i ++) swap(ea[i], eb[i]);
    } else if (Ty == "odd" || Ty == "sqrt") {
        gen_tree(ea, "zhua"), gen_tree(eb, "zhua");
        relable_dfn(ea), relable_dfn(eb);
        static int id[MAX_N];
        if (Ty == "odd") {
            printf("odd  ");
            for (int i = 1; i <= N / 2; i ++) {
                id[i] = i * 2 - 1;
                id[i + N / 2] = i * 2;
            }
            shuffle(id + 1, id + 1 + N / 2, Rand);
            shuffle(id + 1 + N / 2, id + 1 + N, Rand);
        } else if (Ty == "sqrt") {
            printf("sqrt  ");
            int B = sqrt(N);
            for (; B * B < N; B ++);
            for (int i = 1, k = 0; i <= B; i ++) {
                vector<int> v;
                for (int j = i; j <= N; j += B) v.push_back(j);
                shuffle(v.begin(), v.end(), Rand);
                for (int j: v) id[++ k] = j;
            }
        }
        for (int i = 1; i < N; i ++) {
            ea[i].first = id[ea[i].first];
            ea[i].second = id[ea[i].second];
        }
        if (pid & 1) for (int i = 1; i < N; i ++) swap(ea[i], eb[i]);
    }

    static int fath[MAX_N];
    function<int(int)> get_fath = [&] (int i) -> int {
        return fath[i] == i ? i : fath[i] = get_fath(fath[i]);
    };
    fprintf(f, "%d %d\n", N, M);
    for (int i = 1; i <= N; i ++) {
        u64 a = Rand();
        if (Rand() % 100) a &= 0xff;
        fprintf(f, "%llu%c", a, i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= N; i ++) fath[i] = i;
    for (int i = 1; i < N; i ++) {
        int x = ea[i].first, y = ea[i].second;
        assert(get_fath(x) != get_fath(y));
        fath[get_fath(x)] = get_fath(y);
        fprintf(f, "%d %d\n", x, y);
    }
    for (int i = 1; i <= N; i ++) fath[i] = i;
    for (int i = 1; i < N; i ++) {
        int x = eb[i].first, y = eb[i].second;
        assert(get_fath(x) != get_fath(y));
        fath[get_fath(x)] = get_fath(y);
        fprintf(f, "%d %d\n", x, y);
    }
    for (int i = 1; i <= M; i ++) {
        int x = Rand() % N + 1;
        int y = Rand() % N + 1;
        u64 k = Rand();
        if (Rand() % 100) k &= 0xff;
        fprintf(f, "%d %d %llu\n", x, y, k);
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
    printf("\n");
}

int main() {
    int vp[25];
    for (int i = 1; i <= 20; i ++) vp[i] = i;
    shuffle(vp + 1, vp + 1 + 20, Rand);

    sid = 1, pid = 0;
    gen_one(3000, vp[1]);
    gen_one(3000, vp[2]);
    gen_one(3000, vp[3]);
    gen_one(3000, vp[4]);
    gen_one(3000, vp[5]);

    sid = 2, pid = 0;
    gen_one(70000, vp[6]);
    gen_one(70000, vp[7]);
    gen_one(70000, vp[8]);
    gen_one(70000, vp[9]);
    gen_one(70000, vp[10]);
    
    sid = 3, pid = 0;
    gen_one(120000, vp[11]);
    gen_one(120000, vp[12]);
    gen_one(120000, vp[13]);
    gen_one(120000, vp[14]);
    gen_one(120000, vp[15]);
    gen_one(120000, 0, "odd");
    gen_one(120000, 0, "odd");
    gen_one(120000, 0, "sqrt");
    gen_one(120000, 0, "sqrt");

    sid = 4, pid = 0;
    gen_one(200000);
    gen_one(200000);
    gen_one(200000);
    gen_one(200000);
    gen_one(200000);

    sid = 5, pid = 0;
    gen_one(200000);
    gen_one(200000);

    sid = 6, pid = 0;
    gen_one(200000);
    gen_one(200000);
    gen_one(200000);
    gen_one(200000);
    gen_one(200000);

    sid = 7, pid = 0;
    gen_one(200000, vp[16]);
    gen_one(200000, vp[17]);
    gen_one(200000, vp[18]);
    gen_one(200000, vp[19]);
    gen_one(200000, vp[20]);
    gen_one(200000, 0, "odd");
    gen_one(200000, 0, "odd");
    gen_one(200000, 0, "sqrt");
    gen_one(200000, 0, "sqrt");
    return 0;
}