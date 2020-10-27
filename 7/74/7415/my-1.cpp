#include <bits/stdc++.h>

using namespace std;

int main() {
    int N, M;
    scanf("%d", &N);
    if (N == 6) {
        printf("4\n2 1 2\n2 1 3\n2 1 4\n2 2 3\n2 2 4\n2 3 4\n");
        return 0;
    } 
    M = (N - 1) / 6;
    M = M * 5 + 1 + (N - 1) % 6 - (N % 6 != 2);
    printf("%d\n", M);
    vector<int> v;
    int i = 1, j = 1;
    for (; i <= N; i += 6, j += 5) {
        if (i + 5 < N) {
            printf("2 %d %d\n", j + 0, j + 3);
            printf("2 %d %d\n", j + 1, j + 3);
            printf("2 %d %d\n", j + 2, j + 3);
            printf("2 %d %d\n", j + 0, j + 4);
            printf("2 %d %d\n", j + 1, j + 4);
            printf("2 %d %d\n", j + 2, j + 4);
            v.push_back(j + 0);
            v.push_back(j + 1);
            v.push_back(j + 2);
        } else if (i == N) {
        } else if (i + 1 == N) {
            printf("2 %d %d\n", j + 0, j + 1);
            v.push_back(j + 0);
            v.push_back(j + 1);
        } else if (i + 2 == N) {
            printf("2 %d %d\n", j + 0, j + 1);
            printf("2 %d %d\n", j + 0, j + 1);
            v.push_back(j + 0);
            v.push_back(j + 1);
        } else if (i + 3 == N) {
            printf("2 %d %d\n", j + 0, j + 2);
            printf("2 %d %d\n", j + 0, j + 2);
            printf("2 %d %d\n", j + 1, j + 2);
            v.push_back(j + 0);
            v.push_back(j + 1);
        } else if (i + 4 == N) {
            printf("2 %d %d\n", j + 0, j + 2);
            printf("2 %d %d\n", j + 1, j + 2);
            printf("2 %d %d\n", j + 0, j + 3);
            printf("2 %d %d\n", j + 1, j + 3);
            v.push_back(j + 0);
            v.push_back(j + 1);
        } else if (i + 5 == N) {
            printf("2 %d %d\n", j + 0, j + 3);
            printf("2 %d %d\n", j + 1, j + 3);
            printf("2 %d %d\n", j + 2, j + 3);
            printf("2 %d %d\n", j + 0, j + 4);
            printf("2 %d %d\n", j + 1, j + 4);
            v.push_back(j + 0);
            v.push_back(j + 1);
            v.push_back(j + 2);
        }
    }
    printf("%d ", v.size());
    for (int k = 0; k < (int) v.size(); k ++) {
        printf("%d%c", v[k], k + 1 < (int) v.size() ? ' ' : '\n');
    }
    return 0;
}