#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000000 + 5;

int N, Ty, Seed;
int a[MAX_N];

void gen_normal() {
    for (int i = 1; i <= N; i ++) {
        a[i] = i, a[N + i] = -i;
    }
    for (int i = 1; i <= N << 1; i ++) {
        int j = (rand() << 15 ^ rand()) % (N << 1) + 1;
        if (rand() >> 3 & 7) {
            swap(a[i], a[j]);
        }
    }
}
void gen_1357() {
    for (int i = 1; i <= N; i ++) {
        a[i * 2 - 1] = i, a[i * 2] = -i;
    }
    for (int i = 1; i <= N; i ++) {
        int j = (rand() << 15 ^ rand()) % N + 1;
        if (rand() >> 3 & 7) {
            swap(a[i * 2 - 1], a[j * 2 - 1]);
        }
        j = (rand() << 15 ^ rand()) % N + 1;
        if (rand() >> 3 & 7) {
            swap(a[i * 2], a[j * 2]);
        }
    }
}
void gen_1234() {
    for (int i = 1; i <= N; i ++) {
        a[i] = i, a[N + i] = -i;
    }
    for (int i = 1; i <= N << 1; i ++) {
        int j = (rand() << 15 ^ rand()) % N + 1;
        j += i <= N ? 0 : N;
        if (rand() >> 3 & 7) {
            swap(a[i], a[j]);
        }
    }
}

int main(int argc, char *argv[]) {
    assert(argc == 4);
    N = atoi(argv[1]);
    Ty = atoi(argv[2]);
    Seed = atoi(argv[3]);
    srand((N << 9 ^ Seed << 2 ^ Ty) % 19260817);
    for (int i = 1; i < 1e9; i += rand());

    if (Ty == 1) gen_normal();
    else if (Ty == 5) gen_1357();
    else if (Ty == 6) gen_1234();

    printf("%d\n", N);
    for (int i = 1; i <= N << 1; i ++) {
        printf("%d%c", a[i], i < N << 1 ? ' ' : '\n');
    }
    return 0;
}