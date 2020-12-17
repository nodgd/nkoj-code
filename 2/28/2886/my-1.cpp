#include <bits/stdc++.h>

using namespace std;

int N;
map<int,int> s;

int main() {
    scanf("%d", &N);
    for (int i = 1, x; i <= N; i ++) {
        scanf("%d", &x);
        s[x] ++;
    }
    for (auto x: s) {
        printf("%d %d\n", x.first, x.second);
    }
    return 0;
}