#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x101f);
int pid;
char fn[1000];

typedef long long i64;
const int MAX_N = 500 + 5;
const int MAX_Q = 300000 + 5;

int N, Q;
int au[MAX_N], av[MAX_N], aw[MAX_N][MAX_N];
struct Query {
    int a, b, c, d;
    i64 hash() const {
        return (i64)a << 30 | b << 20 | c << 10 | d;
    }
} qry[MAX_Q];


void gen_write() {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    fprintf(f, "%d %d\n", N, Q);
    for (int i = 1; i <= N; i ++) {
        assert(1 <= au[i] && au[i] <= 1e4);
        fprintf(f, "%d%c", au[i], i < N ? ' ' : '\n');
    }
    for (int j = 1; j <= N; j ++) {
        assert(1 <= av[j] && av[j] <= 1e4);
        fprintf(f, "%d%c", av[j], j < N ? ' ' : '\n');
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            assert(1 <= aw[i][j] && aw[i][j] <= 1e4);
            fprintf(f, "%d%c", aw[i][j], j < N ? ' ' : '\n');
        }
    }
    shuffle(qry + 1, qry + 1 + Q, Rand);
    for (int i = 1; i <= Q; i ++) {
        assert(1 <= qry[i].a);
        assert(qry[i].a <= qry[i].b);
        assert(qry[i].b <= N);
        assert(1 <= qry[i].c);
        assert(qry[i].c <= qry[i].d);
        assert(qry[i].d <= N);
        fprintf(f, "%d %d %d %d\n", qry[i].a, qry[i].b, qry[i].c, qry[i].d);
    }
    fclose(f);

    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

void gen_random(int N_, int Q_) {
    N = N_, Q = Q_;
    int A = 1e4;
    for (int i = 1; i <= N; i ++) {
        au[i] = Rand() % A + 1;
        av[i] = Rand() % A + 1;
        for (int j = 1; j <= N; j ++) {
            aw[i][j] = Rand() % A + 1;
        }
    }

    set<i64> sq;
    for (int i = 1; i <= Q; i ++) {
        do {
            int a = Rand() % N + 1;
            int b = Rand() % N + 1;
            int c = Rand() % N + 1;
            int d = Rand() % N + 1;
            if (a > b) swap(a, b);
            if (c > d) swap(c, d);
            qry[i] = (Query) {a, b, c, d};
        } while (sq.count(qry[i].hash()));
        sq.insert(qry[i].hash());
    }
    gen_write();
}

// 卡满DP O(n^4)
void gen_bad_dp(int N_, int Q_) {
    N = N_, Q = Q_;
    int A = 1e4;
    for (int i = 1; i <= N; i ++) {
        au[i] = Rand() % A + 1;
        av[i] = Rand() % A + 1;
        for (int j = 1; j <= N; j ++) {
            aw[i][j] = Rand() % A + 1;
        }
    }
    
    vector<pair<int,int>> qq;
    for (int i = 1; i <= N; i ++) {
        for (int j = i; j <= N; j ++) {
            qq.push_back(make_pair(i, j));
        }
    }
    shuffle(qq.begin(), qq.end(), Rand);

    set<i64> sq;
    int qn = qq.size();
    qn = min(qn, Q);
    for (int i = 1; i <= qn; i ++) {
        qry[i].a = qq[i - 1].first;
        qry[i].b = qq[i - 1].second;
    }
    shuffle(qq.begin(), qq.end(), Rand);
    for (int i = 1; i <= qn; i ++) {
        qry[i].c = qq[i - 1].first;
        qry[i].d = qq[i - 1].second;
        sq.insert(qry[i].hash());
    }

    for (int i = qn + 1; i <= Q; i ++) {
        do {
            int a = Rand() % N + 1;
            int b = Rand() % N + 1;
            int c = Rand() % N + 1;
            int d = Rand() % N + 1;
            if (a > b) swap(a, b);
            if (c > d) swap(c, d);
            qry[i] = (Query) {a, b, c, d};
        } while (sq.count(qry[i].hash()));
        sq.insert(qry[i].hash());
    }
    gen_write();
}

// 卡满分治 O(n^3) 的常数
void gen_bad_cq(int N_, int Q_) {
    N = N_, Q = Q_;
    int A = 1e4;
    for (int i = 1; i <= N; i ++) {
        au[i] = Rand() % A + 1;
        av[i] = Rand() % A + 1;
        for (int j = 1; j <= N; j ++) {
            aw[i][j] = Rand() % A + 1;
        }
    }

    set<i64> sq;
    vector<Query> qqq;
    function<void(int,int,int,int)> conq = [&] (int il, int ir, int jl, int jr) {
        qqq.push_back((Query) {il, ir, jl, jr});
        if (ir - il <= 4 || jr - jl <= 4) return;
        if (ir - il >= jr - jl) {
            int mid = il + ir >> 1;
            conq(il, mid, jl, jr);
            conq(mid + 1, ir, jl, jr);
        } else {
            int mid = jl + jr >> 1;
            conq(il, ir, jl, mid);
            conq(il, ir, mid + 1, jr);
        }
    };
    conq(1, N, 1, N);
    fprintf(stderr, "N=%d,Q=%d,qqq.size=%d\n", N, Q, (int)qqq.size());

    for (int k = 1; k <= Q; k ++) {
        if (k <= (int)qqq.size()) {
            qry[k] = qqq[k - 1];
        } else {
            do {
                int a = Rand() % N + 1;
                int b = Rand() % N + 1;
                int c = Rand() % N + 1;
                int d = Rand() % N + 1;
                if (a > b) swap(a, b);
                if (c > d) swap(c, d);
                qry[k] = (Query) {a, b, c, d};
            } while (sq.count(qry[k].hash()));
        }
        sq.insert(qry[k].hash());
    }
    gen_write();
}

int main() {
    gen_random(10, 50);

    gen_random(100, 1000);
    gen_random(100, 1000);

    gen_random(100, 300000);
    gen_bad_dp(100, 300000);
    gen_bad_cq(100, 300000);

    gen_random(500, 300000);
    gen_random(500, 300000);
    gen_bad_dp(500, 300000);
    gen_bad_cq(500, 300000);

    pid = 101;
    gen_random(100, 1000);
    gen_random(100, 300000);
    return 0;
}