#include <bits/stdc++.h>

using namespace std;

char c[100] = "acdefhijklmnopqsvwxz";
char s[5005];

int main() {
    srand(time(0));
    freopen("data/data31.in", "w", stdout);
    int N = 5000;
    int Ka = 91;
    int Kb = 169;
    printf("%d %d %d\n", N, Ka, Kb);
    for (int i = 1; i <= N; i ++) {
        int j = rand() % 2 + (i / 600) * 2;
        s[i] = c[j];
    }
    printf("%s\n", s + 1);
    return 0;
}