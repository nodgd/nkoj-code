#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 500000 + 5;
const int MAX_K = 500 + 5;
const int P = 1000000007;

char N_[MAX_N];
int N, K, a[MAX_K], ans;
int b[MAX_K], c[MAX_K], co[MAX_K][MAX_K];


int main() {
    scanf("%s%d", N_ + 1, &K);
    N = strlen(N_ + 1);
    for (int i = 0; i < K; i ++) {
        scanf("%d", &a[i]);
    }
    for (int i = 0; i < K; i ++) {
        co[i][0] = i;
        for (int j = 1; j <= i; j ++) {
            co[i][j] = co[i - 1][j - 1] + co[i - 1][j];
            co[i][j] -= co[i][j] >= P ? P : 0;
        }
    }
    b[0] = c[0] = 1;
    for (int n = 0; n < N; n ++) {
        if (N_[N - n] == '1') {
            


        }

    }



}