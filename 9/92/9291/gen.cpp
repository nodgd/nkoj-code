#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x9291);
int sid, pid;
char fn[100];

const int MAX_N = 500000 + 5;
int N, M;
pair<int,int> edge[MAX_N];

int fath[MAX_N];
int get_fath(int x) {
    return x == fath[x] ? x : fath[x] = get_fath(fath[x]);
}
void gen_validator() {
    fprintf(stderr, "sid=%d,pid=%d, N=%d,M=%d\n", sid, pid, N, M);
    assert(3 <= N && N <= 500000);
    assert(N - 1 <= M && M <= 500000);
    assert(M <= N * (N - 1ll) / 2);
    for (int i = 1; i <= N; i ++) {
        fath[i] = i;
    }
    set<pair<int,int>> es;
    for (int i = 1; i <= M; i ++) {
        int x = edge[i].first;
        int y = edge[i].second;
        assert(1 <= x && x <= N);
        assert(1 <= y && y <= N);
        assert(x != y);
        assert(es.count(make_pair(x, y)) == 0);
        es.insert(make_pair(x, y));
        es.insert(make_pair(y, x));
        fath[get_fath(x)] = get_fath(y);
    }
    int t = get_fath(1);
    for (int i = 2; i <= N; i ++) {
        assert(get_fath(i) == t);
    }
}
void gen_write() {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");
    static int p[MAX_N];
    for (int i = 1; i <= N; i ++) p[i] = i;
    shuffle(p + 1, p + 1 + N, Rand);
    shuffle(edge + 1, edge + 1 + M, Rand);
    for (int i = 1; i <= M; i ++) {
        edge[i].first = p[edge[i].first];
        edge[i].second = p[edge[i].second];
    }
    gen_validator();

    fprintf(f, "%d %d\n", N, M);
    for (int i = 1; i <= M; i ++) {
        fprintf(f, "%d %d\n", edge[i].first, edge[i].second);
    }
    fclose(f);
    sprintf(fn, "data/%d-%02d.out", sid, pid);
    f = fopen(fn, "w");
    fclose(f);

    printf("%s\n", fn);
}
void gen_random() {
    set<pair<int,int>> es;
    for (int i = 1; i <= M; i ++) {
        int x, y;
        if (i < N) {
            x = i + 1;
            y = x - 1 - Rand() % 10;
            y = max(y, 1);
        } else {
            do {
                x = Rand() % N + 1;
                y = Rand() % N + 1;
            } while (x == y || es.count(make_pair(x, y)));
        }
        edge[i] = make_pair(x, y);
        es.insert(make_pair(x, y));
        es.insert(make_pair(y, x));
    }
    gen_write();
}
void gen_full() {
    assert(M == N * (N - 1ll) / 2);
    assert(M <= 500000);
    int m = 0;
    for (int i = 1; i <= N; i ++) {
        for (int j = i + 1; j <= N; j ++) {
            int x = i, y = j;
            if (Rand() & 1) swap(x, y);
            edge[++ m] = make_pair(x, y);
        }
    }
    gen_write();
}
void gen_line() {
    assert(M == N - 1);
    for (int i = 1; i <= M; i ++) {
        int x = i + 1;
        int y = i;
        edge[i] = make_pair(x, y);
    }
    gen_write();
}
void gen_binary() {
    assert(M == N - 1);
    for (int i = 1; i <= M; i ++) {
        int x = i + 1;
        int y = x >> 1;
        edge[i] = make_pair(x, y);
    }
    gen_write();
}
void gen_star() {
    assert(M == N - 1);
    for (int i = 1; i <= M; i ++) {
        int x = i + 1;
        int y = 1;
        edge[i] = make_pair(x, y);
    }
    gen_write();
}
void gen_mix() {
    assert(M == N - 1);
    for (int i = 1; i <= M; i ++) {
        int x = i + 1;
        int y = x <= N * 0.25 ? x >> 1 :
                x <= N * 0.50 ? x - 1 : 
                x <= N * 0.75 ? Rand() % 5 + 1 :
                Rand() % (x - 1) + 1;
        edge[i] = make_pair(x, y);
    }
    gen_write();
}
void gen_triple() {
    assert(M == N - 1);
    int n = N / 3, t = 1;
    for (int i = 1; i <= M; i ++) {
        int x = i + 1, y;
        if (x == t + n) {
            y = 1;
            t += n;
        } else {
            y = x - 1 - Rand() % min(5, x - t);
        }
        edge[i] = make_pair(x, y);
    }
    gen_write();
}

int main() {
    auto rand_m = [] () {
        int m1 = N - 1;
        int m2 = min(N * (N - 1ll) / 2, 500000ll);
        return Rand() % (m2 - m1 + 1) + m1;
    };

    // sub1
    sid = 1, pid = 0;
    for (N = 3; N <= 5; N ++) {
        for (M = N - 1; M <= N * (N - 1) / 2; M ++) {
            gen_random();
        }
    }
    for (int i = 1; i <= 2; i ++) {
        N = 12, M = rand_m();
        gen_random();
    }
    N = 12, M = 11;
    gen_line();
    gen_binary();
    gen_star();
    gen_triple();

    // sub2
    sid = 2, pid = 0;
    N = 3, M = N * (N - 1ll) / 2;
    gen_full();
    N = 10, M = N * (N - 1ll) / 2;
    gen_full();
    N = 50, M = N * (N - 1ll) / 2;
    gen_full();
    N = 300, M = N * (N - 1ll) / 2;
    gen_full();
    N = 1000, M = N * (N - 1ll) / 2;
    gen_full();
    
    // sub3
    sid = 3, pid = 0;
    for (int i = 1; i <= 5; i ++) {
        N = 100000, M = rand_m();
        gen_random();
    }
    N = 500000, M = 500000;
    gen_random();
    N = 500000, M = N - 1;
    gen_line();
    gen_binary();
    gen_star();
    gen_triple();
    gen_triple();

    return 0;
}