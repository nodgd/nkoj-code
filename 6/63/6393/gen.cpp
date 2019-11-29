#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000000 + 5;

int r[MAX_N];

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    int N = 2000;
    int A = 1000000000;
    freopen("datax.in", "w", stdout);
    printf("%d\n", N);
        int a = (rand() << 30 ^ rand() << 15 ^ rand()) % (A + 1);
    for (int i = 1; i <= N; i ++) {
        int a = (rand() << 30 ^ rand() << 15 ^ rand()) % (A + 1);
        a = a > 0 ? a / 100 : a;
        // a = abs(a) % 10000 + 1;
        printf("%d%c", a, i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= N; i ++) {
        int j = (rand() << 15 ^ rand()) % i + 1;
        r[i] = r[j];
        r[j] = i;
    }
    auto tree1 = [&] () {
        /* 普通树 */
        int k = 2;
        for (; k <= 6; k ++) {
            printf("%d %d\n", r[k - 1], r[k]);
        }
        for (; k <= 10; k ++) {
            printf("%d %d\n", r[k - 5], r[k]);
        }
        for (; k <= N / 5; k ++) {
            printf("%d %d\n", r[k - 1], r[k]);
        }
        for (; k <= N / 5 * 2; k ++) {
            int j = rand() % (N / 5) + 1;
            printf("%d %d\n", r[j], r[k]);
        }
        for (; k <= N / 5 * 3; k ++) {
            int j = k - N / 5 * 2;
            printf("%d %d\n", r[j], r[k]);
        }
        for (; k <= N / 5 * 4; k ++) {
            int j = rand() % 10 + 1;
            printf("%d %d\n", r[j], r[k]);
        }
        for (; k <= N; k ++) {
            int j = rand() % (k - 1) + 1;
            printf("%d %d\n", r[j], r[k]);
        }
    };
    auto tree2 = [&] () {
        /* 度数>=3的节点不超过4个 */
        int k = 2;
        for (; k <= 4; k ++) {
            printf("%d %d\n", r[k - 1], r[k]);
        }
        vector<int> v({1, 2, 3, 4});
        for (; k <= 8; k ++) {
            printf("%d %d\n", r[k - 4], r[k]);
        }
        printf("%d %d\n", r[1], r[k]); k ++;
        printf("%d %d\n", r[4], r[k]); k ++;
        for (int ii = 1; ii <= 4; ii ++) {
            for (int i = 1; i <= N / 10 && k <= N; i ++, k ++) {
                int j = i == 1 ? ii : k - 1;
                printf("%d %d\n", r[j], r[k]);
            }
            v.push_back(k - 1);
        }
        for (; k <= N; k ++) {
            int j = rand() % v.size();
            printf("%d %d\n", r[v[j]], r[k]);
            if (j < 4) {
                v.push_back(k);
            } else {
                v[j] = k;
            }
        }
    };
    auto tree3 = [&] () {
        /* 堆和链 */
        int k = 2;
        for (; k <= N; k ++) {
            int j = k - 1;
            if (rand() & 2) {
                j = k >> 1;
            }
            printf("%d %d\n", j, k);
        }
    };
    tree3();
    return 0;
}