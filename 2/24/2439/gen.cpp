#include <bits/stdc++.h>

using namespace std;

const int INF = 999999999;

int a[20], m[20][20];

int main() {
    srand(time(0));
    for (int i = 0; i < 1e9; i += rand());
    int N = 16;
    int M = 80;
    int C = 1000;
    for (int i = 1; i < N; i ++) {
        do {
            a[i] = rand() % 3;
        } while (a[i] == a[i - 1] || (i == N - 1 && a[i] == 0));
        a[i - 1] -= a[i];
    }
    int sum_a = 0;
    for (int i = 0; i < N; i ++) {
        sum_a += a[i];
    }
    assert(sum_a == 0);
    printf("%d %d\n", N, M);
    for (int i = 0; i < N; i ++) {
        printf("%d%c", a[i], i < N - 1 ? ' ' : '\n');
    }
    for (int i = 1; i <= M; i ++) {
        int x, y;
        do {
            x = rand() % N;
            y = rand() % N;
        } while (x == y || m[x][y]);
        int z = rand() % C + 1;
        m[x][y] = z;
        m[y][x] = z;
    }
    int mm = 0;
    for (int i = 0; i < N; i ++) {
        for (int j = 0; j < N; j ++) {
            fprintf(stderr, "%4d ", m[i][j]);
            mm += i < j && m[i][j];
        }
        fprintf(stderr, "\n");
    }
    assert(mm == M);
    for (int S = 1; S < 1 << N; S ++) {
        int sum = 0, cnt = 0;
        int v[20];
        for (int i = 0; i < N; i ++) {
            if (S >> i & 1) {
                sum += a[i];
                v[cnt] = i;
                cnt ++;
            }
        }
        if (sum || cnt > 3) {
            continue;
        }
        bool okk = true;
        for (int i = 1; i < cnt; i ++) {
            bool ok = false;
            for (int j = 0; j < i; j ++) {
                if (m[v[i]][v[j]] && m[v[i]][v[j]] <= 5) {
                    ok = true;
                    break;
                }
            }
            if (ok) {
                continue;
            }
            for (int j = 0; j < i; j ++) {
                if (m[v[i]][v[j]]) {
                    int z = rand() % 5 + 1;
                    m[v[i]][v[j]] = z;
                    m[v[j]][v[i]] = z;
                    ok = true;
                    break;
                }
            }
            if (!ok) {
                okk = false;
            }
        }
        mm = 0;
        for (int i = 0; i < N; i ++) {
            for (int j = i + 1; j < N; j ++) {
                if (m[i][j]) {
                    mm ++;
                }
            }
        }
        fprintf(stderr, "S=%d, sum=%d, cnt=%d, okk=%d, mm=%d, M=%d\n", S, sum, cnt, (int)okk, mm, M);
        assert(mm == M);
    }
    mm = 0;
    for (int i = 0; i < N; i ++) {
        for (int j = i + 1; j < N; j ++) {
            if (m[i][j]) {
                mm ++;
                printf("%d %d %d\n", i, j, m[i][j]);
            }
        }
    }
    assert(mm == M);
    return 0;
}