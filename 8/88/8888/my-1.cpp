#include <bits/stdc++.h>

using namespace std;

typedef unsigned int u32;

const int MAX_Q = 100000 + 5;

int Q;
u32 ans[MAX_Q];
pair<u32,int> n[MAX_Q];

int main() {
    u32 N = 1, Ans = 1;
    scanf("%u", &Q);
    for (int i = 1; i <= Q; i ++) {
        scanf("%u", &n[i].first);
        n[i].second = i;
    }
    sort(n + 1, n + 1 + Q);
    for (int i = 1; i <= Q; i ++) {
        for (u32 N_ = n[i].first; N != N_; N += 2, Ans *= N);
        ans[n[i].second] = Ans;
    }
    for (int i = 1; i <= Q; i ++) {
        printf("%u\n", ans[i]);
    }
    fprintf(stderr, "clock=%u\n", clock());
    return 0;
}