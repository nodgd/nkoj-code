#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x6748);

const int MAX_N = 100000 + 5;

int N, n;
char a[MAX_N], b[MAX_N];

void gen_sample1() {
    // sub1
    N = 500;
    for (int i = 1; i <= N; i ++) {
        if (N - i + 1 == n) {
            a[i] = b[n --];
        } else {
            int x = Rand() % 10 + 2;
            if (n == 0 || __gcd(x, n) != 1) {
                char y = 'a' + Rand() % 3;
                a[i] = y, b[++ n] = y;
            } else {
                a[i] = b[n --];
            }
        }
    }
    while (1) {
        int i = Rand() % N + 1;
        int j = Rand() % N + 1;
        if (a[i] == a[j]) continue;
        swap(a[i], a[j]);
        break;
    }
    a[N + 1] = 0;
    FILE *f = fopen("1.in", "w");
    fprintf(f, "%s\n", a + 1);
    fclose(f);
}
void gen_sample2() {
    // sub3
    N = 500;
    for (int i = 1; i <= N; i ++) {
        if (N - i + 1 == n) {
            a[i] = b[n --];
        } else {
            int x = Rand() % 10 + 2;
            if (n == 0 || __gcd(x, n) != 1) {
                char y = 'a' + Rand() % 2;
                a[i] = y, b[++ n] = y;
            } else {
                a[i] = b[n --];
            }
        }
    }
    while (1) {
        int i = Rand() % N + 1;
        int j = Rand() % N + 1;
        if (a[i] == a[j]) continue;
        swap(a[i], a[j]);
        break;
    }
    a[N + 1] = 0;
    FILE *f = fopen("2.in", "w");
    fprintf(f, "%s\n", a + 1);
    fclose(f);
}


int main() {
    gen_sample1();
    gen_sample2();


}