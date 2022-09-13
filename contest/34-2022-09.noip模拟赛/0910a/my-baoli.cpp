#include <bits/stdc++.h>

using namespace std;

typedef vector<int> v32;
const int MAX_N = 100000 + 5;

int N;
v32 a;
set<pair<int,v32>> S;
set<v32> T;

int main() {
    scanf("%d", &N);
    a.resize(N);
    for (int i = 0; i < N; i ++) {
        scanf("%d", &a[i]);
    }
    for (int run = 1; run; ) {
        for (int i = 0; i < N; i ++) {
            int j = i + 1 < N ? i + 1 : 0;
            if (!S.insert(make_pair(i, a)).second) {
                run = 0;
                break;
            }
            T.insert(a);
            if (a[i] > a[j]) {
                swap(a[i], a[j]);
            }
        }
    }
    printf("%lld\n", (long long)T.size());
    return 0;
}