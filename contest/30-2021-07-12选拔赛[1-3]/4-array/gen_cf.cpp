#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 2000 + 5;
const int MAX_A = 1000000 + 5;

int N, A, a[MAX_N];
int M, m[MAX_A], f[MAX_A];
char is_prime[MAX_A];
vector<int> b[10];

int main(int argc, char* argv[]) {
    assert(argc == 5);
    int tc = atoi(argv[1]);
    N = atoi(argv[2]);
    A = atoi(argv[3]);
    int seed = atoi(argv[4]);
    assert(N <= 2000);
    assert(A <= 1000000);
    srand((N << 13 ^ A * 19 ^ seed * 13) % 19260718);

    for (int i = 1; i <= A; i ++) {
        if (!m[i]) f[i] = 1;
        M = max(M, m[i]);
        b[m[i]].push_back(i);
        for (int j = i + i; j <= A; j += i) {
            if ((j & i) == i) {
                m[j] = max(m[j], m[i] + 1);
                f[j] += f[i];
            }
        }
    }
    for (int i = 2; i <= A; i ++) is_prime[i] = 1;
    for (int i = 2; i <= A; i ++) {
        if (is_prime[i]) {
            for (int j = i + i; j <= A; j += i) {
                is_prime[j] = 0;
            }
        }
    }
    for (int i = 0; i <= M; i ++) {
        random_shuffle(b[i].begin(), b[i].end());
        random_shuffle(b[i].begin(), b[i].end());
    }

    if (tc == 4) {
        int logA = log2(A);
        for (int i = 1; i <= N; i ++) {
            a[i] = rand() % (logA + 1);
            a[i] = 1 << a[i];
        }
    } else if (tc == 5) {
        for (int i = 1; i <= N; i ++) {
            do {
                a[i] = (rand() << 15 | rand()) % A + 1;
            } while (!is_prime[a[i]]);
        }
        random_shuffle(a + 1, a + 1 + N);
        random_shuffle(a + 1, a + 1 + N);
        a[1] = 2;
        random_shuffle(a + 1, a + 1 + N);
        random_shuffle(a + 1, a + 1 + N);
    } else {
        for (int i = 1; i <= N; i ++) {
            int k = rand() % 625;
            k = pow(k, 0.25);
            k = min(k, M);
            assert(0 <= k && k <= M);
            int n = b[k].size();
            a[i] = b[k][(rand() << 15 | rand()) % n];
        }
        if (N >= 100) {
            random_shuffle(a + 1, a + 1 + N);
            random_shuffle(a + 1, a + 1 + N);
            a[1] = 1;
            random_shuffle(a + 1, a + 1 + N);
            random_shuffle(a + 1, a + 1 + N);
            a[1] = A;
            random_shuffle(a + 1, a + 1 + N);
            random_shuffle(a + 1, a + 1 + N);
        }
    }

    printf("%d\n", N);
    for (int i = 1; i <= N; i ++) {
        printf("%d%c", a[i], i < N ? ' ' : '\n');
    }
    return 0;
}