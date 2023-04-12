#include <bits/stdc++.h>
#include "guess.h"

namespace nodgdakioi {
    int subtask_id, N, Q, a[105];
}

using namespace std;
using namespace nodgdakioi;

int ask_gcd(int i, int j) {
    if (i < 1 || i > N || j < 1 || j > N || i == j) {
        printf("Ask illegally!\n");
        exit(0);
    }
    if (++ Q > 3 * N) {
        printf("Ask too much!\n");
        exit(0);
    }
    return __gcd(a[i], a[j]);
}
long long ask_lcm(int i, int j, int k) {
    if (i < 1 || i > N || j < 1 || j > N || k < 1 || k > N ||
        i == j || i == k || j == k) {
        printf("Ask illegally!\n");
        exit(0);
    }
    if (++ Q > 3 * N) {
        printf("Ask too much!\n");
        exit(0);
    }
    long long b = 1ll * a[i] / __gcd(a[i], a[j]) * a[j];
    long long c = 1ll * b / __gcd(b, (long long)a[k]) * a[k];
    return c;
}
void answer(vector<int> b) {
    if ((int)b.size() != N) {
        printf("Wrong answer!\n");
        exit(0);
    }
    for (int i = 1; i <= N; i ++) {
        if (a[i] != b[i - 1]) {
            printf("Wrong answer!\n");
            exit(0);
        }
    }
    printf("OK .\n");
    exit(0);
}

int main() {
    freopen("guess.in", "r", stdin);
    freopen("guess.out", "w", stdout);
    scanf("%d%d", &subtask_id, &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
    }
    guess(subtask_id, N);
    printf("Where are the answer?\n");
    return 0;
}