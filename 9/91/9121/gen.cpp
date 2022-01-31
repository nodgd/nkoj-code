#include <bits/stdc++.h>

using namespace std;

mt19937 Rand;
int pid;
char fn[1000];
FILE *f;

const int tlim = 30000;
const int nlim = 200000;
int tsum, nsum;
vector<int> nn, kk;
vector<vector<int>> aa;

const int MAX_N = 200000 + 5;
int N, K, a[MAX_N];

void gen_write() {
    if (tsum == 0) return;
    sprintf(fn, "data/%d.in", ++ pid);
    // printf("pid=%d, nn=%d,kk=%d,aa=%d\n", pid, nn.size(), kk.size(), aa.size());
    FILE *f = fopen(fn, "w");
    fprintf(f, "%d\n", tsum);
    for (int i = 0; i < tsum; i ++) {
        fprintf(f, "%d %d\n", nn[i], kk[i]);
        for (int j = 0; j < nn[i]; j ++) {
            fprintf(f, "%d%c", aa[i][j], j + 1 < nn[i] ? ' ' : '\n');
        }
    }
    fclose(f);
    nn.clear();
    kk.clear();
    aa.clear();
    tsum = nsum = 0;
}
void gen_push() {
    if (tsum + 1 > tlim || nsum + N > nlim) {
        gen_write();
    }
    tsum ++;
    nsum += N;
    nn.push_back(N);
    kk.push_back(K);
    aa.push_back(vector<int>(a + 1, a + 1 + N));
}
void gen1() {
    for (N = 1; N <= 8; N ++) {
        for (int i = 1; i <= N; i ++) {
            a[i] = i;
        }
        do {
            for (K = 1; K <= N; K ++) {
                gen_push();
            }
        } while (next_permutation(a + 1, a + 1 + N));
    }
    gen_write();
    printf("gen1 ok\n");
}
void gen2() {
    N = 10;
    set<long long> s;
    for (int t = 1; t <= nlim / N; t ++) {
        while (1) {
            long long h = 0;
            for (int i = 1; i <= N; i ++) {
                a[i] = Rand() % i + 1;
                h |= (long long)a[i] << (i - 1) * 4;
            }
            if (!s.count(h)) {
                s.insert(h);
                break;
            }
        }
        K = Rand() % N + 1;
        gen_push();
    }
    gen_write();
    printf("gen2 ok\n");
}
void gen3(int N_ = 1000) {
    N = N_;
    for (int t = 1; t <= nlim / N; t ++) {
        K = Rand() % N + 1;
        int c = K + (K & 1) + N >> 1;
        for (int i = 1; i <= N; i ++) {
            a[i] = i <= c ? 1 : -1;
        }
        shuffle(a + 1, a + 1 + N, Rand);
        int l = Rand() % N + 1;
        int r = Rand() % N + 1;
        if (l > r) swap(l, r);
        for (int i = 1; i <= N; i ++) {
            int x = a[i];
            do {
                a[i] = Rand() % N + 1;
            } while ((x == -1) ^ (l <= a[i] && a[i] <= r));
        }
        gen_push();
    }
    gen_write();
    if (N == 1000) {
        printf("gen3 ok\n");
    }
}
void gen4() {
    while (pid % 10) {
        gen3(200000);
    }
    printf("gen4 ok\n");
}

int main() {
    Rand.seed(9121);
    gen1();
    gen2();
    gen3();
    gen4();
    return 0;
}