#include <bits/stdc++.h>

using namespace std;

char fn[100];
mt19937 Rand(0x9118);
int N, M;
int a[500005];

int main() {
    for (int pid = 1; pid <= 10; pid ++) {
        if (pid == 1) N = M = 1000;
        else if (pid == 2) N = M = 50000;
        else if (pid == 3) N = M = 100000;
        else if (pid == 4) N = M = 200000;
        else if (pid == 7 || pid == 8) N = 1000, M = N * (N - 1) / 2;
        else N = M = 500000;

        for (int i = 1; i <= N; i ++) a[i] = i;
        if (pid == 5 || pid == 6) {
            for (int i = 1, d; i <= N; i += d) {
                d = Rand() % 10 + 1;
                d = min(d, N - i + 1);
                shuffle(a + i, a + i + d, Rand);
            }
        } else {
            shuffle(a + 1, a + 1 + N, Rand);
        }
        sprintf(fn, "data/%d.in", pid);
        FILE *f = fopen(fn, "w");
        fprintf(f, "%d %d\n", N, M);
        for (int i = 1; i <= N; i ++) {
            fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
        }
        if (pid == 7 || pid == 8) {
            vector<pair<int,int>> q;
            for (int i = 1; i <= N; i ++) {
                for (int j = i + 1; j <= N; j ++) {
                    q.push_back(make_pair(i, j));
                }
            }
            shuffle(q.begin(), q.end(), Rand);
            for (int i = 0; i < M; i ++) {
                fprintf(f, "%d %d\n", q[i].first, q[i].second);
            }
        } else {
            set<pair<int,int>> q;
            for (int i = 1; i <= M; i ++) {
                int l, r;
                while (1) {
                    l = Rand() % N + 1;
                    r = Rand() % N + 1;
                    if (l == r) continue;
                    if (l > r) swap(l, r);
                    if (!q.count(make_pair(l, r))) break;
                }
                q.insert(make_pair(l, r));
                fprintf(f, "%d %d\n", l, r);
            }
        }
        fclose(f);
    }
    return 0;
}