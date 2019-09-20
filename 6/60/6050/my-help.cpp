#include <bits/stdc++.h>

using namespace std;

pair<int, int> run(int N, int K) {
    int P = 1;
    int SP = 1;
    for (int i = K + 1; i <= N; i ++) {
        P += min(K, i - K + 1);
        SP += P;
    }
    return make_pair(P, SP);
}

int main() {
    int N = 1000;
    pair<int, int> MAX_P = make_pair(0, 0);
    pair<int, int> MAX_F = make_pair(0, 0);
    for (int K = 1; K <= N; K ++) {
        auto res = run(N, K);
        MAX_P = max(MAX_P, make_pair(res.first, K));
        MAX_F = max(MAX_F, make_pair(res.second, K));
    }
    printf("P: %d %d\n", MAX_P.first, MAX_P.second);
    printf("F: %d %d\n", MAX_F.first, MAX_F.second);

    auto res = run(N, MAX_P.second);
    printf("K = %d: %d %d\n", MAX_P.second, res.first, res.second);
    res = run(N, MAX_F.second);
    printf("K = %d: %d %d\n", MAX_F.second, res.first, res.second);
    return 0;
}