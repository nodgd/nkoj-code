#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100 + 5;

int N, a[MAX_N][MAX_N], b[MAX_N][MAX_N], K;
vector<string> op;

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            scanf("%d", &a[i][j]);
        }
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            scanf("%d", &b[i][j]);
            K += abs(a[i][j] - b[i][j]);
        }
    }
    printf("%d\n", K);
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            int d = abs(a[i][j] - b[i][j]);
            char c = a[i][j] > b[i][j] ? '+' : '-';
            for (; d --; ) {
                op.push_back(to_string(i) + " " + to_string(j) + " " + c);
            }
        }
    }
    random_shuffle(op.begin(), op.end());
    for (int i = 0; i < K; i ++) {
        printf("%s\n", op[i].c_str());
    }
    return 0;
}