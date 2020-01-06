#include <stdio.h>
#include <stdlib.h>

void wa() {
    printf("0\n");
    exit(0);
}

int main() {
    int n, a, b, c;
    
    FILE* fin = fopen("INPUT.TXT", "r");
    fscanf(fin, "%d", &n);
    fclose(fin);
    
    FILE* fout = fopen("OUTPUT.TXT", "r");
    if (fscanf(fout, "%d %d %d", &a, &b, &c) != 3) {
        wa();
    }
    if (a < 1 || b < 1 || c < 1 || a > n || b > n || c > n) {
        wa();
    }
    if (0ll + a + b + c != n) {
        wa();
    }
    if (a % 3 == 0 || b % 3 == 0 || c % 3 == 0) {
        wa();
    }
    printf("1\n");
    return 0;
}