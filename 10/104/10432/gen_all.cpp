#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(10432);
int pid;
char fn[1000];

const int MAX_N = 100000 + 5;

int N, M;
vector<pair<int,int>> edge;
int p[MAX_N]; 

void gen_good(int K) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    N = 1e5;
    M = 2e5;
    int S = N / K;
    int M1 = (K - 1) * S;
    int M2 = (M - M1) / K;
    M2 = min(M2, S - 1);
    S = min(S, M2 + 1);
    N = K * S;
    edge.clear();
    printf("N=%d,K=%d,S=%d   M=%d,M1=%d,M2=%d\n", N, K, S, M, M1, M2);
    
    set<pair<int,int>> es;
    for (int i = 1; i <= M2; i ++) {
        int x, y;
        if (i < S) {
            x = i;
            y = Rand() % i;
        } else {
            do {
                x = Rand() % S;
                y = Rand() % S;
            } while (x == y || es.count(make_pair(x, y)));
        }
        es.insert(make_pair(x, y));
        es.insert(make_pair(y, x));
        for (int j = 0; j < K; j ++) {
            edge.push_back(make_pair(x + j * S, y + j * S));
        }
    }
    for (int i = 0; i < S; i ++) {
        for (int j = 1; j < K; j ++) {
            edge.push_back(make_pair(i + (j - 1) * S, i + j * S));
        }
    }
    M = edge.size();

    for (int i = 0; i < N; i ++) p[i] = i + 1;
    shuffle(p, p + N, Rand);
    shuffle(edge.begin(), edge.end(), Rand);

    fprintf(f, "%d %d\n", N, M);
    for (auto e: edge) {
        int x = p[e.first];
        int y = p[e.second];
        if (Rand() & 1) swap(x, y);
        fprintf(f, "%d %d\n", x, y);
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

void gen_cube(int Ty) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    vector<int> nlist;
    if (Ty == 1) {
        nlist = vector<int>({10, 9, 8, 7, 6});
    } else if (Ty == 2) {
        nlist = vector<int>({8, 8, 8, 8, 9});
    } else if (Ty == 3) {
        nlist = vector<int>({2,2,2,2,2, 2,2,2,2,2, 2,2,2, 3});
    }

    edge.clear();
    N = 1;
    for (int n: nlist) N *= n;
    int d = 1;
    for (int n: nlist) {
        for (int i = 0; i < N; i ++) {
            int t = i / d % n;
            if (t + 1 < n) {
                edge.push_back(make_pair(i, i + d));
            }
        }
        d *= n;
    }
    M = edge.size();
    printf("gen_cube: N=%d, M=%d\n", N, M);

    for (int i = 0; i < N; i ++) p[i] = i + 1;
    shuffle(p, p + N, Rand);
    shuffle(edge.begin(), edge.end(), Rand);

    fprintf(f, "%d %d\n", N, M);
    for (auto e: edge) {
        int x = p[e.first];
        int y = p[e.second];
        if (Rand() & 1) swap(x, y);
        fprintf(f, "%d %d\n", x, y);
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_good(1);
    gen_good(2);
    gen_good(3);
    gen_good(5);
    gen_good(200);
    gen_good(317);
    gen_good(20000);
    gen_good(33333);
    gen_good(50000);
    gen_good(100000);

    gen_cube(1);
    gen_cube(2);
    gen_cube(3);
    return 0;
}