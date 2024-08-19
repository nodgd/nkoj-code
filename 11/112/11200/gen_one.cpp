#include <bits/stdc++.h>

using namespace std;

mt19937 Rand;
const int MAX_N = 100000 + 5;
char s[MAX_N];

int main() {
    if (1) {
        int x = 0;
        FILE *f = fopen("gen.in", "r");
        if (f) {
            fscanf(f, "%d", &x);
            fclose(f);
        }
        f = fopen("gen.in", "w");
        fprintf(f, "%d\n", x + 1);
        fclose(f);
        Rand.seed(x);
    }
    
    int N = 16;
    int Z = 3;
    for (int i = 1; i <= N; i ++) {
        s[i] = Rand() % Z + 'a';
    }
    printf("%s\n", s + 1);
    return 0;
}