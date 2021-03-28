#include <bits/stdc++.h>

using namespace std;

char a[3005], b[3005];

int main(int argc, char* argv[]) {
    int T = atoi(argv[1]);
    srand(T);
    for (int i = 1; i <= 1e9; i += rand());
    char fn[100];
    sprintf(fn, "data/data%d.in", T);
    freopen(fn, "w", stdout);
    
    int N = 2 <= T && T <= 4 ? 100 :
            5 <= T && T <= 7 ? 500 :
            3000;
    if (T & 1) N -= rand() % 100;
    int Z = T == 1 ? 1 : 26;
    for (int i = 1; i <= N; i ++) {
        a[i] = rand() % Z + 'a';
        if (i > 1 && rand() % 8) a[i] = a[i - 1];
    }
    for (int i = 1; i <= N; i ++) {
        b[i] = rand() % Z + 'a';
        if (i > 1 && rand() % 8) b[i] = b[i - 1];
    }
    printf("%d\n%s\n%s\n", N, a + 1, b + 1);
    while (clock() < 2000);
    return 0;
}