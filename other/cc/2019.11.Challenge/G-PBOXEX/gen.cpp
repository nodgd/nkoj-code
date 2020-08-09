#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 200000 + 5;

int s[MAX_N], p[MAX_N];
double K;

bool cmp_bad(int a, int b) {
    return a * K < b;
}

int main() {
    srand(time(0));
    freopen("data/data20.in", "w", stdout);
    int N = 200000;
    int S = 200000;
    int P = 1000000000;
    for (int i = 1; i <= N; i ++) {
        s[i] = (rand() << 15 | rand()) % S + 1;
        p[i] = (rand() << 15 | rand()) % P + 1;
    }
    for (int i = 1; i <= N / 3; i ++) {
        int j = (rand() << 15 | rand()) % i + 1;
        s[i] = s[j];
    }
    sort(s + 1, s + N + 1);
    K = 8, sort(p + 1, p + N / 2 + 1, cmp_bad);
    reverse(p + 1, p + N / 2 + 1);
    K = 2, sort(p + N / 2 + 1, p + N + 1, cmp_bad);
    // reverse(p + N / 2 + 1, p + N + 1);
    int n = 200;
    for (int i = 1; i <= 500; i ++) {
        int l = (rand() << 15 | rand()) % (N - n + 1);
        int r = l + rand() % (n / 2) + n / 2;
        int ty = rand() % 60;
        if (ty == 0) {
            sort(p + l, p + r + 1);
        } else if (ty == 1) {
            sort(p + l, p + r + 1, greater<int>());
        } else {
            K = rand() / 8192.0 + 1;
            sort(p + l, p + r + 1, cmp_bad);
            if (ty & 1) {
                reverse(p + l, p + r + 1);
            }
        }
    }
    // K = 1.5;
    // sort(p + 1, p + 1 + N, cmp_bad);
    // reverse(p + 1, p + 1 + N);
    for (int i = 1; i <= N / 1000; i ++) {
        int x = (rand() << 15 | rand()) % N + 1;
        int y = (rand() << 15 | rand()) % N + 1;
        if (abs(x - y) + 1 <= 500) {
            reverse(p + min(x, y), p + max(x, y) + 1);
        } else {
            swap(p[x], p[y]);
        }
    }
    for (int i = 1; i <= N; i ++) {
        int j = (rand() << 15 | rand()) % i + 1;
        swap(s[i], s[j]);
        swap(p[i], p[j]);
    }
    printf("%d\n", N);
    for (int i = 1; i <= N; i ++) {
        printf("%d %d\n", s[i], p[i]);
    }
    return 0;
}