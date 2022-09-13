#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 500000 + 5;
const double K = sqrt(1.25) - 0.5;      //0.618..

int N;
long long ans;
map<int,int> cnt;

int get_pair(int x) {
    int y = x * K;
    if (x == ceil(y * (1 + K)) && get_pair(y) == x) {
        return y;
    } else {
        return ceil(x * (1 + K));
    }
}

int main() {
    scanf("%d", &N);
    for (int i = 1, x, y; i <= N; i ++) {
        scanf("%d", &x);
        y = get_pair(x);
        ans += i - 1;
        if (cnt.count(y)) {
            ans -= cnt[y];
        }
        if (cnt.count(x)) {
            cnt[x] ++;
        } else {
            cnt[x] = 1;
        }
        printf("%lld\n", ans);
    }
    return 0;
}