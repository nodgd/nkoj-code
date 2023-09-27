#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000000 + 5;

int N, M, L;
char s[MAX_N];

int main() {
    scanf("%s%d", s + 1, &M);
    N = strlen(s + 1), L = (N - 1 + M) / M;
    for (int i = 1; i <= N; i ++) s[i + N] = s[i];
    int ansp = 0;
    for (int p = 1; p <= N; p ++) {
        int q = p;
        for (int i = 1; i <= M; i ++) {
            q += L - (strncmp(s + p, s + q, L) < 0);
            if (q >= p + N) {
                if (!ansp || strncmp(s + ansp, s + p, L) > 0) {
                    ansp = p;
                }
                break;
            }
        }
    }
    s[ansp + L] = 0;
    printf("%s\n", s + ansp);    
    return 0;
}