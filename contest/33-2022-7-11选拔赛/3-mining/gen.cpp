#include <bits/stdc++.h>

using namespace std;

mt19937 Rand;

const int MAX_N = 200 + 5;
const int MAX_M = 20000 + 5;

int T, N, M;
struct Edge {
    int x, y, z;
    vector<int> p;
} e[MAX_M];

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
    
    N = 10;
    

}