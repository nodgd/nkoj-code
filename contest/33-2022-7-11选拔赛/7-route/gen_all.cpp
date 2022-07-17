#include <bits/stdc++.h>

using namespace std;

mt19937_64 Rand(0x00002c);
int pid;
char fn[1000];

const int MAX_N = 200000 + 5;
const int MAX_M = 500000 + 5;

int N, M, A, C;
int a[MAX_N];
vector<int> c[MAX_N];
vector<pair<int,int>> e;
set<pair<int,int>> es;

void gen() {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    fprintf(stderr, "pid=%d\n", pid);
    
    N = pid <= 3 ? 20 :
        pid <= 8 ? 2000 :
        200000;
    M = N / 2 * 5;
    if (13 <= pid && pid <= 14) {
        M = N;
    }
    A = 1e9;
    e.clear();
    es.clear();

    for (int i = 1; i <= N; i ++) {
        a[i] = Rand() % (A / 100) + 1;
        if (Rand() % 100 == 0) {
            a[i] = Rand() % A + 1;
        }
    }

    C = 0;
    for (int i = 1, k; i <= N; i += k) {
        C ++;
        c[C].clear();
        for (k = 1; Rand() % 4 != 0; k ++);
        if (pid > 3 && C == 1) {
            k = N / 2 + Rand() % (N / 5) - N / 10;
        }
        if (9 <= pid && pid <= 12) {
            k = 1;
        } else if (13 <= pid && pid <= 14) {
            k = N;
        }
        k = min(k, N - i + 1);
        for (int j = i; j < i + k; j ++) {
            c[C].push_back(j);
        }
        shuffle(c[C].begin(), c[C].end(), Rand);
        for (int i = 1; i < k; i ++) {
            e.push_back(make_pair(c[C][i - 1], c[C][i]));
            es.insert(e.back());
        }
        if (k > 1) {
            e.push_back(make_pair(c[C].back(), c[C].front()));
            es.insert(e.back());
        }
    }
    shuffle(c + 1, c + 1 + C, Rand);


    assert((int)e.size() <= M);
    while ((int)e.size() < M) {
        int i, j, x, y;
        do {
            if (Rand() % 5) {
                do {
                    i = Rand() % C + 1;
                    j = i + 1 + Rand() % 5;
                } while (i == j || j > C);
            } else {
                do {
                    i = Rand() % C + 1;
                    j = Rand() % C + 1;
                } while (i == j);
            }
            if (i > j) swap(i, j);
            x = c[i][Rand() % (int)c[i].size()];
            y = c[j][Rand() % (int)c[j].size()];
        } while (es.count(make_pair(x, y)));
        e.push_back(make_pair(x, y));
        es.insert(e.back());
    }
    shuffle(e.begin(), e.end(), Rand);

    fprintf(f, "%d %d\n", N, M);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
    }
    for (int i = 0; i < M; i ++) {
        fprintf(f, "%d %d\n", e[i].first, e[i].second);
    }
    fclose(f);
}

int main() {
    for (int i = 1; i <= 20; i ++) {
        gen();
    }
    return 0;
}