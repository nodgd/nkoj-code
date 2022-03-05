#include <bits/stdc++.h>

using namespace std;

int N, M;
stack<int> s;

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1, x; i <= N; i ++) {
        scanf("%d", &x);
        if (x != M) s.push(x);
    }
    printf("%d\n", s.size());
    for (; s.size(); s.pop()) {
        printf("%d ", s.top(), s.size() > 1 ? ' ' : '\n');
    }
    return 0;
}